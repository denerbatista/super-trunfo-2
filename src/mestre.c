#include <stdio.h>
#include <string.h>

/*
 * NÍVEL MESTRE
 * - Duas cartas pré-definidas.
 * - Menus DINÂMICOS (o 2º não mostra o atributo escolhido no 1º).
 * - Compara DOIS atributos:
 *     * Para cada atributo: maior vence, exceto Densidade (menor vence).
 *     * Soma dos dois atributos (valores brutos) por carta -> maior soma vence.
 * - Usa operador ternário em pontos estratégicos.
 */

typedef struct {
    char estado[3];
    char codigo[8];
    char cidade[64];
    int  populacao;
    float area;
    float pib;
    int  pontos_turisticos;
    float densidade;
    float pib_per_capita;
} Carta;

typedef enum {
    POPULACAO = 1,
    AREA = 2,
    PIB = 3,
    PONTOS = 4,
    DENSIDADE = 5,
    PIB_PER_CAPITA = 6
} Atributo;

static void calcular_derivados(Carta* c) {
    c->densidade = (c->area > 0.0f) ? (c->populacao / c->area) : 0.0f;
    c->pib_per_capita = (c->populacao > 0) ? (c->pib / c->populacao) : 0.0f;
}

static float valor_do_atributo(const Carta* c, Atributo a) {
    switch (a) {
        case POPULACAO:       return (float)c->populacao;
        case AREA:            return c->area;
        case PIB:             return c->pib;
        case PONTOS:          return (float)c->pontos_turisticos;
        case DENSIDADE:       return c->densidade;
        case PIB_PER_CAPITA:  return c->pib_per_capita;
        default:              return 0.0f;
    }
}

static const char* nome_atributo(Atributo a) {
    switch (a) {
        case POPULACAO:       return "População";
        case AREA:            return "Área";
        case PIB:             return "PIB";
        case PONTOS:          return "Pontos Turísticos";
        case DENSIDADE:       return "Densidade Demográfica";
        case PIB_PER_CAPITA:  return "PIB per capita";
        default:              return "Desconhecido";
    }
}

static void exibir_menu_filtrado(int selecionado) {
    puts("=== Super Trunfo — Escolha de atributos ===");
    for (int opt = 1; opt <= 6; ++opt) {
        if (opt == selecionado) continue; // não repetir atributo
        switch (opt) {
            case POPULACAO:      puts("1) População"); break;
            case AREA:           puts("2) Área"); break;
            case PIB:            puts("3) PIB"); break;
            case PONTOS:         puts("4) Pontos Turísticos"); break;
            case DENSIDADE:      puts("5) Densidade Demográfica (MENOR vence)"); break;
            case PIB_PER_CAPITA: puts("6) PIB per capita"); break;
        }
    }
    printf("Escolha uma opção: ");
}

int main(void) {
    Carta c1 = {"SP", "SP01", "São Paulo", 12300000, 1521.0f, 800.0f, 50, 0, 0};
    Carta c2 = {"RJ", "RJ01", "Rio de Janeiro", 6710000, 1200.0f, 380.0f, 40, 0, 0};
    calcular_derivados(&c1);
    calcular_derivados(&c2);

    int op1 = 0, op2 = 0;

    /* Primeiro atributo */
    exibir_menu_filtrado(0);
    if (scanf("%d", &op1) != 1 || op1 < 1 || op1 > 6) {
        puts("Opção inválida para o primeiro atributo.");
        return 1;
    }

    /* Segundo atributo (dinâmico, não repete o primeiro) */
    puts("");
    exibir_menu_filtrado(op1);
    if (scanf("%d", &op2) != 1 || op2 < 1 || op2 > 6 || op2 == op1) {
        puts("Opção inválida para o segundo atributo.");
        return 1;
    }

    Atributo a1 = (Atributo)op1;
    Atributo a2 = (Atributo)op2;

    float c1_a1 = valor_do_atributo(&c1, a1);
    float c2_a1 = valor_do_atributo(&c2, a1);
    float c1_a2 = valor_do_atributo(&c1, a2);
    float c2_a2 = valor_do_atributo(&c2, a2);

    int menor_vence_a1 = (a1 == DENSIDADE);
    int menor_vence_a2 = (a2 == DENSIDADE);

    /* Resultado individual por atributo — usa ternário para definir vencedor textual */
    const char* vencedor_a1 = (c1_a1 == c2_a1) ? "Empate" :
                              ((menor_vence_a1 ? (c1_a1 < c2_a1) : (c1_a1 > c2_a1)) ? c1.cidade : c2.cidade);

    const char* vencedor_a2 = (c1_a2 == c2_a2) ? "Empate" :
                              ((menor_vence_a2 ? (c1_a2 < c2_a2) : (c1_a2 > c2_a2)) ? c1.cidade : c2.cidade);

    /* Soma dos atributos — maior soma vence (regra do desafio) */
    float soma1 = c1_a1 + c1_a2;
    float soma2 = c2_a1 + c2_a2;
    const char* vencedor_final = (soma1 == soma2) ? "Empate" : (soma1 > soma2 ? c1.cidade : c2.cidade);

    printf("\n=== Resultado ===\n");
    printf("Cartas: %s (%s)  VS  %s (%s)\n", c1.cidade, c1.estado, c2.cidade, c2.estado);
    printf("Atributo 1: %s\n", nome_atributo(a1));
    printf("  %-20s: %.6f\n", c1.cidade, c1_a1);
    printf("  %-20s: %.6f\n", c2.cidade, c2_a1);
    printf("  Vencedor no Atributo 1: %s\n\n", vencedor_a1);

    printf("Atributo 2: %s\n", nome_atributo(a2));
    printf("  %-20s: %.6f\n", c1.cidade, c1_a2);
    printf("  %-20s: %.6f\n", c2.cidade, c2_a2);
    printf("  Vencedor no Atributo 2: %s\n\n", vencedor_a2);

    printf("Somas:\n");
    printf("  %-20s: %.6f\n", c1.cidade, soma1);
    printf("  %-20s: %.6f\n", c2.cidade, soma2);

    if (soma1 == soma2) {
        puts("\nResultado Final: Empate!");
    } else {
        printf("\nResultado Final: %s venceu!\n", vencedor_final);
    }

    return 0;
}
