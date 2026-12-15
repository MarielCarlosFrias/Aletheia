#!/usr/bin/env python3
"""Extrai strings TR("...") / I18n::tr("...") do codigo-fonte.

Le o codigo diretamente (nao usa regex sobre o texto inteiro): encontra
cada chamada, faz o parse dos argumentos respeitando strings com
escapes, comentarios e literais de string adjacentes ("a" "b"),
que sao concatenados em C++ e podem dividir-se por varias linhas.

O TR() de hoje recebe apenas o texto em EN (a lingua de origem). Os
.ts gerados usam o EN como <source>; as traducoes vem dos dicionarios
JSON em translations/ (EN->PT/ES/FR/DE/IT), o mesmo fallback do runtime.
Os .ts sao artefactos gerados (nunca a fonte de verdade): o runtime le
sempre os JSON e `--check` garante no CI que todos os .ts estao em dia.

Uso: python3 scripts/extract_tr.py [src_dir]
     python3 scripts/extract_tr.py --check   # sai com erro se os .ts estiverem desatualizados
"""
import re
import sys
import os
import json
from xml.sax.saxutils import escape

ROOT_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_cli_args = [a for a in sys.argv[1:] if not a.startswith('--')]
SRC_DIR = _cli_args[0] if _cli_args else os.path.join(ROOT_DIR, "src")
OUT_DIR = os.path.join(ROOT_DIR, "translations")

TR_CALL = re.compile(r'\b(?:TR|I18n::tr)\s*\(')

def unescape_cxx(s: str) -> str:
    """Converte escapes de string C++ numa string Python real."""
    out = []
    i = 0
    while i < len(s):
        ch = s[i]
        if ch != '\\':
            out.append(ch); i += 1; continue
        i += 1
        if i >= len(s): break
        esc = s[i]
        if esc == 'n': out.append('\n'); i += 1
        elif esc == 't': out.append('\t'); i += 1
        elif esc == 'r': out.append('\r'); i += 1
        elif esc == '0': out.append('\0'); i += 1
        elif esc in ('"', "'", '\\', '?'):
            out.append(esc); i += 1
        elif esc == 'x':
            hexpart = s[i + 1:i + 3]
            try: out.append(chr(int(hexpart, 16))); i += 3
            except ValueError: out.append(esc); i += 1
        elif esc == 'u':
            hexpart = s[i + 1:i + 5]
            try: out.append(chr(int(hexpart, 16))); i += 5
            except ValueError: out.append(esc); i += 1
        elif esc == 'U':
            hexpart = s[i + 1:i + 9]
            try: out.append(chr(int(hexpart, 16))); i += 9
            except ValueError: out.append(esc); i += 1
        else:
            out.append(esc); i += 1
    return ''.join(out)

def scan_one(text: str):
    """Gera (linha, [arg1]) para cada chamada TR(...) no texto."""
    i = 0
    n = len(text)
    while True:
        m = TR_CALL.search(text, i)
        if not m:
            return
        line = text.count('\n', 0, m.start()) + 1
        pos = m.end()
        args = []
        cur = []          # fragmentos de string do argumento atual
        depth = 1
        cur_str = None    # None fora de string; senao (raw_content)
        while pos < n:
            ch = text[pos]
            if cur_str is not None:  # dentro de uma string literal
                if ch == '\\':
                    cur_str += text[pos:pos + 2]; pos += 2; continue
                if ch == '"':
                    cur.append(cur_str); cur_str = None; pos += 1; continue
                cur_str += ch; pos += 1; continue
            if ch == '"':
                cur_str = ''; pos += 1; continue
            if ch == '/' and pos + 1 < n and text[pos + 1] == '/':
                nl = text.find('\n', pos); pos = n if nl == -1 else nl; continue
            if ch == '/' and pos + 1 < n and text[pos + 1] == '*':
                end = text.find('*/', pos + 2); pos = n if end == -1 else end + 2; continue
            if ch == '(':
                depth += 1; pos += 1; continue
            if ch == ')':
                depth -= 1; pos += 1
                if depth == 0:
                    args.append(''.join(cur)); break
                continue
            if ch == ',' and depth == 1:
                args.append(''.join(cur)); cur = []; pos += 1; continue
            pos += 1
        if cur_str is not None:
            cur.append(cur_str); args.append(''.join(cur))
        if len(args) == 1:
            yield line, args
        i = max(pos, m.end())

