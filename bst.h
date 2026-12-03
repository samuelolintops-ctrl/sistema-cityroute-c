#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "modelos.h"

/*
* Funcao: altura 
* Complexidade Temporal: O(1)
* Retorna altura da árvore (AVL) de pontos de entregas.
*/
int altura(NoBST* raiz);

/*
- Funcao: atualizar_altura
- Complexidade Temporal: O(1)
- Retorna vazio (recalcula e atualiza a altura de um nó com base nas alturas dos seus filhos).
*/
void atualizar_altura(NoBST* no);

/*
* Funcao: fator_de_Balanceamento
* Complexidade Temporal: O(1)
* Retorna fator de balanceamento da árvore (AVL) de pontos de entregas.
*/
int fator_de_Balanceamento(NoBST* raiz);

/*
* Função: rotacao_esquerda
* Complexidade temporal: O(1)
* Retorna um ponteiro para a nova raiz da subárvore após a rotação.
*/
NoBST* rotacao_esquerda(NoBST* raiz);

/*
* Função: rotacao_direita
* Complexidade temporal: O(1)
* Retorna um ponteiro para a nova raiz da subárvore após a rotação.
*/
NoBST* rotacao_direita(NoBST* raiz);

/*
* Funcao: balancear_NoBST 
* Complexidade Temporal: O(1)
* Retorna o ponteiro para o nó inicial da árvore (AVL) de pontos de entregas.
*/ 
NoBST* balancear_NoBST(NoBST* raiz);


/*
* Funcao: cadastrar_ponto
* Complexidade Temporal: O(log n) medio / O(log n) pior caso
* Retorna o ponteiro para o nó inicial da árvore (BST) de pontos de entregas. 
*/ 
NoBST* cadastrar_ponto(NoBST* raiz, int id_ponto, char nome_local[TAM_NOME_LOCAL], double latitude, double longitude); 

/*
* Funcao: buscar_ponto 
* Complexidade Temporal: O(log n) medio / O(log n) pior caso
* Retorna o ponteiro para o nó do ponto de entrega. 
*/ 
NoBST* buscar_ponto (NoBST* raiz, int id_ponto); 

/*
* Funcao: listar_pontos
* Complexidade Temporal: O(n)
* Retorna vazio (apenas imprime todos os elementos em ordem crescente - percurso em ordem).
*/ 
void listar_pontos (NoBST* raiz); 

/*
* Funcao: minimo_ponto 
* Complexidade Temporal: O(log n) medio / O(log n) pior caso
* Retorna o ponteiro mais a esquerda de todos, ou seja, o com o menor id_ponto
*/ 
NoBST* minimo_ponto(NoBST* raiz);

/*
* Funcao: remover_ponto 
* Complexidade Temporal: O(log n) medio / O(log n) pior caso
* Retorna o ponteiro para o nó inicial da árvore (BST) de pontos de entregas. 
*/ 
NoBST* remover_ponto(NoBST* raiz, int id_ponto); 

/*
* Funcao: liberar_arvore
* Complexidade Temporal: O(n) - percurso pos-ordem (post-order)
* retorna NULL para a raiz da arvore BST
*/ 
NoBST* liberar_arvore(NoBST* raiz); 

/*
* Funcao: salvar_pontos_bin
* Complexidade Temporal: O(n)
* Grava todos os pontos de entrega da arvore em um arquivo binario (percurso pre-ordem).
* Retorna 1 em sucesso, 0 em falha.
*/
int salvar_pontos_bin(NoBST* raiz, const char *nome_arquivo);

/*
* Funcao: carregar_pontos_bin
* Complexidade Temporal: O(n log n) medio / O(n log n) pior caso
* Le os pontos de entrega de um arquivo binario e reconstroi a arvore BST/AVL.
*/
NoBST* carregar_pontos_bin(NoBST* raiz, const char *nome_arquivo);

#endif //  BST_H_INCLUDED


