# 🌫️ HF NoFog – Controle de Neblina por Mapa para DayZ

Mod para **DayZ Standalone** que permite **remover ou restaurar a neblina mapa a mapa** por um arquivo JSON, com o servidor ligado, sem editar scripts nem reempacotar o mod. Também substitui a **textura do mapa aberto** em alguns mapas.

---

## 📦 Dependências

- **DayZ** (`DZ_Data` e `DZ_Scripts`).
- **Texturas do mapa:** o `config.cpp` aponta para arquivos em `DayOne\DayOne\data` e `Banov\Banov\data`. Esses arquivos precisam estar disponíveis no jogo para as texturas aparecerem.

---

## ✨ Funcionalidades

- 🌫️ **Remoção de neblina:** neblina comum e neblina volumétrica
- 🔄 **Aplicação sem reinício:** o JSON é relido a cada 10 segundos
- ↩️ **Restauração:** ao desativar, voltam os valores guardados antes da remoção
- 🗺️ **Controle por mapa**
- ➕ **Lista sempre completa:** mapas que faltam, inclusive o atual, são adicionados como `0`
- 🛡️ **Proteção do arquivo:** um JSON com erro não é sobrescrito
- 🖼️ **Texturas de mapa** personalizadas
- 🧩 Usa `modded class`, sem substituir arquivos do jogo

---

## ⚙️ Como funciona

| Método | Comportamento |
|---|---|
| `OnInit()` | Agenda a primeira leitura e as leituras periódicas |
| `HFAtualizar()` | Lê o `Config.json`, completa a lista e remove ou restaura a neblina do mapa atual |
| `HFGuardar()` | Guarda os valores do clima antes da remoção |
| `HFRemover()` | Aplica os valores sem neblina |
| `HFRestaurar()` | Devolve os valores guardados |

A primeira leitura acontece cerca de **5 segundos** após a inicialização. Depois, o arquivo é relido a cada **10 segundos**, e a remoção é reaplicada enquanto estiver ativada.

> O mod altera apenas a neblina. Chuva, nuvens e temperatura não são modificadas por ele.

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
| `SemNeblina` | `1` remove a neblina; `0` mantém ou restaura o clima |

> ⚠️ **Todos os mapas vêm desativados.** Altere para `1` no mapa desejado e salve. A mudança é aplicada em até 10 segundos.

- Entradas apagadas são recriadas com `0`.
- Um campo `SemNeblina` apagado é regravado na próxima inicialização.
- Se o JSON tiver erro, o mod mantém o estado atual e registra `[HF_NoFog] Erro no Config.json` no log.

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
2. Carregue o mod com `-mod=` no servidor e nos clientes.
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
- `CallQueue` para leitura e reaplicação periódicas

---

## 👤 Autor

Desenvolvido por **HF**.
