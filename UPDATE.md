# Atualização – HF NoFog

## update_v1

## Resumo

A neblina agora é ligada e desligada pelo `Config.json` com o servidor em execução.

## Adicionado

- Releitura do `Config.json` a cada 10 segundos.
- Restauração da neblina ao mudar `SemNeblina` para `0`.
- Controle da altura da neblina volumétrica (`SetDynVolFogHeightBias`).
- Mensagens no log quando a neblina é removida ou restaurada.

## Alterado

- A densidade de altura da neblina volumétrica sem neblina passou de `0.0` para `1.0`.
- A reaplicação passou de 60 para 10 segundos.
- A lógica de leitura foi reunida em `HFAtualizar()`.

## Corrigido

- Mudanças no JSON não precisam mais de reinício.
- Entradas apagadas são recriadas com `0`, sem alterar as demais.
- Campos apagados são regravados na primeira leitura após iniciar o servidor.

## Removido

- Métodos `HFLoadNoFog()`, `HFFindMap()`, `HFMapEnabled()` e `HFApplyNoFog()`.

## Como atualizar

1. Substitua o script em `scripts/5_Mission` por `NoFog.c`, sem deixar o antigo na pasta.
2. Empacote e assine o PBO.
3. Atualize o mod no servidor e nos clientes.

O formato do `Config.json` não mudou, então o arquivo existente pode ser mantido. O `config.cpp` também não mudou.
