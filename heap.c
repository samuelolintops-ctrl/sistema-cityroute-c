#include <stdio.h>
#include <stdlib.h>
#include "util.h"
#include "modelos.h"
#include "heap.h"

int pai(int i){
    /*
     * Retorna o indice do no pai de um elemento no vetor da heap.
     * Parametros: i (indice do elemento atual).
     * Retorno: indice inteiro correspondente ao no pai.
    */
    return (i - 1) / 2;
}


int filho_esquerdo(int i){
    /*
     * Retorna o indice do filho esquerdo de um elemento no vetor da heap.
     * Parametros: i (indice do elemento atual).
     * Retorno: indice inteiro correspondente ao filho esquerdo.
    */    
    return 2 * i + 1;
}


int filho_direito(int i){
    /*
     * Retorna o indice do filho direito de um elemento no vetor da heap.
     * Parametros: i (indice do elemento atual).
     * Retorno: indice inteiro correspondente ao filho direito.
    */
    return 2 * i + 2;
}


int tem_maior_prioridade(Pedido_entrega a, Pedido_entrega b){
    /*
     * Compara dois pedidos para determinar qual possui maior precedencia 
     (prioridade e desempate FIFO).
     * Parametros: a (primeiro pedido) e b (segundo pedido).
     * Retorno: 1 se 'a' sai antes de 'b', 0 caso contrario.
    */
    // Avalia as prioridades
    if(a.prioridade < b.prioridade) return 1;
    if(a.prioridade > b.prioridade) return 0;
    
    // Desempate FIFO
    if(a.ordem_chegada < b.ordem_chegada) return 1;
    else return 0;
}


void heap_troca(Pedido_entrega *vetor_pedidos, int tam, int ind_a, int ind_b){
    /*    
     * Funcao que realiza a troca entre dois pedidos no vetor da heap com base 
     nos indices ind_a e ind_b
     * Parametros: vetor_pedidos (vetor de dados), tam (tamanho do vetor), ind_a 
     e ind_b (indices a trocar).
     * Retorno: nenhum (void).
    */
    // Verifica se os indices sao validos
    if(ind_a < 0 || ind_b < 0 || ind_a >= tam || ind_b >= tam) return;
    // Realiza a troca
    Pedido_entrega aux = vetor_pedidos[ind_a];
    vetor_pedidos[ind_a] = vetor_pedidos[ind_b];
    vetor_pedidos[ind_b] = aux;
}


void heap_subir(Heap *pheap, int i){
    /*
     * Realiza o procedimento heapify-up a partir do indice i, restaurando a 
     propriedade de prioridade da arvore.
     * Parametros: pheap (ponteiro para a estrutura Heap) e i (indice inicial do 
     elemento).
     * Retorno: nenhum (void).
    */
    int pai_i;
    while(i > 0){ // Condicao para evitar mexer com indice que nao existe (menor que 0)
        pai_i = pai(i);
        if(tem_maior_prioridade(pheap->dados[i], pheap->dados[pai_i])){
            heap_troca(pheap->dados, pheap->tamanho, i, pai_i);
            i = pai_i; // Continua a verificacao na nova posicao
        }
        // Se a proprieadade esta satisfeita, quebra o loop
        else{
            break;
        }
    }
}


