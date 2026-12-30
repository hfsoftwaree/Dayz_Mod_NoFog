# Atualização – HF NoFog

## update_v2

## Resumo

Corrige a remoção e a restauração da neblina, e o mod passa a ser necessário somente no servidor.

## Adicionado

- Novo ciclo de clima após restaurar, para o jogo recalcular a neblina.
- Reenvio dos valores 3 e 15 segundos após a restauração (`HFReenviar()`).
- Tratamento de sobras de uma remoção anterior após reiniciar o servidor.
- Linha de diagnóstico no log a cada 10 segundos.

## Alterado

- A densidade de altura da neblina volumétrica sem neblina voltou de `1.0` para `0.0`.
- O prefixo do addon passou a ser `ZHF_NoFog\NoFog`.
- O mod passa a ser carregado apenas no servidor (`-servermod=`).

## Corrigido

- Comportamento invertido observado em Livonia e Nasdara.
- Neblina que só voltava para o jogador depois de reconectar.
- Restauração que podia manter o clima zerado após reiniciar com `SemNeblina` em `1`.

## Removido

- Bloco `CfgWorlds` do `config.cpp`, incluindo as texturas personalizadas do mapa aberto.

## Como atualizar

1. Substitua o `config.cpp` e o script `scripts/5_Mission/NoFog.c`.
2. Empacote o PBO com o novo prefixo.
3. No servidor, carregue o mod com `-servermod=` e retire-o do `-mod=`.
4. Os jogadores podem remover o mod.
5. Remova o antigo `nofogbanov`, se ainda estiver carregado.

O formato do `Config.json` não mudou, então o arquivo existente pode ser mantido.

---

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
