#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include <stdio.h>
#include "modelos.h"


/* =============================================================================
 *  1. FUNCOES AUXILIARES DE BALANCEAMENTO (AVL)
 * ========================================================================== */

/*
- Funcao: altura
- Complexidade Temporal: O(1) pior caso
- Retorna a altura armazenada no no da arvore (AVL) de pontos de entrega.
*/
int altura(NoBST* raiz);

/*
- Funcao: atualizar_altura
- Complexidade Temporal: O(1) pior caso
- Recalcula e atualiza a altura de um no com base nas alturas dos seus filhos.
*/
void atualizar_altura(NoBST* raiz);

/*
- Funcao: fator_de_balanceamento
- Complexidade Temporal: O(1) pior caso
- Retorna o fator de balanceamento do no na arvore (AVL) de pontos de entrega.
*/
int fator_de_balanceamento(NoBST* raiz);

/*
- Funcao: rotacao_esquerda
- Complexidade Temporal: O(1) pior caso
- Realiza rotacao simples a esquerda e retorna a nova raiz da subarvore.
*/
NoBST* rotacao_esquerda(NoBST* raiz);

/*
- Funcao: rotacao_direita
- Complexidade Temporal: O(1) pior caso
- Realiza rotacao simples a direita e retorna a nova raiz da subarvore.
*/
NoBST* rotacao_direita(NoBST* raiz);

/*
- Funcao: balancear_no_bst
- Complexidade Temporal: O(1) pior caso
- Verifica o fator de balanceamento e aplica rotacoes AVL, retornando a nova raiz da subarvore.
*/
NoBST* balancear_no_bst(NoBST* raiz);


/* =============================================================================
 *  2. OPERACOES PRINCIPAIS DA BST
 * ========================================================================== */

/*
- Funcao: cadastrar_ponto
- Complexidade Temporal: O(log n) medio / O(log n) pior caso
- Insere um novo ponto de entrega na arvore (AVL) e retorna o ponteiro para a raiz atualizada.
*/
NoBST* cadastrar_ponto(NoBST* raiz, int id_ponto, char nome_local[TAM_NOME_LOCAL], double latitude, double longitude);

/*
- Funcao: buscar_ponto
- Complexidade Temporal: O(log n) medio / O(log n) pior caso
- Busca um ponto de entrega pelo ID e retorna o ponteiro para o no encontrado ou NULL.
*/
NoBST* buscar_ponto(NoBST* raiz, int id_ponto);

/*
- Funcao: minimo_ponto
- Complexidade Temporal: O(log n) medio / O(log n) pior caso
- Retorna o ponteiro mais a esquerda da arvore (no com menor id_ponto) ou NULL.
*/
NoBST* minimo_ponto(NoBST* raiz);

/*
- Funcao: remover_ponto
- Complexidade Temporal: O(log n) medio / O(log n) pior caso
- Remove um ponto de entrega pelo ID, rebalanceia a arvore e retorna a raiz atualizada.
*/
NoBST* remover_ponto(NoBST* raiz, int id_ponto);

/*
- Funcao: liberar_arvore
- Complexidade Temporal: O(n) pior caso (percurso pos-ordem)
- Libera toda a memoria alocada pelos nos da arvore e retorna NULL.
*/
NoBST* liberar_arvore(NoBST* raiz);


/* =============================================================================
 *  3. CONSULTAS, CONTAGEM E LISTAGEM (E AUXILIARES DE PAGINACAO)
 * ========================================================================== */

/*
- Funcao: listar_pontos
- Complexidade Temporal: O(n) pior caso
- Imprime todos os pontos de entrega em ordem crescente de ID (percurso em ordem).
*/
void listar_pontos(NoBST* raiz);

/*
- Funcao: bst_contar_pontos
- Complexidade Temporal: O(n) pior caso
- Retorna a quantidade total de pontos de entrega armazenados na arvore.
*/
int bst_contar_pontos(NoBST* raiz);

/*
- Funcao: bst_maior_id
- Complexidade Temporal: O(log n) pior caso (em arvore AVL)
- Retorna o maior id_ponto cadastrado na arvore, ou 0 caso esteja vazia.
*/
int bst_maior_id(NoBST* raiz);

/*
- Funcao: bst_coletar_ids
- Complexidade Temporal: O(n) pior caso
- Preenche um vetor previamente alocado com os IDs dos pontos da arvore em ordem crescente.
*/
void bst_coletar_ids(NoBST* raiz, int *ids, int *pos);

/*
- Funcao: bst_coletar_ponteiros
- Complexidade Temporal: O(n) pior caso
- Funcao auxiliar interna: coleta ponteiros para os pontos em ordem crescente para listagem paginada.
*/
void bst_coletar_ponteiros(NoBST* raiz, Ponto_entrega **vetor, int *pos);

/*
- Funcao: imprimir_linha_ponto
- Complexidade Temporal: O(1) pior caso
- Funcao auxiliar interna: imprime uma linha formatada de ponto de entrega na listagem paginada.
*/
void imprimir_linha_ponto(void *contexto, int indice);

/*
- Funcao: listar_pontos_paginado
- Complexidade Temporal: O(n) para indexacao em ordem + O(k) por pagina exibida
- Exibe todos os pontos de entrega em ordem crescente de ID com navegacao paginada no terminal.
*/
void listar_pontos_paginado(NoBST* raiz, int itens_por_pagina);


/* =============================================================================
 *  4. PERSISTENCIA EM ARQUIVO BINARIO (E AUXILIAR RECURSIVA)
 * ========================================================================== */

/*
- Funcao: salvar_pontos_bin_rec
- Complexidade Temporal: O(n) pior caso
- Funcao auxiliar interna: percorre a arvore em pre-ordem gravando cada ponto no arquivo binario.
*/
int salvar_pontos_bin_rec(NoBST* raiz, FILE *arq);

/*
- Funcao: salvar_pontos_bin
- Complexidade Temporal: O(n) pior caso
- Grava todos os pontos de entrega da arvore em arquivo binario (percurso pre-ordem). Retorna 1 em sucesso, 0 em falha.
*/
int salvar_pontos_bin(NoBST* raiz, char *nome_arquivo);

/*
- Funcao: carregar_pontos_bin
- Complexidade Temporal: O(n log n) medio / O(n log n) pior caso
- Le os pontos de entrega de um arquivo binario e reconstroi a arvore BST/AVL.
*/
NoBST* carregar_pontos_bin(NoBST* raiz, char *nome_arquivo);

#endif // BST_H_INCLUDED
