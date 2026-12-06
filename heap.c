#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <limits.h>
#include "util.h"
#include "modelos.h"
#include "heap.h"


/* =============================================================================
 *  1. FUNCOES AUXILIARES DA HEAP
 * ========================================================================== */

/*
- Retorna o indice do no pai de um elemento no vetor da heap.
- Parametros: i (indice do elemento atual).
- Retorno: indice inteiro correspondente ao no pai.
*/
int pai(int i){
    return (i - 1) / 2;
}

/*
- Retorna o indice do filho esquerdo de um elemento no vetor da heap.
- Parametros: i (indice do elemento atual).
- Retorno: indice inteiro correspondente ao filho esquerdo.
*/
int filho_esquerdo(int i){
    return 2 * i + 1;
}

/*
- Retorna o indice do filho direito de um elemento no vetor da heap.
- Parametros: i (indice do elemento atual).
- Retorno: indice inteiro correspondente ao filho direito.
*/
int filho_direito(int i){
    return 2 * i + 2;
}

/*
- Compara dois pedidos para determinar qual possui maior precedencia (prioridade e desempate FIFO).
- Parametros: a (primeiro pedido) e b (segundo pedido).
- Retorno: 1 se 'a' sai antes de 'b', 0 caso contrario.
*/
int tem_maior_prioridade(Pedido_entrega a, Pedido_entrega b){
    // Avalia as prioridades
    if(a.prioridade < b.prioridade) return 1;
    if(a.prioridade > b.prioridade) return 0;

    // Desempate FIFO
    if(a.ordem_chegada < b.ordem_chegada) return 1;
    else return 0;
}

/*
- Realiza a troca entre dois pedidos no vetor da heap com base nos indices ind_a e ind_b.
- Parametros: vetor_pedidos (vetor de dados), tam (tamanho do vetor), ind_a e ind_b (indices a trocar).
- Retorno: nenhum (void).
*/
void heap_troca(Pedido_entrega *vetor_pedidos, int tam, int ind_a, int ind_b){
    // Verifica se o ponteiro e os indices sao validos
    if(vetor_pedidos == NULL || tam <= 0 || ind_a < 0 || ind_b < 0 || ind_a >= tam || ind_b >= tam) return;

    // Realiza a troca
    Pedido_entrega aux = vetor_pedidos[ind_a];
    vetor_pedidos[ind_a] = vetor_pedidos[ind_b];
    vetor_pedidos[ind_b] = aux;
}

/*
- Realiza o procedimento heapify-up a partir do indice i, restaurando a propriedade de prioridade da arvore.
- Parametros: pheap (ponteiro para a estrutura Heap) e i (indice inicial do elemento).
- Retorno: nenhum (void).
*/
void heap_subir(Heap *pheap, int i){
    // Protecao contra ponteiros nulos, fila vazia ou indice fora dos limites
    if(pheap == NULL || pheap->dados == NULL || pheap->tamanho <= 0 || i < 0 || i >= pheap->tamanho) return;

    int pai_i;
    while(i > 0){
        pai_i = pai(i);
        if(tem_maior_prioridade(pheap->dados[i], pheap->dados[pai_i])){
            heap_troca(pheap->dados, pheap->tamanho, i, pai_i);
            i = pai_i; // Continua a verificacao na nova posicao
        }
        // Se a propriedade esta satisfeita, quebra o loop
        else{
            break;
        }
    }
}

/*
- Realiza o procedimento heapify-down a partir do indice i, restaurando a propriedade de prioridade da arvore.
- Parametros: pheap (ponteiro para a estrutura Heap) e i (indice inicial do elemento).
- Retorno: nenhum (void).
*/
void heap_descer(Heap *pheap, int i){
    if(pheap == NULL || pheap->dados == NULL || pheap->tamanho <= 0 || i < 0 || i >= pheap->tamanho){
        return;
    }
    int filho_esq, filho_dir, maior_filho;
    while(1){
        filho_esq = filho_esquerdo(i);
        filho_dir = filho_direito(i);
        // Se nem o filho esquerdo existe, i ja e uma folha
        if (filho_esq >= pheap->tamanho){
            break;
        }
        // Descobre qual dos filhos tem mais prioridade entre si
        maior_filho = filho_esq; // Assume o esquerdo como prioritario
        if(filho_dir < pheap->tamanho && tem_maior_prioridade(pheap->dados[filho_dir], pheap->dados[filho_esq])){
            maior_filho = filho_dir; // Se direito tem maior prioridade, o candidato vira o direito
        }
        // Verifica se o filho vencedor tem mais prioridade que o pai (i)
        if(tem_maior_prioridade(pheap->dados[maior_filho], pheap->dados[i])){
            heap_troca(pheap->dados, pheap->tamanho, i, maior_filho);
            i = maior_filho; // Continua a verificacao na nova posicao
        }
        else{
            break; // O pai ja tem mais prioridade que ambos os filhos
        }
    }
}

