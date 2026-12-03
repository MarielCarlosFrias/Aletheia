#!/usr/bin/env python3
"""Extrai pares TR("pt", "en") e I18n::tr("pt", "en") do codigo-fonte para .ts.

Gera translations/aletheia_pt_BR.ts e translations/aletheia_en.ts a partir dos
chamados TR(ptBr, en) / I18n::tr(ptBr, en) nos ficheiros .cpp/.h. Estes .ts
podem depois ser editados no Qt Linguist.

Uso: python3 scripts/extract_tr.py [src_dir]
       python3 scripts/extract_tr.py --check   # sai com erro se os .ts estiverem desatualizados
"""
import re
import sys
import os
from xml.sax.saxutils import escape

ROOT_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_cli_args = [a for a in sys.argv[1:] if not a.startswith('--')]
SRC_DIR = _cli_args[0] if _cli_args else os.path.join(ROOT_DIR, "src")
OUT_DIR = os.path.join(ROOT_DIR, "translations")

# Captura TR("pt", "en") e I18n::tr("pt", "en"), tolerando escapes e quebras.
TR_RE = re.compile(
    r'(?:TR|I18n::tr)\s*\(\s*"((?:[^"\\]|\\.)*)"\s*,\s*"((?:[^"\\]|\\.)*)"\s*\)',
    re.DOTALL)

def unescape(s: str) -> str:
    """Converte escapes C++ numa string real (\\\\ primeiro para nao corromper)."""
    return (s.replace("\\\\", "\x00")
             .replace('\\"', '"').replace("\\n", "\n")
             .replace("\\t", "\t").replace("\x00", "\\"))

def scan(root: str):
    pairs = []  # (ficheiro, linha, pt, en)
    seen = set()
    for dirpath, dirnames, files in os.walk(root):
        dirnames.sort()  # ordem deterministica entre execucoes
        for f in sorted(files):
            if not f.endswith((".cpp", ".h")):
                continue
            path = os.path.join(dirpath, f)
            try:
                text = open(path, encoding="utf-8").read()
            except OSError:
                continue
            try:
                rel = os.path.relpath(path, ROOT_DIR)
            except ValueError:
                rel = path
            for m in TR_RE.finditer(text):
                line = text[:m.start()].count("\n") + 1
                pt = unescape(m.group(1))
                en = unescape(m.group(2))
                key = (pt, en)
                if key in seen:
                    continue
                seen.add(key)
                pairs.append((rel, line, pt, en))
    return pairs

def render_ts(lang: str, pairs: list) -> str:
    """Gera o conteudo .ts agrupado por ficheiro de origem."""
    out = []
    out.append('<?xml version="1.0" encoding="utf-8"?>\n')
    out.append('<!DOCTYPE TS>\n')
    out.append(f'<TS version="2.1" language="{lang}">\n')
    by_file = {}
    for fp, line, pt, en in pairs:
        by_file.setdefault(fp, []).append((line, pt, en))
    for fp in sorted(by_file):
        safe_fp = escape(fp, {'"': '&quot;'})
        out.append(f'<context>\n  <name>{escape(fp)}</name>\n')
        for line, pt, en in by_file[fp]:
            out.append(f'  <message>\n    <location filename="{safe_fp}" line="{line}"/>\n')
            out.append(f'    <source>{escape(pt)}</source>\n')
            if lang.startswith("pt"):
                out.append(f'    <translation>{escape(pt)}</translation>\n')
            else:
                out.append(f'    <translation>{escape(en)}</translation>\n')
            out.append('  </message>\n')
        out.append('</context>\n')
    out.append('</TS>\n')
    return ''.join(out)

def write_ts(path: str, lang: str, pairs: list):
    with open(path, "w", encoding="utf-8") as f:
        f.write(render_ts(lang, pairs))

def main():
    check_only = '--check' in sys.argv
    pairs = scan(SRC_DIR)
    if check_only:
        ok = True
        for name, lang in (('aletheia_pt_BR.ts', 'pt_BR'), ('aletheia_en.ts', 'en')):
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
            print(".ts em sincronia com o código-fonte.")
        sys.exit(0 if ok else 1)
    os.makedirs(OUT_DIR, exist_ok=True)
    write_ts(os.path.join(OUT_DIR, "aletheia_pt_BR.ts"), "pt_BR", pairs)
    write_ts(os.path.join(OUT_DIR, "aletheia_en.ts"), "en", pairs)
    print(f"Extraidos {len(pairs)} pares TR()/I18n::tr() de {SRC_DIR}")
    print(f"  -> {OUT_DIR}/aletheia_pt_BR.ts")
    print(f"  -> {OUT_DIR}/aletheia_en.ts")

if __name__ == "__main__":
    main()
