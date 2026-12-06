#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "util.h"
#include "modelos.h"
#include "bst.h"


/* =============================================================================
 *  1. FUNCOES AUXILIARES DE BALANCEAMENTO (AVL)
 * ========================================================================== */

/*
- Retorna a altura armazenada de um no na arvore binaria.
- Parametros: raiz (ponteiro para o no atual da arvore NoBST).
- Retorno: inteiro representando a altura do no (-1 se o no for nulo).
*/
int altura(NoBST* raiz){
    return (raiz == NULL) ? -1 : raiz->altura;
}

/*
- Recalcula e atualiza a altura de um no com base nos filhos.
- Parametros: raiz (ponteiro para o no da arvore NoBST a ser atualizado).
- Retorno: nenhum (void).
*/
void atualizar_altura(NoBST* raiz){
    // Caso base: subarvore vazia possui altura -1
    if (raiz == NULL){
        return;
    }

    // Calcula a altura das subarvores esquerda e direita
    int alt_esq = altura(raiz->esq);
    int alt_dir = altura(raiz->dir);
    raiz->altura = (alt_esq > alt_dir ? alt_esq : alt_dir) + 1;
}

/*
- Calcula o fator de balanceamento (FB) de um no a partir da diferenca de altura dos filhos.
- Parametros: raiz (ponteiro para o no da arvore NoBST a ser avaliado).
- Retorno: inteiro com o valor do FB (0 se o no for nulo).
*/
int fator_de_balanceamento(NoBST* raiz){
    // Protecao para no nulo
    if (raiz == NULL){
        return 0;
    }
    return altura(raiz->esq) - altura(raiz->dir);
}

/*
- Realiza uma rotacao simples a esquerda para corrigir desbalanceamento na subarvore direita.
- Parametros: raiz (ponteiro para o no desbalanceado).
- Retorno: ponteiro para a nova raiz da subarvore rotacionada.
*/
NoBST* rotacao_esquerda(NoBST* raiz){
    // Protecao contra ponteiro nulo ou ausencia de filho a direita
    if (raiz == NULL || raiz->dir == NULL) {
        return raiz;
    }

    /*
    Salva o filho direito como nova raiz da subarvore
    Preserva a subarvore esquerda da nova raiz para reanexa-la
    Realiza a troca dos ponteiros entre a raiz antiga e a nova
    */
    NoBST* nova_raiz = raiz->dir;
    NoBST* subarvore_temp = nova_raiz->esq;

    nova_raiz->esq = raiz;
    raiz->dir = subarvore_temp;

    atualizar_altura(raiz);
    atualizar_altura(nova_raiz);

    return nova_raiz;
}

/*
- Realiza uma rotacao simples a direita para corrigir desbalanceamento na subarvore esquerda.
- Parametros: raiz (ponteiro para o no desbalanceado).
- Retorno: ponteiro para a nova raiz da subarvore rotacionada.
*/
NoBST* rotacao_direita(NoBST* raiz){
    // Protecao contra ponteiro nulo
    if (raiz == NULL || raiz->esq == NULL) {
        return raiz;
    }

    /*
    Salva o filho esquerdo como nova raiz da subarvore
    Preserva a subarvore direita da nova raiz para reanexa-la
    Realiza a troca dos ponteiros entre a raiz antiga e a nova
    */
    NoBST* nova_raiz = raiz->esq;
    NoBST* subarvore_temp = nova_raiz->dir;

    nova_raiz->dir = raiz;
    raiz->esq = subarvore_temp;

    atualizar_altura(raiz);
    atualizar_altura(nova_raiz);

    return nova_raiz;
}

/* =============================================================================
 *  2. OPERACOES PRINCIPAIS DA BST
 * ========================================================================== */

/*
- Verifica o fator de balanceamento do no e aplica rotacoes simples ou duplas (AVL).
- Parametros: raiz (ponteiro para o no da arvore NoBST a ser balanceado).
- Retorno: ponteiro para a raiz da subarvore devidamente balanceada.
*/
NoBST* balancear_no_bst(NoBST* raiz){
    // Protecao para no nulo
    if (raiz == NULL) {
        return NULL;
    }

    int fb = fator_de_balanceamento(raiz);

    // Desbalanceado para esquerda (rotacao a direita - simples ou dupla)
    if (fb > 1) {
        // Caso seja dupla
        if (fator_de_balanceamento(raiz->esq) < 0) {
            raiz->esq = rotacao_esquerda(raiz->esq);
        }
        return rotacao_direita(raiz);
    }

    // Desbalanceado para direita (rotacao a esquerda - simples ou dupla)
    if (fb < -1) {
        // Caso seja dupla
        if (fator_de_balanceamento(raiz->dir) > 0) {
            raiz->dir = rotacao_direita(raiz->dir);
        }
        return rotacao_esquerda(raiz);
    }

    return raiz;
}