void heap_descer(Heap *pheap, int i){
    /*
     * Realiza o procedimento heapify-down a partir do indice i, restaurando a 
     propriedade de prioridade da arvore.
     * Parametros: pheap (ponteiro para a estrutura Heap) e i (indice inicial do elemento).
     * Retorno: nenhum (void).
    */
    if(pheap->tamanho == 0){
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


int heap_inicializa(Heap *h, int capacidade){
    /*
     * Inicializa a fila de prioridade alocando dinamicamente o vetor inicial de pedidos.
     * Parametros: h (ponteiro para a Heap) e capacidade (capacidade inicial desejada).
     * Retorno: 1 em caso de sucesso. Se a alocação falhar, sai do programa.
    */
    if(h == NULL || capacidade < 1){
        return 0;
    }
    h->dados = malloc(sizeof(Pedido_entrega) * capacidade);
    verificar_alocacao(h->dados);
    h->capacidade = capacidade;
    h->tamanho = 0;
    h->proximo_ordem = 0;
    return 1;
}


void heap_destroi(Heap *h){
    /*
     * Libera toda a memoria alocada dinamicamente pelo vetor da heap 
     (também libera o ponteiro h).
     * Parametros: h (ponteiro para a estrutura Heap).
     * Retorno: nenhum (void).
    */
    // Protecao contra ponteiro nulo
    if(h == NULL) return;
    // Liberacao do vetor da heap
    if(h->dados != NULL){
        free(h->dados);
        h->dados = NULL;
    }
    free(h);
}


int heap_insere(Heap *h, Pedido_entrega p){
    /*
     * Insere um novo pedido na fila mantendo a propriedade de prioridade (dobra a capacidade se necessario).
     * Parametros: h (ponteiro para a Heap) e p (estrutura Pedido_entrega a ser inserida).
     * Retorno: 1 em caso de sucesso, 0 em caso de falha. Se a alocacao falhar, sai do programa.
    */
    // Protecao para endereco invalido e para estouro de capacidade
    if(h == NULL || h->dados == NULL || h->tamanho > h->capacidade || h->capacidade <= 0) return 0;    
    // Confere se tem espaco suficiente alocado, se nao houver duplica a capacidade atual
    if(h->capacidade == h->tamanho){
        int nova_capacidade = h->capacidade * 2;
        Pedido_entrega *temp = realloc(h->dados, sizeof(Pedido_entrega) * nova_capacidade);
        verificar_alocacao(temp);
        h->dados = temp;
        h->capacidade = nova_capacidade;
    }    
    /* 
    Insere o elemento na proxima posicao disponivel
    Atribui a ordem de chegada ao pedido e atualiza o contador da ordem de chegada
    Coloca o pedido no vetor da heap e atualiza a qtd de elementos dela
    */
    p.ordem_chegada = h->proximo_ordem;
    h->proximo_ordem += 1;
    h->dados[h->tamanho] = p;
    h->tamanho += 1;
    // Logica de subida
    heap_subir(h, h->tamanho - 1);
    return 1;
}


int heap_remove_prioritario(Heap *h, Pedido_entrega *removido){
    /*
     * Remove o pedido de maior prioridade (raiz) e reorganiza a heap.
     * Parametros: h (ponteiro para a Heap) e removido (ponteiro onde o pedido removido sera armazenado).
     * Retorno: 1 em caso de sucesso, 0 se a fila estiver vazia.
    */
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


void exibe_pedido(Pedido_entrega p){
    /*
     * Exibe na tela todos os dados formatados de um pedido de entrega.
     * Parametros: p (estrutura Pedido_entrega contendo os dados a serem exibidos).
     * Retorno: nenhum (void).
    */
        printf("\nCodigo de rastreio: %d", p.cod_rastreio);
        printf("\nPrioridade: ");
        if(p.prioridade == PRIORIDADE_CONVENCIONAL) printf("CONVENCIONAL");
        else if(p.prioridade == PRIORIDADE_EXPRESSA) printf("EXPRESSA");
        else if(p.prioridade == PRIORIDADE_VIP) printf("VIP");
        printf("\nOrdem de chegada: %lu", p.ordem_chegada);
        printf("\nPeso do pacote (kg): %.2f", p.peso_pacote);
        printf("\nId do destino: %d", p.id_destino);
        printf("\nValor: RS %.2f\n\n", p.valor);
}


Pedido_entrega *heap_consulta_prioritario(Heap *h){
    /*
     * Consulta o pedido de maior prioridade no topo da fila sem remove-lo.
     * Parametros: h (ponteiro para a estrutura Heap).
     * Retorno: ponteiro para o primeiro elemento do vetor (indice 0), ou NULL se a fila estiver vazia.
    */
    if(h == NULL|| h->dados == NULL || h->tamanho == 0){
        return NULL;
    }
    return h->dados;
}


void heap_exibir(Heap *h){
    /*
     * Exibe na tela todos os pedidos pendentes no vetor da heap (exibe um vetor 
     desordenado contanto que o elemento na posicao 0 seja o prioritario).
     * Parametros: h (ponteiro para a estrutura Heap).
     * Retorno: nenhum (void).
    */
    if(h == NULL || h->dados == NULL || h->tamanho == 0){
        printf("\nFila de pedidos pendentes vazia.\n");
        return;
    }
    int i;
    for(i = 0; i < h->tamanho; i++){
        if(i == 0){
            printf("\n >> Pedido prioritario: <<");
        }
        exibe_pedido(h->dados[i]);
    }
}


int heap_existe_destino(Heap *h, int id_destino){
    /*
     * Verifica se existe algum pedido pendente vinculado a um determinado ponto de entrega.
     * Parametros: h (ponteiro para a Heap) e id_destino (codigo do ponto de entrega buscado).
     * Retorno: 1 se encontrar ao menos um pedido com o destino, 0 caso contrario.
    */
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


int heap_existe_codigo(Heap *h, int cod_rastreio){
    /*
     * Verifica se existe algum pedido pendente vinculado a um determinado codigo de rastreio.
     * Parametros: h (ponteiro para a Heap) e cod_rastreio (codigo unico de rastreio).
     * Retorno: 1 se encontrar o codigo de rastreio informado, 0 caso contrario.
    */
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
