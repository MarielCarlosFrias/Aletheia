# Releases e assinatura GPG

Este documento explica como publicar uma release do Aletheia e como
ativá-la a ser assinada com GPG.

## O que já está pronto no repositório

- O workflow `release.yml` gera `SHA256SUMS` com os SHA256 de todos os
  artefactos e publica-o na release.
- Se o secret `GPG_PRIVATE_KEY` estiver definido no repositório, o passo
  "Sign checksums with GPG" cria `SHA256SUMS.asc` (assinatura destacada)
  e publica-o junto dos pacotes. Se o secret não existir, a release
  segue apenas com `SHA256SUMS` (sem assinatura).

## Como ativar a assinatura (uma vez por mantenedor)

1. Gerar uma chave GPG (se ainda não tiveres uma):

   ```bash
   gpg --full-generate-key
   ```

   Escolhe RSA 4096 (ou Ed25519), um comentário tipo "Aletheia releases",
   e um email que controles (idealmente o mesmo do commit).

2. Exportar a chave privada em ASCII-armored:

   ```bash
   gpg --armor --export-secret-keys <KEYID> > aletheia_release_key.asc
   ```

   Trata esse ficheiro como segredo: não o commites, apaga-o após o upload.

3. No GitHub: Settings → Secrets and variables → Actions → New repository
   secret:
   - `GPG_PRIVATE_KEY`: conteúdo completo de `aletheia_release_key.asc`
   - `GPG_PASSPHRASE`: a passphrase usada no passo 1

4. Publicar a chave **pública** para que os utilizadores possam verificar:

   ```bash
   gpg --armor --export <KEYID> | curl -T - https://keyserver.ubuntu.com
   ```

   e/ou colocar o fingerprint no perfil do GitHub e/ou no README.

5. Fazer uma release de teste (ex.: tag `v1.4.4-rc1` removendo depois) ou
   confiar num workflow_dispatch e conferir se `SHA256SUMS.asc` aparece nos
   assets.

## Verificar downloads (utilizadores)

```bash
sha256sum --check SHA256SUMS
# Se a release incluir SHA256SUMS.asc:
gpg --keyserver keyserver.ubuntu.com --recv-keys <FINGERPRINT>
gpg --verify SHA256SUMS.asc SHA256SUMS
sha256sum --check SHA256SUMS
```

## Nota sobre confiança

A assinatura prova que o ficheiro veio de quem detém a chave privada.
Publicar o fingerprint no perfil do GitHub do mantenedor e/ou assinar o
tag da release (git tag -s vX.Y.Z) dá a cadeia de confiança completa.
