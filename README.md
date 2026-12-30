# 🌫️ HF NoFog – Controle de Neblina por Mapa para DayZ

Mod para **DayZ Standalone** que permite **remover ou restaurar a neblina mapa a mapa** por um arquivo JSON, com o servidor ligado, sem editar scripts nem reempacotar o mod.

O mod roda **somente no servidor**: os jogadores não precisam baixá-lo.

---

## 📦 Dependências

- **DayZ** (`DZ_Data` e `DZ_Scripts`).

---

## ✨ Funcionalidades

- 🌫️ **Remoção de neblina:** neblina comum e neblina volumétrica
- 🔄 **Aplicação sem reinício:** o JSON é relido a cada 10 segundos
- ↩️ **Restauração:** o clima volta a ser controlado pelo jogo
- 📡 **Reenvio do clima:** atualiza quem já está conectado, sem precisar relogar
- ♻️ **Proteção após reinício:** trata sobras de uma remoção anterior
- 🗺️ **Controle por mapa**
- ➕ **Lista sempre completa:** mapas que faltam, inclusive o atual, são adicionados como `0`
- 🛡️ **Proteção do arquivo:** um JSON com erro não é sobrescrito
- 🧩 Usa `modded class`, sem substituir arquivos do jogo

---

## ⚙️ Como funciona

| Método | Comportamento |
|---|---|
| `OnInit()` | Agenda a primeira leitura e as leituras periódicas |
| `HFAtualizar()` | Lê o `Config.json`, completa a lista e remove ou restaura a neblina do mapa atual |
| `HFGuardar()` | Guarda os valores do clima antes da remoção |
| `HFRemover()` | Zera a neblina e desloca a camada volumétrica para baixo |
| `HFRestaurar()` | Devolve os valores guardados e força um novo ciclo de clima |
| `HFReenviar()` | Reenvia os valores 3 e 15 segundos após a restauração |

A primeira leitura acontece cerca de **5 segundos** após a inicialização. Depois, o arquivo é relido a cada **10 segundos**, e a remoção é reaplicada enquanto estiver ativada.

> O mod não define chuva nem temperatura. Na restauração, ele mantém o nublado atual, mas inicia um novo ciclo para o jogo recalcular a neblina.

---

## 🗂️ Arquivo de configuração

Criado automaticamente em:

```
$profile:HF\NoFog\Config.json
```

### Valores padrão

```json
{
    "Mapas": [
        { "Mapa": "chernarusplus", "SemNeblina": 0 },
        { "Mapa": "enoch", "SemNeblina": 0 },
        { "Mapa": "nasdara", "SemNeblina": 0 },
        { "Mapa": "sakhal", "SemNeblina": 0 },
        { "Mapa": "banov", "SemNeblina": 0 },
        { "Mapa": "deerisle", "SemNeblina": 0 }
    ]
}
```

| Campo | Descrição |
|---|---|
| `Mapa` | Nome interno do mundo |
| `SemNeblina` | `1` remove a neblina; `0` deixa o clima normal do mapa |

> ⚠️ **Todos os mapas vêm desativados.** Altere para `1` no mapa desejado e salve. A mudança é aplicada em até 10 segundos.

- Entradas apagadas são recriadas com `0`.
- Um campo `SemNeblina` apagado é regravado na próxima inicialização.
- Se o JSON tiver erro, o mod mantém o estado atual e registra `[HF_NoFog] Erro no Config.json` no log.

---

## ⚠️ Observações

- `0` não cria neblina: o clima daquele momento pode ter muita, pouca ou nenhuma.
- A restauração não reproduz exatamente como o clima estaria se nunca tivesse sido alterado.
- O esbranquiçado no horizonte pode vir do limite de visão (`defaultVisibility` no `serverDZ.cfg`), que o mod não altera.
- Missões que desativam o clima automático (`MissionWeather(true)`) podem não recalcular a neblina.
- Em um teste no Banov e DeerIsle, o servidor já não tinha neblina dinâmica antes da remoção; nesse caso não há diferença visível.
- O log registra uma linha de diagnóstico `[HF_NoFog]` a cada 10 segundos.

---

## 🚀 Instalação

1. Empacote o addon com o prefixo `ZHF_NoFog\NoFog`.
2. Carregue o mod apenas no servidor, com `-servermod=`.
3. Inicie o servidor para gerar o `Config.json`.
4. Ative os mapas desejados e salve o arquivo.

---

## 📁 Estrutura do projeto

```
NoFog/
├── config.cpp
└── scripts/
    └── 5_Mission/
        └── NoFog.c
```

---

## 🧰 Tecnologias

- Enforce Script (DayZ)
- `JsonFileLoader` para persistência
- `modded class`
- `CallQueue` para leitura, reaplicação e reenvio

---

## 👤 Autor

Desenvolvido por **HF**.
