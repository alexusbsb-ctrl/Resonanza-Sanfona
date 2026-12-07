# Resonanz Sanfona

Plugin VST3 de sanfona (acordeão) com síntese por **modelagem física** e teclado na tela. Compilação automática para **Windows** via GitHub Actions.

## Como gerar o plugin
1. Crie um repositório no GitHub e envie todos estes arquivos (incluindo a pasta `.github`).
2. Abra a aba **Actions**: a compilação "Build Windows VST3" roda sozinha (ou clique em *Run workflow*).
3. Ao terminar (~10 min), baixe o artefato **Resonanz-Sanfona-Windows-VST3**.
4. Para gerar um Release com o ZIP anexado, crie uma tag: `git tag v1.0.0 && git push --tags`.

## Instalação
Copie a pasta `Resonanz Sanfona.vst3` para `C:\Program Files\Common Files\VST3` e faça um novo scan de plugins na sua DAW.

## Controles
- **Registro**: Bandoneon, Musette, Master, Clarinete, Violino.
- **Fole**: pressão de ar. Modulation wheel (CC1) e Expressão (CC11) também controlam o fole.
- **Musette**: desafinação entre palhetas (cents).
- **Brilho**, **Corpo** (ressonância da caixa), **Ataque**, **Soltura**, **Reverb**, **Volume**.

## Modelo físico
Cada palheta livre é um oscilador massa-mola auto-excitado pela pressão do fole; o som é o fluxo de ar através da abertura não-linear da palheta, filtrado por ressonâncias de câmara e corpo.

## Compilar localmente (Windows)
Requer Visual Studio 2022 e CMake 3.22+:
```
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```