/*
- Funcao auxiliar interna: insere um pedido preservando sua ordem_chegada e dobrando a capacidade quando necessario.
- Parametros: h (ponteiro para a Heap) e p (estrutura Pedido_entrega ja com ordem_chegada definida).
- Retorno: 1 em caso de sucesso, 0 em caso de falha ou dados invalidos.
*/
int heap_insere_com_ordem(Heap *h, Pedido_entrega p){
    if(h == NULL || h->dados == NULL || h->tamanho < 0 || h->tamanho > h->capacidade || h->capacidade <= 0){
        return 0;
    }
    if(p.valor <= 0.0 || p.peso_pacote <= 0.0){
        return 0;
    }
    if(h->capacidade == h->tamanho){
        if(h->capacidade > INT_MAX / 2) return 0; // Evita overflow de int ao dobrar a capacidade
        int nova_capacidade = h->capacidade * 2;
        Pedido_entrega *temp = realloc(h->dados, sizeof(Pedido_entrega) * (size_t)nova_capacidade);
        verificar_alocacao(temp);
        h->dados = temp;
        h->capacidade = nova_capacidade;
    }
    if(p.ordem_chegada >= h->proximo_ordem){
        h->proximo_ordem = p.ordem_chegada + 1;
    }
    h->dados[h->tamanho] = p;
    h->tamanho += 1;
    heap_subir(h, h->tamanho - 1);
    return 1;
}


/* =============================================================================
 *  2. OPERACOES PRINCIPAIS DA FILA DE PRIORIDADE
 * ========================================================================== */

/*
- Inicializa a fila de prioridade alocando dinamicamente o vetor inicial de pedidos.
- Parametros: h (ponteiro para a Heap) e capacidade (capacidade inicial desejada).
- Retorno: 1 em caso de sucesso, 0 em caso de falha. Se a alocacao falhar, encerra o programa.
*/
int heap_inicializa(Heap *h, int capacidade){
    if(h == NULL || capacidade < 1){
        return 0;
    }
    h->dados = malloc(sizeof(Pedido_entrega) * (size_t)capacidade);
    verificar_alocacao(h->dados);
    h->capacidade = capacidade;
    h->tamanho = 0;
    h->proximo_ordem = 0;
    return 1;
}

/*
- Libera toda a memoria alocada dinamicamente pelo vetor da heap e zera seus campos.
- Parametros: h (ponteiro para a estrutura Heap).
- Retorno: nenhum (void).
*/
void heap_destroi(Heap *h){
    // Protecao contra ponteiro nulo
    if(h == NULL) return;
    // Liberacao do vetor da heap
    if(h->dados != NULL){
        free(h->dados);
        h->dados = NULL;
    }
    h->tamanho = 0;
    h->capacidade = 0;
    h->proximo_ordem = 0;
}

/*
- Insere um novo pedido na fila atribuindo ordem_chegada sequencial e mantendo a propriedade de prioridade.
- Parametros: h (ponteiro para a Heap) e p (estrutura Pedido_entrega a ser inserida).
- Retorno: 1 em caso de sucesso, 0 em caso de falha.
*/
int heap_insere(Heap *h, Pedido_entrega p){
    if(h == NULL){
        return 0;
    }
    p.ordem_chegada = h->proximo_ordem;
    return heap_insere_com_ordem(h, p);
}

