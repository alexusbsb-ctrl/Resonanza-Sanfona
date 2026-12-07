# Resonanz Sanfona (VST3)

Sanfona por modelagem física (palhetas livres + guia de onda + ressonância do corpo), com limiter/clipper de segurança e proteção contra NaN/Inf/denormals na saída.

## Compilar no GitHub (Windows)
1. Crie um repositório e envie esta pasta.
2. Aba **Actions** → "Build Windows VST3" roda sozinho (ou clique em *Run workflow*).
3. Baixe o artefato `ResonanzSanfona-VST3-Windows` e copie `Resonanz Sanfona.vst3` para `C:\Program Files\Common Files\VST3\`.

## Compilar localmente
```
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

## Controles
Registro (8', 16'+8', 8'+4', Musette), Musette (cents), Pressão do fole, Ataque, Release, Ruído de ar, Ressonância do corpo, Brilho, Volume, Limiter on/off, Teto do limiter. CC1 (modwheel) e CC11 (expressão) controlam o fole.
