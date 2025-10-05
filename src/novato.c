#include <stdio.h>
#include <string.h>

/*
 * NÍVEL NOVATO
 * - Duas cartas pré-definidas.
 * - Escolha do atributo é feita DIRETAMENTE NO CÓDIGO pela constante ATTR_TO_COMPARE.
 * - Regras: maior vence, exceto Densidade (menor vence).
 */

typedef struct {
    char estado[3];      // ex: "SP"
    char codigo[8];      // ex: "A01"
    char cidade[64];     // ex: "São Paulo"
    int  populacao;
    float area;          // km2
    float pib;           // em bilhões (ou outra unidade coerente)
    int  pontos_turisticos;
    float densidade;     // calculada = populacao / area
    float pib_per_capita;// calculada = pib / populacao
} Carta;

/* Enum simples para escolher o atributo no código */
typedef enum {
    POPULACAO = 1,
    AREA = 2,
    PIB = 3,
    PONTOS = 4,
    DENSIDADE = 5,
    PIB_PER_CAPITA = 6
} Atributo;

#define ATTR_TO_COMPARE DENSIDADE /* <<< ALTERE AQUI para testar outro atributo */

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

int main(void) {
    Carta c1 = {"SP", "SP01", "São Paulo", 12300000, 1521.0f, 800.0f, 50, 0, 0};
    Carta c2 = {"RJ", "RJ01", "Rio de Janeiro", 6710000, 1200.0f, 380.0f, 40, 0, 0};

    calcular_derivados(&c1);
    calcular_derivados(&c2);

    Atributo a = ATTR_TO_COMPARE;
    float v1 = valor_do_atributo(&c1, a);
    float v2 = valor_do_atributo(&c2, a);

    int menor_vence = (a == DENSIDADE); /* Regra especial */

    printf("Comparação de cartas (Atributo: %s)\n", nome_atributo(a));
    printf("Carta 1 - %s (%s):\n", c1.cidade, c1.estado);
    printf("  População: %d\n  Área: %.2f\n  PIB: %.2f\n  Pontos: %d\n  Densidade: %.4f\n  PIB per capita: %.6f\n",
           c1.populacao, c1.area, c1.pib, c1.pontos_turisticos, c1.densidade, c1.pib_per_capita);
    printf("\nCarta 2 - %s (%s):\n", c2.cidade, c2.estado);
    printf("  População: %d\n  Área: %.2f\n  PIB: %.2f\n  Pontos: %d\n  Densidade: %.4f\n  PIB per capita: %.6f\n\n",
           c2.populacao, c2.area, c2.pib, c2.pontos_turisticos, c2.densidade, c2.pib_per_capita);

    printf("Valores do atributo escolhido:\n");
    printf("  %s: %.6f\n", c1.cidade, v1);
    printf("  %s: %.6f\n\n", c2.cidade, v2);

    if (v1 == v2) {
        printf("Resultado: Empate!\n");
    } else {
        int c1_vence = menor_vence ? (v1 < v2) : (v1 > v2);
        printf("Resultado: %s venceu!\n", c1_vence ? c1.cidade : c2.cidade);
    }
    return 0;
}
