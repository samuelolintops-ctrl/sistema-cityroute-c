#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include <ctype.h>
#include <stdbool.h>

#include "util.h"


/* =============================================================================
 *  1. CONTROLE DE TERMINAL E MEMORIA
 * ========================================================================== */

/*
- Limpa a tela do terminal de forma portatil (Windows, Linux e Mac).
- Parametros: nenhum (void).
- Retorno: nenhum (void).
*/
void limpa_tela(void){
    int ret;
    #ifdef _WIN32 // Windows
        ret = system("cls");
    #else // Linux e Mac
        ret = system("clear");
    #endif
    (void)ret;
}

/*
- Limpa o buffer de entrada do teclado ate a quebra de linha ou EOF (alternativa para o fflush).
- Parametros: nenhum (void).
- Retorno: nenhum (void).
*/
void limpa_buffer(void){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

/*
- Pausa a execucao e aguarda confirmacao do usuario (ENTER) para prosseguir.
- Parametros: nenhum (void).
- Retorno: nenhum (void).
*/
void espera_enter(void){
    printf("\nPressione ENTER para continuar...");
    limpa_buffer();
}

/*
- Verifica se o ponteiro passado como parametro e nulo, encerrando o programa caso a alocacao tenha falhado.
- Parametros: ptr (ponteiro generico retornado por alocacao dinamica).
- Retorno: nenhum (void).
*/
void verificar_alocacao(void *ptr){
    if(ptr == NULL){
        printf("ERRO: Memoria nao alocada.\nPrograma encerrado");
        exit(1);
    }
}


/* =============================================================================
 *  2. LEITURA E VALIDACAO DE ENTRADAS
 * ========================================================================== */

/*
- Captura um inteiro valido dentro de um intervalo especificado (minimo e maximo inclusos).
- Parametros: mensagem (comando exibido ao usuario), min (valor minimo) e max (valor maximo).
- Retorno: valor inteiro validado (ou min caso ocorra EOF).
*/
int solicita_int(char mensagem[], int min, int max){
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
- Captura um numero real (float) valido dentro de um intervalo especificado (minimo e maximo inclusos).
- Parametros: mensagem (comando exibido ao usuario), min (valor minimo) e max (valor maximo).
- Retorno: valor float validado (ou min caso ocorra EOF).
*/
float solicita_float(char mensagem[], float min, float max){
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
- Captura um numero do tipo double valido dentro de um intervalo especificado (minimo e maximo inclusos).
- Parametros: mensagem (comando exibido ao usuario), min (valor minimo) e max (valor maximo).
- Retorno: valor double validado (ou min caso ocorra EOF).
*/
double solicita_double(char mensagem[], double min, double max){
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
- Exibe um comando ao usuario e captura uma string digitada removendo o '\n' e limpando excedentes.
- Parametros: mensagem (comando ao usuario), string (vetor de destino) e tam (tamanho maximo do vetor).
- Retorno: nenhum (void).
*/
void le_string(char mensagem[], char string[], size_t tam){
    if(string == NULL || tam == 0) return;
    int limite = (tam > (size_t)INT_MAX) ? INT_MAX : (int)tam;
    printf("\n%s", mensagem);
    if(fgets(string, limite, stdin) != NULL){
        size_t pos = strcspn(string, "\n");
        if(string[pos] == '\n'){
            string[pos] = '\0';
        } else {
            limpa_buffer();
        }
    } else {
        string[0] = '\0';
    }
}

/*
- Exibe um comando ao usuario e captura uma string nao vazia (rejeita entrada vazia ou somente espacos).
- Parametros: mensagem (comando ao usuario), string (vetor de destino) e tam (tamanho maximo do vetor).
- Retorno: nenhum (void).
*/
void le_string_nao_vazia(char mensagem[], char string[], size_t tam){
    if(string == NULL || tam == 0) return;
    while(1){
        le_string(mensagem, string, tam);
        if(feof(stdin)){
            return;
        }
        int tem_conteudo = 0;
        size_t i;
        for(i = 0; string[i] != '\0'; i++){
            if(!isspace((unsigned char)string[i])){
                tem_conteudo = 1;
                break;
            }
        }
        if(tem_conteudo){
            return;
        }
        printf("\nEntrada invalida! O campo nao pode ficar vazio.\n");
    }
}

/*
- Converte todos os caracteres alfabeticos de uma string para minusculo, modificando a string original diretamente.
- Parametros: str (ponteiro para a string terminada em nulo a ser convertida).
- Retorno: nenhum (void).
*/
void string_para_minusculo(char *str) {
    if (!str) return;

    int i;
    for (i = 0; str[i] != '\0'; i++) {
        str[i] = (char)tolower((unsigned char)str[i]);
    }
}

/*
- Formata uma string no padrao Title Case, tornando maiuscula a letra inicial de cada palavra separada por espaco e minusculas as letras restantes.
- Parametros: str (ponteiro para a string terminada em nulo a ser formatada).
- Retorno: nenhum (void).
*/
void string_para_title(char *str) {
    if (!str) return;

    bool inicio_palavra = true;
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        unsigned char c = (unsigned char)str[i];

        if (isspace(c)) {
            inicio_palavra = true;
        } else if (inicio_palavra) {
            str[i] = (char)toupper(c);
            inicio_palavra = false;
        } else {
            str[i] = (char)tolower(c);
        }
    }
}


/* =============================================================================
 *  3. MENUS E EXIBICAO PAGINADA
 * ========================================================================== */

/*
- Exibe um menu enumerado na tela e captura a opcao escolhida pelo usuario.
- Parametros: lista_opcoes (vetor de strings com as opcoes) e tam_list (quantidade de itens na lista).
- Retorno: valor inteiro correspondente a opcao escolhida pelo usuario.
*/
int mostra_menu(char **lista_opcoes, int tam_list){
    int opc;
    int i;
    for (i = 0; i < tam_list - 1; i++) {
        printf("\n%d. %s", i + 1, lista_opcoes[i]);
    }
    if (tam_list > 0) {
        printf("\n0. %s", lista_opcoes[tam_list - 1]);
    }
    opc = solicita_int("\nDigite sua opcao: ", 0, tam_list - 1);
    return opc;
}

/*
- Gerencia a exibicao paginada interativa no terminal para qualquer colecao indexavel.
- Parametros: titulo (cabecalho principal), subtitulo (informacao opcional ou NULL), cabecalho_tabela (linha de colunas), separador_tabela (divisor visual), contexto (dados da colecao), total_itens (quantidade total de registros), itens_por_pagina (quantidade de itens por pagina) e imprimir_item (funcao de exibicao de cada registro).
- Retorno: nenhum (void).
*/
void exibir_paginado(char *titulo,
                     char *subtitulo,
                     char *cabecalho_tabela,
                     char *separador_tabela,
                     void *contexto,
                     int total_itens,
                     int itens_por_pagina,
                     ImprimirItemPaginado imprimir_item){
    if(total_itens <= 0 || imprimir_item == NULL){
        return;
    }

    int por_pagina = itens_por_pagina;
    if(por_pagina <= 0){
        por_pagina = PAGINACAO_ITENS_PADRAO;
    }

    int pagina_atual = 1;
    int opc;

    do{
        int total_paginas = (total_itens + por_pagina - 1) / por_pagina;
        if(pagina_atual > total_paginas) pagina_atual = total_paginas;
        if(pagina_atual < 1) pagina_atual = 1;

        int inicio = (pagina_atual - 1) * por_pagina;
        int fim = inicio + por_pagina;
        if(fim > total_itens) fim = total_itens;

        limpa_tela();
        printf("==================================================================================\n");
        printf(" %s\n", titulo != NULL ? titulo : "LISTAGEM PAGINADA");
        if(subtitulo != NULL && subtitulo[0] != '\0'){
            printf(" %s\n", subtitulo);
        }
        printf(" Pagina %d de %d | Exibindo %d-%d de %d registro(s)\n",
               pagina_atual, total_paginas, inicio + 1, fim, total_itens);
        printf("==================================================================================\n");

        if(cabecalho_tabela != NULL){
            printf("%s\n", cabecalho_tabela);
        }
        if(separador_tabela != NULL){
            printf("%s\n", separador_tabela);
        }

        int i;
        for(i = inicio; i < fim; i++){
            imprimir_item(contexto, i);
        }

        printf("==================================================================================\n");
        printf(" 1. Proxima pagina | 2. Pagina anterior | 3. Selecionar pagina | 0. Voltar\n");
        printf("==================================================================================\n");

        opc = solicita_int("Escolha uma opcao: ", 0, 3);

        switch(opc){
            case 1:
                if(pagina_atual < total_paginas){
                    pagina_atual++;
                } else {
                    printf("\nVoce ja esta na ultima pagina.");
                    espera_enter();
                }
                break;

            case 2:
                if(pagina_atual > 1){
                    pagina_atual--;
                } else {
                    printf("\nVoce ja esta na primeira pagina.");
                    espera_enter();
                }
                break;

            case 3:
                pagina_atual = solicita_int("\nInforme o numero da pagina: ", 1, total_paginas);
                break;

            case 0:
                break;
        }
    } while(opc != 0);
}


/* =============================================================================
 *  4. FORMATACAO AUXILIAR DE PEDIDOS
 * ========================================================================== */

/*
- Retorna a descricao textual de um nivel de prioridade de entrega.
- Parametros: p (valor enumerado Prioridade).
- Retorno: string descrevendo a prioridade.
*/
char *nome_prioridade(Prioridade p){
    if(p == PRIORIDADE_EXPRESSA) return "EXPRESSA";
    if(p == PRIORIDADE_VIP) return "VIP";
    if(p == PRIORIDADE_CONVENCIONAL) return "CONVENCIONAL";
    return "DESCONHECIDA";
}

/*
- Imprime uma linha formatada de pedido em listagens tabulares paginadas.
- Parametros: p (ponteiro para Pedido_entrega), posicao (numero da linha exibida) e sufixo (texto opcional ao final da linha ou NULL).
- Retorno: nenhum (void).
*/
void imprimir_linha_pedido(Pedido_entrega *p, int posicao, char *sufixo){
    if(p == NULL){
        return;
    }
    printf(" %-5d | %-10d | %-12s | %-8d | %8.2f | %10.2f | %-7lu%s\n",
           posicao,
           p->cod_rastreio,
           nome_prioridade(p->prioridade),
           p->id_destino,
           p->peso_pacote,
           p->valor,
           p->ordem_chegada,
           sufixo != NULL ? sufixo : "");
}