/* =============================================================================
 *  2. OPERACOES PRINCIPAIS DA BST
 * ========================================================================== */

/*
- Insere um novo ponto de entrega na arvore sem permitir IDs duplicados, formatando o nome em Title Case e rebalanceando a estrutura.
- Parametros: raiz (ponteiro para a raiz da arvore), id_ponto (codigo unico), nome_local (nome do local), latitude e longitude (coordenadas).
- Retorno: ponteiro para a raiz atualizada da arvore NoBST.
*/
NoBST* cadastrar_ponto(NoBST* raiz, int id_ponto, char nome_local[TAM_NOME_LOCAL], double latitude, double longitude){
    // Caso a arvore esteja vazia, aloca e inicializa o novo no
    if (raiz == NULL) {
        NoBST* novo = (NoBST*) malloc(sizeof(NoBST));
        verificar_alocacao(novo);

        memset(&novo->dados, 0, sizeof(Ponto_entrega));
        novo->dados.id_ponto = id_ponto;
        novo->altura = 0;

        strncpy(novo->dados.nome_local, nome_local, TAM_NOME_LOCAL - 1);
        novo->dados.nome_local[TAM_NOME_LOCAL - 1] = '\0'; // Garante o fim da string
        string_para_title(novo->dados.nome_local);

        novo->dados.latitude = latitude;
        novo->dados.longitude = longitude;

        novo->esq = NULL;
        novo->dir = NULL;
        return novo;
    }

    // Procura na arvore se ja existe um no com esse id_ponto que quer cadastrar
    if (id_ponto < raiz->dados.id_ponto) {
        raiz->esq = cadastrar_ponto(raiz->esq, id_ponto, nome_local, latitude, longitude);
    } else if (id_ponto > raiz->dados.id_ponto) {
        raiz->dir = cadastrar_ponto(raiz->dir, id_ponto, nome_local, latitude, longitude);
    } else {
        // Caso o ID ja exista na arvore
        printf("Aviso: Ponto com ID %d ja cadastrado.\n", id_ponto);
        return raiz;
    }

    atualizar_altura(raiz);

    // Apos a adicao realiza o possivel balanceamento que retornara a nova raiz
    return balancear_no_bst(raiz);
}

/*
- Busca recursivamente um ponto de entrega na arvore atraves do codigo identificador.
- Parametros: raiz (ponteiro para a raiz da arvore NoBST) e id_ponto (codigo do ponto buscado).
- Retorno: ponteiro para o no encontrado ou NULL caso nao exista na arvore.
*/
NoBST* buscar_ponto(NoBST* raiz, int id_ponto){
    // Caso base: arvore vazia ou fim da busca sem encontrar o elemento
    if (raiz == NULL) {
        return NULL;
    }

    // Caso base: ponto encontrado
    if (id_ponto == raiz->dados.id_ponto) {
        return raiz;
    }

    // Recursao que vai dividindo a arvore e descartando metade sempre
    if (id_ponto < raiz->dados.id_ponto) {
        return buscar_ponto(raiz->esq, id_ponto);
    } else {
        return buscar_ponto(raiz->dir, id_ponto);
    }
}

/*
- Localiza o no com o menor id_ponto da arvore ou subarvore fornecida.
- Parametros: raiz (ponteiro para o no inicial da busca).
- Retorno: ponteiro para o no mais a esquerda ou NULL se a arvore estiver vazia.
*/
NoBST* minimo_ponto(NoBST* raiz){
    // Protecao para arvore vazia
    if (raiz == NULL) {
        return NULL;
    }
    // Avanca continuamente para a esquerda ate encontrar o menor elemento
    while (raiz->esq != NULL) {
        raiz = raiz->esq;
    }
    return raiz;
}

