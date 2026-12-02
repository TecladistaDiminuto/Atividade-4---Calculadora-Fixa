// teste de sincronização com o GitHub via VS Code

/*
 * ATIVIDADE: CALCULADORA POS-FIXA (PILHA)
 *
 * Na notacao pos-fixa, o operador vem depois dos operandos:
 *   3 4 +        equivale a  3 + 4                = 7
 *   3 4 + 2 *    equivale a  (3 + 4) * 2          = 14
 *   10 4 - 3 *   equivale a  (10 - 4) * 3         = 18
 *
 * As expressoes usam numeros inteiros nao negativos e os operadores
 * + - * / (divisao inteira), sempre separados por um espaco.
 *
 * Usando a pilha deste projeto, implemente o calculo da expressao.
 * Para cada expressao digitada, o programa deve exibir:
 *   "Resultado: X"                  se a expressao for valida;
 *   "Erro: expressao invalida"      se faltarem operandos para algum
 *                                   operador ou sobrarem numeros no fim;
 *   "Erro: divisao por zero"        se houver divisao por zero.
 */

#include <stdio.h>
#include <string.h>
#include "pilha.h"

#define TAMANHO_MAXIMO 256

int main(void) {
    char expressao[TAMANHO_MAXIMO];
    char *parte;

    while (1) {
        printf("\nExpressao pos-fixa (ou 'fim' para sair): ");
        if (fgets(expressao, TAMANHO_MAXIMO, stdin) == NULL) {
            break;
        }
        expressao[strcspn(expressao, "\n")] = '\0';

        if (strcmp(expressao, "fim") == 0) {
            break;
        }

        parte = strtok(expressao, " ");
        while (parte != NULL) {
            printf("Parte lida: %s\n", parte);
            parte = strtok(NULL, " ");
        }
    }

    printf("Encerrando...\n");
    return 0;
}
