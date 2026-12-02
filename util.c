#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "util.h"


// Funcao de limpar a tela do terminal. Portatil para Windows, Linux e Mac.
void limpa_tela(void){
    int ret;
    #ifdef _WIN32 // Windows
        ret = system("cls");
    #else // Linux e Mac
        ret = system("clear");
    #endif
    (void)ret;
}


// Funcao que limpa o buffer do teclado. Alternativa para o fflush.
void limpa_buffer(void){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}



// Funcao para travar a tela e esperar confirmacao do usuario para prosseguir.
void espera_enter(void){
    printf("\nPressione \033[33mENTER\033[m para continuar...");
    getchar();
}


/*
- Funcao que captura um inteiro valido dentro de um intervalo especificado 
(minimo e maximo estao incluidos nesse intervalo).
- param mensagem: mensagem de comando para o usuario.
- param min: valor minimo que a funcao valida.
- param max: valor maximo que a funcao valida.
- return: valor validado (ou min caso ocorra EOF)
*/
int solicita_int(const char mensagem[], int min, int max){
    int n, valido;
    while(1){
        printf("%s", mensagem);
        valido = scanf("%d", &n);
        if(valido == EOF) return min;
        limpa_buffer();
        if(valido == 1 && n >= min && n <= max) break;
        printf("\nValor invalido! Digite um numero entre %d e %d.", min, max);
        espera_enter();
    }
    return n;
}


/*
- Funcao que captura um numero real valido dentro de um intervalo especificado 
(minimo e maximo estao incluidos nesse intervalo).
- param mensagem: mensagem de comando para o usuario.
- param min: valor minimo que a funcao valida.
- param max: valor maximo que a funcao valida.
- return: valor validado (ou min caso ocorra EOF)
*/
float solicita_float(const char mensagem[], float min, float max){
    float n;
    int valido;
    while(1){
        printf("\n%s", mensagem);
        valido = scanf("%f", &n);
        if(valido == EOF) return min;
        limpa_buffer();
        if(valido == 1 && n >= min && n <= max) break;
        printf("\nValor invalido! Digite um numero entre %.2f e %.2f.", min, max);
        espera_enter();
    }
    return n;
}


/*
- Funcao que captura um numero do tipo double valido dentro de um intervalo 
especificado (minimo e maximo estao incluidos nesse intervalo).
- param mensagem: mensagem de comando para o usuario.
- param min: valor minimo que a funcao valida.
- param max: valor maximo que a funcao valida.
- return: valor validado (ou min caso ocorra EOF)
*/
double solicita_double(const char mensagem[], double min, double max){
    double valor;
    int valido;
    while(1){
        printf("\n%s", mensagem);
        valido = scanf("%lf", &valor);
        if(valido == EOF) return min;
        limpa_buffer();
        if(valido == 1 && valor >= min && valor <= max){
            return valor;
        }
        printf("\nValor invalido! Digite um numero entre %.2f e %.2f.", min, max);
        espera_enter();
    }
}


/*
- Funcao que exibe um comando ao usuario e captura uma string digitada pelo usuario.
- param mensagem: string comando ao usuario.
- param string: vetor a ser manipulado.
- param tam: tamanho do vetor de char de 'string'.
*/
void le_string(const char mensagem[], char string[], size_t tam){
    printf("\n%s", mensagem);
    if(fgets(string, tam, stdin) != NULL){
        size_t pos = strcspn(string, "\n");
        if(string[pos] == '\n'){
            string[pos] = '\0';
        } else {
            limpa_buffer();
        }
    } else if(tam > 0){
        string[0] = '\0';
    }
}


/*
- Funcao para exibir um menu na tela enumerado.
- param lista_opcoes: lista com as opcoes do menu.
- param tam_list: quantidade de itens na lista.
- return: retorna um int definindo a opcao digitada pelo usuario.
*/
int mostra_menu(char **lista_opcoes, int tam_list){
    int opc;
    for (int i = 0; i < tam_list - 1; i++) {
        printf("\n%d. %s", i + 1, lista_opcoes[i]);
    }
    if (tam_list > 0) {
        printf("\n0. %s", lista_opcoes[tam_list - 1]);
    }
    opc = solicita_int("\nDigite sua opcao: ", 0, tam_list - 1);
    return opc;
}


// Verifica se o ponteiro passado como parametro é nulo, encerrando o programa caso a alocação tenha falhado
void verificar_alocacao(void *ptr){
    if(ptr == NULL){
        printf("ERRO: Memoria nao alocada.\nPrograma encerrado");
        exit(1);
    }
}