/*
- Remove um ponto de entrega da arvore tratando os casos de folha, 1 filho e 2 filhos, e rebalanceia.
- Parametros: raiz (ponteiro para a raiz da arvore NoBST) e id_ponto (codigo do ponto a ser excluido).
- Retorno: ponteiro para a raiz atualizada da arvore (ou NULL se ficar vazia).
*/
NoBST* remover_ponto(NoBST* raiz, int id_ponto){
    // Caso base: arvore vazia ou ponto nao encontrado
    if (raiz == NULL) {
        return NULL;
    }

    // Busca recursivamente o no a ser removido
    if (id_ponto < raiz->dados.id_ponto) {
        raiz->esq = remover_ponto(raiz->esq, id_ponto);

    } else if (id_ponto > raiz->dados.id_ponto) {
        raiz->dir = remover_ponto(raiz->dir, id_ponto);

    } else {
        // Caso 1: No folha (sem filhos)
        if (raiz->esq == NULL && raiz->dir == NULL) {
            free(raiz);
            return NULL;
        }
        // Caso 2: No com apenas 1 filho (a direita ou a esquerda)
        if (raiz->esq == NULL) {
            NoBST* temp = raiz->dir;
            free(raiz);
            return temp;
        }
        if (raiz->dir == NULL) {
            NoBST* temp = raiz->esq;
            free(raiz);
            return temp;
        }
        // Caso 3: No com 2 filhos (substitui pelo sucessor in-order)
        NoBST* sucessor = minimo_ponto(raiz->dir);
        raiz->dados = sucessor->dados;
        raiz->dir = remover_ponto(raiz->dir, sucessor->dados.id_ponto);
    }

    atualizar_altura(raiz);

    return balancear_no_bst(raiz);
}

/*
- Libera toda a memoria alocada para os nos da arvore utilizando percurso pos-ordem (post-order).
- Parametros: raiz (ponteiro para a raiz da arvore NoBST).
- Retorno: NULL para aterrar o ponteiro da raiz na chamada.
*/
NoBST* liberar_arvore(NoBST* raiz){
    // Caso base: subarvore vazia
    if (raiz == NULL) {
        return NULL;
    }

    // Libera as subarvores esquerda e direita antes de liberar o no pai
    liberar_arvore(raiz->esq);
    liberar_arvore(raiz->dir);
    free(raiz);

    return NULL;
}


/* =============================================================================
 *  3. CONSULTAS, CONTAGEM E LISTAGEM (E AUXILIARES DE PAGINACAO)
 * ========================================================================== */

/*
- Percorre recursivamente a arvore em ordem (in-order) e exibe os pontos em ordem crescente de ID.
- Parametros: raiz (ponteiro para a raiz da arvore NoBST).
- Retorno: nenhum (void).
*/
void listar_pontos(NoBST* raiz){
    // Caso base: subarvore vazia
    if (raiz == NULL) {
        return;
    }

    // Visita subarvore esquerda, imprime o no atual e visita subarvore direita
    listar_pontos(raiz->esq);
    printf("ID: %d | Local: %s | Lat: %.6f | Lon: %.6f\n",
           raiz->dados.id_ponto,
           raiz->dados.nome_local,
           raiz->dados.latitude,
           raiz->dados.longitude);
    listar_pontos(raiz->dir);
}

/*
- Conta recursivamente o numero total de nos (pontos de entrega) presentes na arvore.
- Parametros: raiz (ponteiro para a raiz da arvore NoBST).
- Retorno: inteiro representando a quantidade total de pontos cadastrados.
*/
int bst_contar_pontos(NoBST* raiz){
    if (raiz == NULL) {
        return 0;
    }
    return 1 + bst_contar_pontos(raiz->esq) + bst_contar_pontos(raiz->dir);
}

/*
- Percorre o ramo mais a direita da arvore para obter o maior id_ponto cadastrado.
- Parametros: raiz (ponteiro para a raiz da arvore NoBST).
- Retorno: inteiro correspondente ao maior id_ponto ou 0 se a arvore estiver vazia.
*/
int bst_maior_id(NoBST* raiz){
    if (raiz == NULL) {
        return 0;
    }
    while (raiz->dir != NULL) {
        raiz = raiz->dir;
    }
    return raiz->dados.id_ponto;
}

/*
- Percorre a arvore em ordem e preenche um vetor com os IDs de todos os pontos cadastrados.
- Parametros: raiz (raiz da arvore), ids (vetor de destino alocado) e pos (ponteiro para o indice atual de insercao).
- Retorno: nenhum (void).
*/
void bst_coletar_ids(NoBST* raiz, int *ids, int *pos){
    if (raiz == NULL || ids == NULL || pos == NULL) {
        return;
    }
    bst_coletar_ids(raiz->esq, ids, pos);
    ids[(*pos)++] = raiz->dados.id_ponto;
    bst_coletar_ids(raiz->dir, ids, pos);
}

/*
- Funcao auxiliar interna: coleta ponteiros para os pontos de entrega em ordem crescente para indexacao paginada.
- Parametros: raiz (raiz da arvore), vetor (vetor de ponteiros de destino) e pos (ponteiro para o indice atual).
- Retorno: nenhum (void).
*/
void bst_coletar_ponteiros(NoBST* raiz, Ponto_entrega **vetor, int *pos){
    if (raiz == NULL) {
        return;
    }
    bst_coletar_ponteiros(raiz->esq, vetor, pos);
    vetor[(*pos)++] = &raiz->dados;
    bst_coletar_ponteiros(raiz->dir, vetor, pos);
}

