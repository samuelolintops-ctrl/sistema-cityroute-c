#ifndef UTIL_H_INCLUDED
#define UTIL_H_INCLUDED

#include <stddef.h>
#include "modelos.h"

#define PAGINACAO_ITENS_PADRAO 20

// Ponteiro para funcao responsavel por exibir um unico item na listagem paginada
typedef void (*ImprimirItemPaginado)(void *contexto, int indice);


/* =============================================================================
 *  1. CONTROLE DE TERMINAL E MEMORIA
 * ========================================================================== */

/*
- Funcao: limpa_tela
- Complexidade Temporal: O(1) pior caso
- Limpa a tela do terminal de forma portatil (Windows, Linux e Mac).
*/
void limpa_tela(void);

/*
- Funcao: limpa_buffer
- Complexidade Temporal: O(1) medio / O(n) pior caso (onde n e a quantidade de caracteres no buffer)
- Limpa o buffer de entrada do teclado ate a quebra de linha ou EOF.
*/
void limpa_buffer(void);

/*
- Funcao: espera_enter
- Complexidade Temporal: O(1) pior caso
- Pausa a execucao e aguarda o usuario pressionar ENTER para continuar.
*/
void espera_enter(void);

/*
- Funcao: verificar_alocacao
- Complexidade Temporal: O(1) pior caso
- Verifica se o ponteiro passado como parametro e nulo, encerrando o programa caso a alocacao tenha falhado.
*/
void verificar_alocacao(void *ptr);


/* =============================================================================
 *  2. LEITURA E VALIDACAO DE ENTRADAS
 * ========================================================================== */

/*
- Funcao: solicita_int
- Complexidade Temporal: O(1) medio / O(k) pior caso (onde k e o numero de tentativas invalidas)
- Captura e valida um numero inteiro dentro de um intervalo [min, max].
*/
int solicita_int(char mensagem[], int min, int max);

/*
- Funcao: solicita_float
- Complexidade Temporal: O(1) medio / O(k) pior caso (onde k e o numero de tentativas invalidas)
- Captura e valida um numero real dentro de um intervalo [min, max].
*/
float solicita_float(char mensagem[], float min, float max);

/*
- Funcao: solicita_double
- Complexidade Temporal: O(1) medio / O(k) pior caso (onde k e o numero de tentativas invalidas)
- Captura e valida um numero do tipo double dentro de um intervalo [min, max].
*/
double solicita_double(char mensagem[], double min, double max);

/*
- Funcao: le_string
- Complexidade Temporal: O(n) pior caso (onde n e o tamanho maximo da string 'tam')
- Exibe uma mensagem e le uma string da entrada padrao removendo o '\n' e limpando excedentes.
*/
void le_string(char mensagem[], char string[], size_t tam);

/*
- Funcao: le_string_nao_vazia
- Complexidade Temporal: O(n * k) pior caso (onde n e 'tam' e k o numero de tentativas invalidas)
- Exibe uma mensagem e le uma string nao vazia (rejeita entrada vazia ou apenas espacos).
*/
void le_string_nao_vazia(char mensagem[], char string[], size_t tam);

/*
- Funcao: string_para_minusculo
- Complexidade Temporal: O(n), onde n e o tamanho da string.
- Converte todos os caracteres alfabeticos de uma string para minusculo (in-place).
*/
void string_para_minusculo(char *str);

/*
- Funcao: string_para_title
- Complexidade Temporal: O(n), onde n e o tamanho da string.
- Formata uma string no padrao Title Case, colocando a primeira letra de cada palavra em maiusculo e as demais em minusculo.
*/
void string_para_title(char *str);


/* =============================================================================
 *  3. MENUS E EXIBICAO PAGINADA
 * ========================================================================== */

/*
- Funcao: mostra_menu
- Complexidade Temporal: O(n) pior caso (onde n e a quantidade de opcoes 'tam_list')
- Exibe um menu enumerado na tela e retorna a opcao escolhida pelo usuario.
*/
int mostra_menu(char **lista_opcoes, int tam_list);

/*
- Funcao: exibir_paginado
- Complexidade Temporal: O(k) por pagina exibida (onde k e a quantidade de itens por pagina)
- Gerencia a exibicao paginada interativa no terminal para qualquer colecao indexavel.
*/
void exibir_paginado(char *titulo,
                     char *subtitulo,
                     char *cabecalho_tabela,
                     char *separador_tabela,
                     void *contexto,
                     int total_itens,
                     int itens_por_pagina,
                     ImprimirItemPaginado imprimir_item);


/* =============================================================================
 *  4. FORMATACAO AUXILIAR DE PEDIDOS
 * ========================================================================== */

/*
- Funcao: nome_prioridade
- Complexidade Temporal: O(1) pior caso
- Retorna o rotulo textual correspondente ao nivel de prioridade do pedido.
*/
char *nome_prioridade(Prioridade p);

/*
- Funcao: imprimir_linha_pedido
- Complexidade Temporal: O(1) pior caso
- Imprime uma linha formatada de pedido em listagens tabulares paginadas (com sufixo opcional).
*/
void imprimir_linha_pedido(Pedido_entrega *p, int posicao, char *sufixo);

#endif // UTIL_H_INCLUDED