def scan(root: str):
    pairs = []  # (ficheiro, linha, en)
    seen = set()
    for dirpath, dirnames, files in os.walk(root):
        dirnames.sort()  # ordem deterministica entre execucoes
        for f in sorted(files):
            if not f.endswith(('.cpp', '.h')):
                continue
            path = os.path.join(dirpath, f)
            try:
                with open(path, encoding='utf-8') as fh:
                    text = fh.read()
            except OSError:
                continue
            try:
                rel = os.path.relpath(path, ROOT_DIR)
            except ValueError:
                rel = path
            for line, args in scan_one(text):
                en = unescape_cxx(args[0])
                if not en:
                    continue  # declaracao/assinatura, nao e uma chamada
                if en in seen:
                    continue
                seen.add(en)
                pairs.append((rel, line, en))
    return pairs

def load_json_dict(name: str) -> dict:
    path = os.path.join(OUT_DIR, name)
    try:
        with open(path, encoding='utf-8') as f:
            return json.load(f)
    except (OSError, ValueError):
        return {}

def render_ts(lang: str, pairs: list) -> str:
    """Gera o conteudo .ts agrupado por ficheiro de origem."""
    if lang == 'pt_BR':
        translations = load_json_dict('aletheia_pt_BR.json')
    elif lang == 'en':
        translations = {}
    else:
        translations = load_json_dict(f'aletheia_{lang}.json')
    out = []
    out.append('<?xml version="1.0" encoding="utf-8"?>\n')
    out.append('<!DOCTYPE TS>\n')
    out.append(f'<TS version="2.1" language="{lang}">\n')
    by_file = {}
    for fp, line, en in pairs:
        by_file.setdefault(fp, []).append((line, en))
    for fp in sorted(by_file):
        safe_fp = escape(fp, {'"': '&quot;'})
        out.append(f'<context>\n  <name>{escape(fp)}</name>\n')
        for line, en in by_file[fp]:
            translation = translations.get(en, en)
            out.append(f'  <message>\n    <location filename="{safe_fp}" line="{line}"/>\n')
            out.append(f'    <source>{escape(en)}</source>\n')
            out.append(f'    <translation>{escape(translation)}</translation>\n')
            out.append('  </message>\n')
        out.append('</context>\n')
    out.append('</TS>\n')
    return ''.join(out)

def write_ts(path: str, lang: str, pairs: list):
    with open(path, 'w', encoding='utf-8') as f:
        f.write(render_ts(lang, pairs))

def main():
    check_only = '--check' in sys.argv
    pairs = scan(SRC_DIR)
    targets = [('aletheia_pt_BR.ts', 'pt_BR'), ('aletheia_en.ts', 'en'),
               ('aletheia_es.ts', 'es'), ('aletheia_fr.ts', 'fr'),
               ('aletheia_de.ts', 'de'), ('aletheia_it.ts', 'it')]
    if check_only:
        ok = True
        for name, lang in targets:
            path = os.path.join(OUT_DIR, name)
            expected = render_ts(lang, pairs)
            try:
                with open(path, encoding='utf-8') as f:
                    current = f.read()
            except OSError:
                current = None
            if current != expected:
                print(f"DESATUALIZADO: {path} — corre: python3 scripts/extract_tr.py")
                ok = False
        if ok:
            print('.ts em sincronia com o código-fonte.')
        sys.exit(0 if ok else 1)
    os.makedirs(OUT_DIR, exist_ok=True)
    for name, lang in targets:
        write_ts(os.path.join(OUT_DIR, name), lang, pairs)
    print(f"Extraidos {len(pairs)} strings TR()/I18n::tr() de {SRC_DIR}")
    for name, _ in targets:
        print(f"  -> {os.path.join(OUT_DIR, name)}")

if __name__ == '__main__':
    main()