/*
- Funcao auxiliar interna: imprime uma linha formatada de ponto de entrega na listagem paginada.
- Parametros: contexto (vetor de ponteiros para Ponto_entrega) e indice (posicao na listagem).
- Retorno: nenhum (void).
*/
void imprimir_linha_ponto(void *contexto, int indice){
    Ponto_entrega **lista = (Ponto_entrega **) contexto;
    Ponto_entrega *p = lista[indice];
    printf(" %-5d | %-10d | %-32.32s | %10.6f | %11.6f\n",
           indice + 1,
           p->id_ponto,
           p->nome_local,
           p->latitude,
           p->longitude);
}

/*
- Exibe todos os pontos de entrega em ordem crescente de ID com navegacao paginada no terminal.
- Parametros: raiz (ponteiro para a raiz da arvore NoBST) e itens_por_pagina (quantidade de itens por pagina).
- Retorno: nenhum (void).
*/
void listar_pontos_paginado(NoBST* raiz, int itens_por_pagina){
    int total = bst_contar_pontos(raiz);
    if (total == 0) {
        printf("Nenhum ponto de entrega cadastrado.\n");
        espera_enter();
        return;
    }

    Ponto_entrega **vetor = (Ponto_entrega **) malloc(sizeof(Ponto_entrega *) * (size_t)total);
    verificar_alocacao(vetor);

    int pos = 0;
    bst_coletar_ponteiros(raiz, vetor, &pos);

    exibir_paginado(
        "PONTOS DE ENTREGA CADASTRADOS (ORDEM CRESCENTE DE ID)",
        NULL,
        " #     | ID Ponto   | Local                            | Latitude   | Longitude",
        "-------+------------+----------------------------------+------------+------------",
        vetor,
        total,
        itens_por_pagina,
        imprimir_linha_ponto
    );

    free(vetor);
}


/* =============================================================================
 *  4. PERSISTENCIA EM ARQUIVO BINARIO (E AUXILIAR RECURSIVA)
 * ========================================================================== */

/*
- Funcao auxiliar interna: percorre recursivamente a arvore em pre-ordem e grava cada Ponto_entrega no arquivo binario.
- Parametros: raiz (no atual da arvore) e arq (ponteiro para arquivo binario aberto).
- Retorno: 1 em caso de sucesso, 0 em caso de erro de escrita.
*/
int salvar_pontos_bin_rec(NoBST* raiz, FILE *arq) {
    if (raiz == NULL) {
        return 1;
    }

    if (fwrite(&raiz->dados, sizeof(Ponto_entrega), 1, arq) != 1) {
        return 0;
    }

    if (!salvar_pontos_bin_rec(raiz->esq, arq)) {
        return 0;
    }

    return salvar_pontos_bin_rec(raiz->dir, arq);
}

/*
- Grava todos os pontos de entrega da arvore em um arquivo binario.
- Parametros: raiz (ponteiro para a raiz da arvore) e nome_arquivo (caminho do arquivo).
- Retorno: 1 em caso de sucesso, 0 em caso de erro ao abrir ou gravar o arquivo.
*/
int salvar_pontos_bin(NoBST* raiz, char *nome_arquivo) {
    if (nome_arquivo == NULL) {
        return 0;
    }

    FILE *arq = fopen(nome_arquivo, "wb");
    if (arq == NULL) {
        return 0;
    }

    int ok = salvar_pontos_bin_rec(raiz, arq);
    fclose(arq);
    return ok;
}

/*
- Le os pontos de entrega salvos em um arquivo binario e reconstroi a arvore BST/AVL.
- Parametros: raiz (ponteiro para a raiz atual da arvore) e nome_arquivo (caminho do arquivo).
- Retorno: ponteiro para a raiz atualizada da arvore.
*/
NoBST* carregar_pontos_bin(NoBST* raiz, char *nome_arquivo) {
    if (nome_arquivo == NULL) {
        return raiz;
    }

    FILE *arq = fopen(nome_arquivo, "rb");
    if (arq == NULL) {
        return raiz;
    }

    Ponto_entrega ponto_lido;
    while (fread(&ponto_lido, sizeof(Ponto_entrega), 1, arq) == 1) {
        ponto_lido.nome_local[TAM_NOME_LOCAL - 1] = '\0';
        raiz = cadastrar_ponto(
            raiz,
            ponto_lido.id_ponto,
            ponto_lido.nome_local,
            ponto_lido.latitude,
            ponto_lido.longitude
        );
    }

    fclose(arq);
    return raiz;
}