/*
- Remove o pedido de maior prioridade (raiz) e reorganiza a heap.
- Parametros: h (ponteiro para a Heap) e removido (ponteiro onde o pedido removido sera armazenado).
- Retorno: 1 em caso de sucesso, 0 se a fila estiver vazia.
*/
int heap_remove_prioritario(Heap *h, Pedido_entrega *removido){
    // Protecao contra ponteiros nulos e fila vazia
    if(h == NULL || h->dados == NULL || h->tamanho == 0 || removido == NULL){
        return 0;
    }
    *removido = h->dados[0];

    if(h->tamanho == 1){
        h->tamanho -= 1;
    }
    else{
        h->dados[0] = h->dados[h->tamanho - 1];
        h->tamanho -= 1;
        heap_descer(h, 0);
    }
    return 1;
}

/*
- Consulta o pedido de maior prioridade no topo da fila sem remove-lo.
- Parametros: h (ponteiro para a estrutura Heap).
- Retorno: ponteiro para o primeiro elemento do vetor (indice 0), ou NULL se a fila estiver vazia.
*/
Pedido_entrega *heap_consulta_prioritario(Heap *h){
    if(h == NULL || h->dados == NULL || h->tamanho == 0){
        return NULL;
    }
    return h->dados;
}


/* =============================================================================
 *  3. CONSULTAS E EXIBICAO
 * ========================================================================== */

/*
- Exibe na tela todos os dados formatados de um pedido de entrega.
- Parametros: p (estrutura Pedido_entrega contendo os dados a serem exibidos).
- Retorno: nenhum (void).
*/
void exibe_pedido(Pedido_entrega p){
    printf("\nCodigo de rastreio: %d", p.cod_rastreio);
    printf("\nPrioridade: %s", nome_prioridade(p.prioridade));
    printf("\nOrdem de chegada: %lu", p.ordem_chegada);
    printf("\nPeso do pacote (kg): %.2f", p.peso_pacote);
    printf("\nId do destino: %d", p.id_destino);
    printf("\nValor: R$ %.2f\n\n", p.valor);
}

/*
- Exibe na tela todos os pedidos pendentes no vetor da heap (destacando a posicao 0 como prioritario).
- Parametros: h (ponteiro para a estrutura Heap).
- Retorno: nenhum (void).
*/
void heap_exibir(Heap *h){
    if(h == NULL || h->dados == NULL || h->tamanho == 0){
        printf("\nFila de pedidos pendentes vazia.\n");
        return;
    }
    int i;
    for(i = 0; i < h->tamanho; i++){
        printf("\n== Informacoes do %d Pedido: ==", i + 1);
        if(i == 0){
            printf("\n >> Pedido prioritario: <<");
        }
        exibe_pedido(h->dados[i]);
    }
}

/*
- Funcao auxiliar interna: imprime uma linha formatada de pedido pendente na listagem paginada da heap.
- Parametros: contexto (ponteiro para Heap) e indice (posicao no vetor da heap).
- Retorno: nenhum (void).
*/
void imprimir_linha_heap(void *contexto, int indice){
    Heap *h = (Heap *) contexto;
    imprimir_linha_pedido(&h->dados[indice], indice + 1, indice == 0 ? " [PROX]" : "");
}

/*
- Exibe os pedidos pendentes da heap com navegacao paginada no terminal, destacando o prioritario.
- Parametros: h (ponteiro para a estrutura Heap) e itens_por_pagina (quantidade de itens por pagina).
- Retorno: nenhum (void).
*/
void heap_exibir_paginado(Heap *h, int itens_por_pagina){
    if(h == NULL || h->dados == NULL || h->tamanho == 0){
        printf("\nFila de pedidos pendentes vazia.\n");
        espera_enter();
        return;
    }

    exibir_paginado(
        "FILA DE PEDIDOS PENDENTES",
        "Obs.: Posicao 1 [PROX] indica o proximo pedido prioritario a ser despachado.",
        " Pos   | Rastreio   | Prioridade   | Destino  | Peso(kg) | Valor(R$)  | Ordem",
        "-------+------------+--------------+----------+----------+------------+--------------",
        h,
        h->tamanho,
        itens_por_pagina,
        imprimir_linha_heap
    );
}

