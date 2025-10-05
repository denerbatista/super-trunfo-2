#include <stdio.h>
#include <string.h>

/*
 * NÍVEL AVENTUREIRO
 * - Duas cartas pré-definidas.
 * - Menu interativo com switch para escolher UM atributo.
 * - Trata opção inválida (default).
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

static void exibir_menu(void) {
    puts("=== Super Trunfo — Atributo para comparar ===");
    puts("1) População");
    puts("2) Área");
    puts("3) PIB");
    puts("4) Pontos Turísticos");
    puts("5) Densidade Demográfica (MENOR vence)");
    puts("6) PIB per capita");
    printf("Escolha uma opção (1-6): ");
}

int main(void) {
    Carta c1 = {"SP", "SP01", "São Paulo", 12300000, 1521.0f, 800.0f, 50, 0, 0};
    Carta c2 = {"RJ", "RJ01", "Rio de Janeiro", 6710000, 1200.0f, 380.0f, 40, 0, 0};
    calcular_derivados(&c1);
    calcular_derivados(&c2);

    int opcao = 0;
    exibir_menu();
    if (scanf("%d", &opcao) != 1) {
        puts("Entrada inválida.");
        return 1;
    }

    switch (opcao) {
        case POPULACAO:
        case AREA:
        case PIB:
        case PONTOS:
        case DENSIDADE:
        case PIB_PER_CAPITA: {
            Atributo a = (Atributo)opcao;
            float v1 = valor_do_atributo(&c1, a);
            float v2 = valor_do_atributo(&c2, a);
            int menor_vence = (a == DENSIDADE);

            printf("\nComparação (Atributo: %s)\n", nome_atributo(a));
            printf("  %s: %.6f\n", c1.cidade, v1);
            printf("  %s: %.6f\n", c2.cidade, v2);

            if (v1 == v2) {
                puts("Resultado: Empate!");
            } else {
                int c1_vence = menor_vence ? (v1 < v2) : (v1 > v2);
                printf("Resultado: %s venceu!\n", c1_vence ? c1.cidade : c2.cidade);
            }
        } break;
        default:
            puts("Opção inválida. Tente novamente.");
    }

    return 0;
}
