# Super Trunfo em C — Nível Novato, Aventureiro e Mestre

Solução completa (3 níveis) para o desafio **Super Trunfo** usando C, com foco em estruturas de decisão (`if`, `if/else`, `switch`) e operador ternário.

## Estrutura do repositório

```
super-trunfo-2/
├── Makefile
├── README.md
└── src/
    ├── novato.c
    ├── aventureiro.c
    └── mestre.c
```

## Como compilar

Requer um compilador C (por exemplo, `gcc`).

```bash
# compilar todos
make

# ou compilar individualmente
make novato
make aventureiro
make mestre
```

## Como executar

```bash
# nível Novato (atributo fixo escolhido no código)
./bin/novato

# nível Aventureiro (menu para escolher 1 atributo)
./bin/aventureiro

# nível Mestre (menus dinâmicos para escolher 2 atributos diferentes)
./bin/mestre
```

> Dica (Linux/macOS): se aparecer “Permissão negada”, rode `chmod +x ./bin/*` antes de executar.

## O que cada nível faz

- **Novato**: compara *duas cartas pré-definidas* por **um único atributo** (configurado no código). Calcula e exibe **densidade demográfica** e **PIB per capita**. Regra: **maior vence**, exceto **densidade** (menor vence).
- **Aventureiro**: inclui **menu interativo com `switch`** para o usuário escolher **um** dos atributos numéricos. Trata opção inválida com `default`. Exibe valores e resultado.
- **Mestre**: menus **dinâmicos** — após escolher o 1º atributo, ele **não aparece** no 2º menu. Compara **dois atributos** (regra geral: maior vence, exceto densidade). Depois **soma os valores dos dois atributos** por carta e decide o vencedor pela **maior soma** (empate tratado). Usa **operador ternário** para simplificar lógicas.

## Exemplos de atributos

- População (int)
- Área (float)
- PIB (float)
- Pontos Turísticos (int)
- **Densidade** (float) = População / Área  → **menor vence na comparação de atributo**
- **PIB per capita** (float) = PIB / População

---

Feito com ❤️ para fins didáticos.