/*
- Verifica se existe algum pedido pendente vinculado a um determinado ponto de entrega.
- Parametros: h (ponteiro para a Heap) e id_destino (codigo do ponto de entrega buscado).
- Retorno: 1 se encontrar ao menos um pedido com o destino, 0 caso contrario.
*/
int heap_existe_destino(Heap *h, int id_destino){
    if(h == NULL || h->dados == NULL || h->tamanho == 0){
        return 0;
    }
    int i;
    for(i = 0; i < h->tamanho; i++){
        if(h->dados[i].id_destino == id_destino){
            return 1;
        }
    }
    return 0;
}

/*
- Verifica se existe algum pedido pendente vinculado a um determinado codigo de rastreio.
- Parametros: h (ponteiro para a Heap) e cod_rastreio (codigo unico de rastreio).
- Retorno: 1 se encontrar o codigo de rastreio informado, 0 caso contrario.
*/
int heap_existe_codigo(Heap *h, int cod_rastreio){
    if(h == NULL || h->dados == NULL || h->tamanho == 0){
        return 0;
    }
    int i;
    for(i = 0; i < h->tamanho; i++){
        if(h->dados[i].cod_rastreio == cod_rastreio){
            return 1;
        }
    }
    return 0;
}

/*
- Percorre o vetor da heap e retorna o maior codigo de rastreio atualmente cadastrado.
- Parametros: h (ponteiro para a Heap).
- Retorno: inteiro correspondente ao maior cod_rastreio ou 0 se a fila estiver vazia.
*/
int heap_maior_codigo(Heap *h){
    if(h == NULL || h->dados == NULL || h->tamanho == 0){
        return 0;
    }
    int maior = 0;
    int i;
    for(i = 0; i < h->tamanho; i++){
        if(h->dados[i].cod_rastreio > maior){
            maior = h->dados[i].cod_rastreio;
        }
    }
    return maior;
}


/* =============================================================================
 *  4. PERSISTENCIA EM ARQUIVO BINARIO
 * ========================================================================== */

/*
- Grava o contador proximo_ordem e os pedidos pendentes da heap em um arquivo binario.
- Parametros: h (ponteiro para a Heap) e nome_arquivo (caminho do arquivo binario).
- Retorno: 1 em caso de sucesso, 0 em caso de erro ao abrir ou gravar o arquivo.
*/
int salvar_pedidos_bin(Heap *h, char *nome_arquivo){
    if(h == NULL || nome_arquivo == NULL){
        return 0;
    }

    FILE *arq = fopen(nome_arquivo, "wb");
    if(arq == NULL){
        return 0;
    }

    if(fwrite(&h->proximo_ordem, sizeof(unsigned long), 1, arq) != 1){
        fclose(arq);
        return 0;
    }

    if(h->tamanho > 0 && h->dados != NULL){
        if(fwrite(h->dados, sizeof(Pedido_entrega), (size_t)h->tamanho, arq) != (size_t)h->tamanho){
            fclose(arq);
            return 0;
        }
    }

    fclose(arq);
    return 1;
}

/*
- Le os pedidos pendentes salvos em um arquivo binario e reconstroi a fila de prioridade.
- Parametros: h (ponteiro para a Heap inicializada) e nome_arquivo (caminho do arquivo binario).
- Retorno: 1 em caso de sucesso, 0 se o arquivo nao existir ou ocorrer falha na leitura.
*/
int carregar_pedidos_bin(Heap *h, char *nome_arquivo){
    if(h == NULL || h->dados == NULL || nome_arquivo == NULL){
        return 0;
    }

    FILE *arq = fopen(nome_arquivo, "rb");
    if(arq == NULL){
        return 0;
    }

    unsigned long proximo_ordem_salvo = 0;
    if(fread(&proximo_ordem_salvo, sizeof(unsigned long), 1, arq) != 1){
        fclose(arq);
        return 0;
    }

    if(proximo_ordem_salvo > h->proximo_ordem){
        h->proximo_ordem = proximo_ordem_salvo;
    }

    Pedido_entrega pedido_lido;
    while(fread(&pedido_lido, sizeof(Pedido_entrega), 1, arq) == 1){
        pedido_lido.login_despachante[TAM_LOGIN - 1] = '\0';
        pedido_lido.nome_despachante[TAM_NOME_USUARIO - 1] = '\0';
        if(!heap_insere_com_ordem(h, pedido_lido)){
            fclose(arq);
            return 0;
        }
    }

    fclose(arq);
    return 1;
}
