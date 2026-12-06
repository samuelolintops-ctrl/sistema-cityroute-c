#ifndef HEAP_H_INCLUDED
#define HEAP_H_INCLUDED

#include "modelos.h"


/* =============================================================================
 *  1. FUNCOES AUXILIARES DA HEAP
 * ========================================================================== */

/*
- Funcao: pai
- Complexidade Temporal: O(1) pior caso
- Retorna o indice do no pai do elemento passado.
*/
int pai(int i);

/*
- Funcao: filho_esquerdo
- Complexidade Temporal: O(1) pior caso
- Retorna o indice do filho esquerdo do elemento passado.
*/
int filho_esquerdo(int i);

/*
- Funcao: filho_direito
- Complexidade Temporal: O(1) pior caso
- Retorna o indice do filho direito do elemento passado.
*/
int filho_direito(int i);

/*
- Funcao: tem_maior_prioridade
- Complexidade Temporal: O(1) pior caso
- Retorna 1 se 'a' sai antes de 'b' (prioridade, depois FIFO), 0 caso contrario.
*/
int tem_maior_prioridade(Pedido_entrega a, Pedido_entrega b);

/*
- Funcao: heap_troca
- Complexidade Temporal: O(1) pior caso
- Realiza a troca entre dois pedidos no vetor da heap com base nos indices ind_a e ind_b.
*/
void heap_troca(Pedido_entrega *vetor_pedidos, int tam, int ind_a, int ind_b);

/*
- Funcao: heap_subir
- Complexidade Temporal: O(log n) pior caso
- Realiza o procedimento heapify-up na heap a partir do indice i.
*/
void heap_subir(Heap *pheap, int i);

/*
- Funcao: heap_descer
- Complexidade Temporal: O(log n) pior caso
- Realiza o procedimento heapify-down na heap a partir do indice i.
*/
void heap_descer(Heap *pheap, int i);

/*
- Funcao: heap_insere_com_ordem
- Complexidade Temporal: O(n) pior caso (devido ao realloc) / O(log n) medio
- Funcao auxiliar interna: insere um pedido preservando sua ordem_chegada e atualizando proximo_ordem.
*/
int heap_insere_com_ordem(Heap *h, Pedido_entrega p);


/* =============================================================================
 *  2. OPERACOES PRINCIPAIS DA FILA DE PRIORIDADE
 * ========================================================================== */

/*
- Funcao: heap_inicializa
- Complexidade Temporal: O(1) pior caso
- Aloca o vetor da heap. Retorna 1 em sucesso, 0 em falha.
*/
int heap_inicializa(Heap *h, int capacidade);

/*
- Funcao: heap_destroi
- Complexidade Temporal: O(1) pior caso
- Libera toda a memoria alocada dinamicamente pelo vetor da heap.
*/
void heap_destroi(Heap *h);

/*
- Funcao: heap_insere
- Complexidade Temporal: O(n) pior caso (devido ao realloc) / O(log n) medio
- Insere um novo pedido na fila mantendo a propriedade da heap. Retorna 1 em sucesso, 0 em falha.
*/
int heap_insere(Heap *h, Pedido_entrega p);

/*
- Funcao: heap_remove_prioritario
- Complexidade Temporal: O(log n) pior caso
- Remove o elemento prioritario (raiz) e copia para 'removido'. Retorna 1 em sucesso, 0 em falha.
*/
int heap_remove_prioritario(Heap *h, Pedido_entrega *removido);

/*
- Funcao: heap_consulta_prioritario
- Complexidade Temporal: O(1) pior caso
- Retorna o ponteiro para o primeiro elemento da fila (prioritario), ou NULL se vazia.
*/
Pedido_entrega *heap_consulta_prioritario(Heap *h);


/* =============================================================================
 *  3. CONSULTAS E EXIBICAO (E AUXILIAR DE PAGINACAO)
 * ========================================================================== */

/*
- Funcao: exibe_pedido
- Complexidade Temporal: O(1) pior caso
- Exibe na tela todos os campos formatados de um pedido de entrega.
*/
void exibe_pedido(Pedido_entrega p);

/*
- Funcao: heap_exibir
- Complexidade Temporal: O(n) pior caso
- Exibe na tela todos os pedidos pendentes na ordem estrutural do vetor da heap.
*/
void heap_exibir(Heap *h);

/*
- Funcao: imprimir_linha_heap
- Complexidade Temporal: O(1) pior caso
- Funcao auxiliar interna: imprime uma linha formatada de pedido pendente na listagem paginada.
*/
void imprimir_linha_heap(void *contexto, int indice);

/*
- Funcao: heap_exibir_paginado
- Complexidade Temporal: O(k) por pagina exibida
- Exibe os pedidos pendentes da heap com navegacao paginada no terminal, destacando o prioritario.
*/
void heap_exibir_paginado(Heap *h, int itens_por_pagina);

/*
- Funcao: heap_existe_destino
- Complexidade Temporal: O(n) pior caso
- Varre o vetor da fila buscando o id_destino. Retorna 1 se existe, 0 caso contrario.
*/
int heap_existe_destino(Heap *h, int id_destino);

/*
- Funcao: heap_existe_codigo
- Complexidade Temporal: O(n) pior caso
- Verifica se existe algum pedido pendente vinculado a um determinado codigo de rastreio (retorna 1 se encontrar, 0 caso contrario).
*/
int heap_existe_codigo(Heap *h, int cod_rastreio);

/*
- Funcao: heap_maior_codigo
- Complexidade Temporal: O(n) pior caso
- Retorna o maior codigo de rastreio presente na fila de pedidos pendentes, ou 0 se vazia.
*/
int heap_maior_codigo(Heap *h);


/* =============================================================================
 *  4. PERSISTENCIA EM ARQUIVO BINARIO
 * ========================================================================== */

/*
- Funcao: salvar_pedidos_bin
- Complexidade Temporal: O(n) pior caso
- Grava o contador proximo_ordem e os pedidos pendentes da heap em um arquivo binario. Retorna 1 em sucesso, 0 em falha.
*/
int salvar_pedidos_bin(Heap *h, char *nome_arquivo);

/*
- Funcao: carregar_pedidos_bin
- Complexidade Temporal: O(n log n) pior caso
- Le os pedidos pendentes de um arquivo binario, preservando ordem_chegada e proximo_ordem, e reconstroi a heap. Retorna 1 em sucesso, 0 se nao existir ou falhar.
*/
int carregar_pedidos_bin(Heap *h, char *nome_arquivo);

#endif // HEAP_H_INCLUDED
