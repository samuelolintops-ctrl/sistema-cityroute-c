#ifndef REGISTROS_H_INCLUDED
#define REGISTROS_H_INCLUDED

#include "modelos.h"


/* =============================================================================
 *  1. OPERACOES PRINCIPAIS DO HISTORICO
 * ========================================================================== */

/*
- Funcao: registrar_pedido_processado
- Complexidade Temporal: O(1) pior caso
- Insere um pedido processado no inicio da lista encadeada e retorna a nova cabeca.
*/
Historico *registrar_pedido_processado(Historico *cabeca, Pedido_entrega *p);

/*
- Funcao: consultar_pedido_historico
- Complexidade Temporal: O(n) pior caso
- Realiza busca linear na lista pelo codigo de rastreio (flag == 1 exibe o resultado; flag == 0 busca silenciosa).
*/
Historico *consultar_pedido_historico(Historico *cabeca, int cod_rastreio, int flag);

/*
- Funcao: liberar_historico
- Complexidade Temporal: O(n) pior caso
- Varre a lista encadeada aplicando free() em todos os nos e pedidos associados.
*/
void liberar_historico(Historico *cabeca);


/* =============================================================================
 *  2. CONSULTAS AUXILIARES DO HISTORICO
 * ========================================================================== */

/*
- Funcao: historico_contar
- Complexidade Temporal: O(n) pior caso
- Conta quantos pedidos validos estao registrados na lista encadeada do historico.
*/
int historico_contar(Historico *cabeca);

/*
- Funcao: historico_proxima_ordem
- Complexidade Temporal: O(n) pior caso
- Retorna o proximo valor seguro de ordem_chegada estritamente acima de todos os registros do historico.
*/
unsigned long historico_proxima_ordem(Historico *cabeca);

/*
- Funcao: historico_maior_codigo
- Complexidade Temporal: O(n) pior caso
- Retorna o maior codigo de rastreio registrado no historico, ou 0 caso esteja vazio.
*/
int historico_maior_codigo(Historico *cabeca);


/* =============================================================================
 *  3. IMPRESSAO E EXIBICAO PAGINADA (E AUXILIAR DE PAGINACAO)
 * ========================================================================== */

/*
- Funcao: imprimir_historico
- Complexidade Temporal: O(1) pior caso
- Imprime os detalhes de um unico pedido processado recebido por parametro.
*/
void imprimir_historico(Historico *cabeca);

/*
- Funcao: consultar_historico
- Complexidade Temporal: O(n) pior caso
- Percorre toda a lista encadeada imprimindo os pedidos ja despachados.
*/
void consultar_historico(Historico *cabeca);

/*
- Funcao: imprimir_linha_historico
- Complexidade Temporal: O(1) pior caso
- Funcao auxiliar interna: imprime uma linha formatada de pedido despachado na listagem paginada.
*/
void imprimir_linha_historico(void *contexto, int indice);

/*
- Funcao: exibir_historico_paginado
- Complexidade Temporal: O(n) para indexacao + O(k) por pagina exibida
- Exibe uma lista de historico com navegacao paginada usando titulo e subtitulo informados.
*/
void exibir_historico_paginado(Historico *cabeca, char *titulo, char *subtitulo, int itens_por_pagina);

/*
- Funcao: consultar_historico_paginado
- Complexidade Temporal: O(n) para indexacao + O(k) por pagina exibida
- Exibe o historico de pedidos despachados com navegacao paginada no terminal.
*/
void consultar_historico_paginado(Historico *cabeca, int itens_por_pagina);

/*
- Funcao: consultar_historico_paginado_por_despachante
- Complexidade Temporal: O(n) para filtragem/indexacao + O(k) por pagina exibida
- Exibe de forma paginada apenas os pedidos despachados pelo login informado (ou todos se login for NULL).
*/
void consultar_historico_paginado_por_despachante(Historico *cabeca, char *login_despachante, char *nome_despachante, int itens_por_pagina);


/* =============================================================================
 *  4. PERSISTENCIA EM ARQUIVOS (BINARIO E TEXTO)
 * ========================================================================== */

/*
- Funcao: carregar_historico_bin
- Complexidade Temporal: O(n) pior caso
- Le os pedidos salvos de um arquivo binario e reconstroi a lista encadeada do historico.
*/
Historico *carregar_historico_bin(Historico *cabeca, char *nome_arquivo);

/*
- Funcao: salvar_historico_bin
- Complexidade Temporal: O(n) pior caso
- Grava os pedidos do historico em um arquivo binario. Retorna 1 em sucesso, 0 em falha.
*/
int salvar_historico_bin(Historico *cabeca, char *nome_arquivo);

/*
- Funcao: salvar_historico_txt
- Complexidade Temporal: O(n) pior caso
- Salva todos os pedidos da lista encadeada do historico em um arquivo de texto. Retorna 1 em sucesso, 0 em falha.
*/
int salvar_historico_txt(Historico *cabeca, char *nome_arquivo);

#endif // REGISTROS_H_INCLUDED
