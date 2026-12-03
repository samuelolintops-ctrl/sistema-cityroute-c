#include <stdio.h>
#include <stdlib.h>
#include "registros.h"
#include "util.h"


/*
- Insere um pedido processado no início da lista encadeada do histórico.
- Parâmetros: ponteiro para o início da lista (cabeca) e o Pedido_entrega a ser registrado.
- Retorno: ponteiro para o novo início da lista encadeada (nova_cabeca).
*/
Historico *registrar_pedido_processado(Historico *cabeca, Pedido_entrega *p) {
    if (p == NULL) {
        return cabeca;
    }
    Historico *nova_cabeca = (Historico *) malloc(sizeof(Historico));
    verificar_alocacao(nova_cabeca);
    nova_cabeca->dados_pedidos = p;
    nova_cabeca->prox = cabeca;
    return nova_cabeca;
}

/*
- Percorre toda a lista encadeada imprimindo os pedidos já despachados.
- Parâmetros: ponteiro para o início da lista encadeada (cabeca).
- Retorno: nenhum (void).
*/
void consultar_historico(Historico *cabeca){
    if (cabeca == NULL){
        printf("Nao ha pedidos registrados no historico de despacho.\n");
    }else{
        while(cabeca != NULL){
            imprimir_historico(cabeca);
            cabeca = cabeca->prox;
        }
    }
}

/*
- Realiza uma busca linear na lista encadeada pelo código de rastreamento e exibe o pedido se encontrado (quando flag == 1).
- Parâmetros: ponteiro para o início da lista (cabeca), código de rastreio (cod_rastreio) e flag (1 para imprimir, 0 para busca silenciosa).
- Retorno: ponteiro para o nó encontrado, ou NULL caso o pedido não esteja no histórico.
*/
Historico *consultar_pedido_historico(Historico *cabeca, int cod_rastreio, int flag) {
    while (cabeca != NULL && (cabeca->dados_pedidos == NULL || cabeca->dados_pedidos->cod_rastreio != cod_rastreio)) {
        cabeca = cabeca->prox;
    }

    if (cabeca == NULL) {
        if (flag == 1) {
            printf("Pedido nao registrado no historico de despacho.\n");
        }
        return NULL;
    }

    if (flag == 1) imprimir_historico(cabeca);

    return cabeca;
}

/*
- Imprime os detalhes (código de rastreio, valor, peso e prioridade) de um único pedido processado.
- Parâmetros: ponteiro para o nó do histórico (cabeca) a ser exibido.
- Retorno: nenhum (void).
*/
void imprimir_historico(Historico *cabeca) {
    if (cabeca == NULL || cabeca->dados_pedidos == NULL) {
        return;
    }
    printf("Codigo de rastreio: %d\n", cabeca->dados_pedidos->cod_rastreio);
    printf("Valor do pedido: %.2f\n", cabeca->dados_pedidos->valor);
    printf("Peso do pacote: %.2f\n", cabeca->dados_pedidos->peso_pacote);
    printf("Prioridade do pedido: ");
    if(cabeca->dados_pedidos->prioridade == PRIORIDADE_CONVENCIONAL) printf("CONVENCIONAL\n\n");
    else if(cabeca->dados_pedidos->prioridade == PRIORIDADE_EXPRESSA) printf("EXPRESSA\n\n");
    else if(cabeca->dados_pedidos->prioridade == PRIORIDADE_VIP) printf("VIP\n\n");
    else printf("DESCONHECIDA\n\n");
}

/*
- Varre toda a lista encadeada liberando a memória alocada de cada nó com free().
- Parâmetros: ponteiro para o início da lista encadeada (cabeca).
- Retorno: nenhum (void).
*/
void liberar_historico(Historico *cabeca) {
    Historico *aux;
    while (cabeca != NULL) {
        aux = cabeca;
        cabeca = cabeca->prox;
        free(aux->dados_pedidos);
        free(aux);
    }
}

/*
- Lê os pedidos salvos de um arquivo binário e reconstrói a lista encadeada do histórico.
- Parâmetros: ponteiro para o início da lista atual (cabeca) e o nome do arquivo.
- Retorno: ponteiro para a nova cabeça da lista carregada.
*/
Historico *carregar_historico_bin(Historico *cabeca, const char *nome_arquivo) {
    FILE *arq = fopen(nome_arquivo, "rb");
    if (arq == NULL) {
        return cabeca;
    }

    Historico *nova_cabeca = NULL;
    Historico *nova_cauda = NULL;

    while (1) {
        Pedido_entrega *pedido_lido = (Pedido_entrega *) malloc(sizeof(Pedido_entrega));
        verificar_alocacao(pedido_lido);

        if (fread(pedido_lido, sizeof(Pedido_entrega), 1, arq) != 1) {
            free(pedido_lido);
            break;
        }

        Historico *novo = (Historico *) malloc(sizeof(Historico));
        verificar_alocacao(novo);
        novo->dados_pedidos = pedido_lido;
        novo->prox = NULL;

        if (nova_cauda == NULL) {
            nova_cabeca = novo;
        } else {
            nova_cauda->prox = novo;
        }
        nova_cauda = novo;
    }

    fclose(arq);

    if (nova_cauda != NULL) {
        nova_cauda->prox = cabeca;
        return nova_cabeca;
    }

    return cabeca;
}

/*
- Grava os pedidos do histórico em um arquivo binário.
- Parâmetros: ponteiro para o início da lista (cabeca) e o nome do arquivo.
- Retorno: 1 em caso de sucesso, ou 0 em caso de erro ao abrir o arquivo.
*/
int salvar_historico_bin(Historico *cabeca, const char *nome_arquivo) {
    FILE *arq = fopen(nome_arquivo, "wb");
    if (arq == NULL) {
        return 0; // Falha ao abrir/criar o arquivo
    }

    Historico *atual = cabeca;
    while (atual != NULL) {
        // Verifica se dados_pedidos e valido antes de gravar
        if (atual->dados_pedidos != NULL) {
            if (fwrite(atual->dados_pedidos, sizeof(Pedido_entrega), 1, arq) != 1) {
                fclose(arq);
                return 0; // Falha durante a escrita no disco
            }
        }
        atual = atual->prox;
    }

    fclose(arq);
    return 1;
}

/*
- Salva todos os pedidos da lista encadeada do histórico em um arquivo de texto.
- Parâmetros: ponteiro para o início da lista (cabeca) e o nome do arquivo.
- Retorno: 1 em caso de sucesso, ou 0 em caso de erro ao abrir o arquivo.
*/
int salvar_historico_txt(Historico *cabeca, const char *nome_arquivo) {
    FILE *arq = fopen(nome_arquivo, "w");
    if (arq == NULL) {
        return 0; // Falha ao abrir/criar o arquivo
    }

    // Cabecalho para facilitar a leitura do arquivo de texto
    fprintf(arq, "cod_rastreio;prioridade;ordem_chegada;peso_pacote;id_destino;valor\n");

    Historico *atual = cabeca;
    while (atual != NULL) {
        if (atual->dados_pedidos != NULL) {
            fprintf(arq, "%d;%d;%lu;%.2f;%d;%.2f\n",
                    atual->dados_pedidos->cod_rastreio,
                    atual->dados_pedidos->prioridade,
                    atual->dados_pedidos->ordem_chegada,
                    atual->dados_pedidos->peso_pacote,
                    atual->dados_pedidos->id_destino,
                    atual->dados_pedidos->valor);
        }
        atual = atual->prox;
    }

    fclose(arq);
    return 1;
}