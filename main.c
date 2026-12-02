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
#include <ctype.h>
#include <stdlib.h>

#define TAMANHO_MAXIMO 256

int main(void) {
    char expressao[TAMANHO_MAXIMO];
    char *parte;

    while(1) {
    
        printf("\nExpressao pos-fixa (ou 'fim' para sair): ");
        if (fgets(expressao, TAMANHO_MAXIMO, stdin) == NULL) {
            break;
        }
        expressao[strcspn(expressao, "\n")] = '\0';

        if (strcmp(expressao, "fim") == 0) {
            break;
        }
        
        Pilha*p = pilha_criar();
        int erro = 0;

        parte = strtok(expressao, " ");
        while (parte != NULL) {
            
            if (strlen(parte)==1&&(parte[0]=='+'||parte[0]=='-'||parte[0]=='*'||parte[0]=='/')){
                int b, a;
                if (!pilha_desempilhar(p, &b) || !pilha_desempilhar(p, &a)) {
                    printf("Erro: expressao invalida\n");
                    erro = 1;
                    break;
                }
                if (parte[0] == '/' && b == 0) {
                    printf("Erro: divisao por zero\n");
                    erro = 1;
                    break;
                }
                int resultado;
                switch (parte[0]) {
                    case '+': resultado = a + b; break;
                    case '-': resultado = a - b; break;
                    case '*': resultado = a * b; break;
                    case '/': resultado = a / b; break;
                }
                pilha_empilhar(p, resultado);
            
            } else{
               int eh_numero = 1;
               
               for(int i=0;parte[i]!='\0';i++){
                   if(!isdigit((unsigned char)parte[i])){
                       eh_numero = 0;
                       break;
                   }
               }
               if (eh_numero) {
                   int numero = atoi(parte);
                   pilha_empilhar(p, numero);
               } else {
                   printf("Erro: expressao invalida\n");
                   erro = 1;
                   break;
               }
            }
            parte = strtok(NULL, " ");
        }
        if (!erro) {
            int resultado_final;
            if (!pilha_desempilhar(p, &resultado_final)||!pilha_vazia(p)) {
                printf("Erro: expressao invalida\n");
            } else {
                printf("Resultado: %d\n", resultado_final);
            }
        }
        pilha_destruir(p);
    }

    printf("Encerrando...\n");
    return 0;
}
