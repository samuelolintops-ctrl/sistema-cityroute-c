#ifndef REGISTROS_H_INCLUDED
#define REGISTROS_H_INCLUDED

#include "modelos.h"

/*
- Funcao: registrar_pedido_processado 
- Complexidade Temporal: O(1) pior caso
- Insere um pedido processado no inicio da lista encadeada.
 */
Historico *registrar_pedido_processado(Historico *cabeca, Pedido_entrega *p);

/*
- Funcao: consultar_historico
- Complexidade Temporal: O(n) pior caso
- Percorre toda a lista encadeada imprimindo os pedidos ja despachados.
 */
void consultar_historico(Historico *cabeca);

/*
- Funcao: historico_existe_codigo
- Complexidade Temporal: O(n) pior caso
- Realiza uma busca linear na lista pelo codigo de rastreamento.
 */
int historico_existe_codigo(Historico *cabeca, int cod_rastreio);

/*
- Funcao: consultar_pedido_historico
- Complexidade Temporal: O(n) pior caso
- Realiza uma busca linear na lista pelo codigo de rastreamento.
 */
Historico *consultar_pedido_historico(Historico *cabeca, int cod_rastreio, int flag);

/*
- Funcao: liberar_historico
- Complexidade Temporal: O(n) pior caso
- Varre a lista encadeada aplicando free() em todos os nós.
 */
void liberar_historico(Historico *cabeca);

/*
- Funcao: imprimir_historico
- Complexidade Temporal: O(1) pior caso
- Imprime os detalhes (rastreio, valor, peso e prioridade) de um unico pedido processado recebido por parametro.
 */
void imprimir_historico(Historico *cabeca);

/*
- Funcao: carregar_historico_bin
- Complexidade temporal: O(n), pois lê cada um dos n registros do arquivo e insere em O(1)
- Le os pedidos salvos de um arquivo binario e reconstroi a lista encadeada do historico
 */
Historico *carregar_historico_bin(Historico *cabeca, const char *nome_arquivo);

/*
- Funcao: salvar_historico_bin
- Complexidade temporal: O(n), pois percorre todos os n nós da lista encadeada
- Grava os pedidos do histórico em um arquivo binário
 */
int salvar_historico_bin(Historico *cabeca, const char *nome_arquivo);

/*
- Funcao: salvar_historico_txt
- Complexidade Temporal: O(n), pois percorre cada um dos n nós da lista uma única vez
- Salva todos os pedidos da lista encadeada do histórico em um arquivo de texto
 */
int salvar_historico_txt(Historico *cabeca, const char *nome_arquivo);

#endif 