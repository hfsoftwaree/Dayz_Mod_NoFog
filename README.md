# 🌫️ HF NoFog – Remoção de Neblina por Mapa para DayZ

Mod para **DayZ Standalone** que permite **desativar a neblina mapa a mapa** através de um arquivo JSON, sem precisar editar scripts nem reempacotar o mod. Também substitui a **textura do mapa aberto** em alguns mapas.

---

## 📦 Dependências

- **DayZ** (`DZ_Data` e `DZ_Scripts`).
- **Texturas do mapa:** o `config.cpp` aponta para arquivos em `DayOne\DayOne\data` e `Banov\Banov\data`. Esses arquivos precisam estar disponíveis no jogo para as texturas aparecerem.

---

## ✨ Funcionalidades

- 🌫️ **Remoção de neblina:** zera a neblina comum e a neblina volumétrica
- 🗺️ **Controle por mapa:** cada mapa é ligado ou desligado separadamente
- ⚙️ **Configuração por JSON**, criada automaticamente na primeira execução
- ➕ **Detecção do mapa atual:** se o mapa não estiver na lista, ele é adicionado
- 🛡️ **Proteção do arquivo:** um JSON com erro não é sobrescrito
- 🖼️ **Texturas de mapa** personalizadas
- 🧩 Usa `modded class`, sem substituir arquivos do jogo

---

## ⚙️ Como funciona

| Método | Comportamento |
|---|---|
| `OnInit()` | Carrega a configuração e, se o mapa atual estiver ativado, agenda a remoção da neblina |
| `HFLoadNoFog()` | Lê o `Config.json`, adiciona os mapas que faltam e salva o arquivo |
| `HFFindMap()` | Procura um mapa na lista, sem diferenciar maiúsculas de minúsculas |
| `HFMapEnabled()` | Verifica se o mapa atual está com `SemNeblina` ativado e registra o nome do mapa no log |
| `HFApplyNoFog()` | Zera os limites e o valor da neblina, além da densidade da neblina volumétrica |

A remoção é aplicada **5 segundos** após a inicialização e reaplicada a cada **60 segundos**.

> Apenas a neblina é alterada. Chuva, nuvens e temperatura continuam como estavam.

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
| `SemNeblina` | `1` remove a neblina; `0` mantém o clima original |

> ⚠️ **Todos os mapas vêm desativados.** Altere `SemNeblina` para `1` no mapa desejado e **reinicie o servidor**.

Se o JSON tiver erro, o mod não altera a neblina e registra no log uma mensagem começando com `[HF_NoFog]`.

---

## 🖼️ Texturas de mapa

| Mapa | Textura |
|---|---|
| Chernarus | `DayOne\DayOne\data\chernarus_4k_co.paa` |
| Livonia (Enoch) | `DayOne\DayOne\data\enoch_4k_co.paa` |
| Nasdara | `DayOne\DayOne\data\nasdara_4k_co.paa` |
| Sakhal | `DayOne\DayOne\data\sakhal_4k_co.paa` |
| Banov | `Banov\Banov\data\map_BANOV_co.paa` |
| Deer Isle | `Banov\Banov\data\map_deerisle_co.paa` |

As texturas são definidas no `config.cpp` e **não dependem** do `Config.json`.

---

## 🚀 Instalação

1. Empacote o addon com o prefixo `zhfbrpack\NoFog`.
2. Carregue o mod com `-mod=` no servidor e nos clientes, para que os jogadores vejam as texturas de mapa.
3. Inicie o servidor uma vez para gerar o `Config.json`.
4. Ative os mapas desejados e reinicie.

---

## 📁 Estrutura do projeto

```
NoFog/
├── config.cpp
└── scripts/
    └── 5_Mission/
        └── MissionServer.c
```

> Ajuste os nomes conforme os arquivos reais do seu projeto.

---

## 🧰 Tecnologias

- Enforce Script (DayZ)
- `JsonFileLoader` para persistência
- `modded class`
- `CallQueue` para reaplicação periódica

---

## 👤 Autor

Desenvolvido por **HF**.
