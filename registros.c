#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "registros.h"
#include "util.h"


/* =============================================================================
 *  1. OPERACOES PRINCIPAIS DO HISTORICO
 * ========================================================================== */

/*
- Insere um pedido processado no inicio da lista encadeada do historico.
- Parametros: cabeca (ponteiro para o inicio da lista) e p (ponteiro para Pedido_entrega a ser registrado).
- Retorno: ponteiro para o novo inicio da lista encadeada (nova_cabeca).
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
- Realiza uma busca linear na lista encadeada pelo codigo de rastreamento e exibe o pedido se encontrado (quando flag == 1).
- Parametros: cabeca (ponteiro para o inicio da lista), cod_rastreio (codigo de rastreio) e flag (1 para imprimir, 0 para busca silenciosa).
- Retorno: ponteiro para o no encontrado, ou NULL caso o pedido nao esteja no historico.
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
- Varre toda a lista encadeada liberando a memoria alocada de cada no e de seu pedido com free().
- Parametros: cabeca (ponteiro para o inicio da lista encadeada).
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


/* =============================================================================
 *  2. CONSULTAS AUXILIARES DO HISTORICO
 * ========================================================================== */

/*
- Conta a quantidade de pedidos validos presentes na lista encadeada do historico.
- Parametros: cabeca (ponteiro para o inicio da lista encadeada).
- Retorno: inteiro representando o total de registros validos.
*/
int historico_contar(Historico *cabeca) {
    int total = 0;
    Historico *atual;
    for (atual = cabeca; atual != NULL; atual = atual->prox) {
        if (atual->dados_pedidos != NULL) {
            total++;
        }
    }
    return total;
}

/*
- Calcula o proximo valor seguro de ordem_chegada acima de todos os registros ja presentes no historico.
- Parametros: cabeca (ponteiro para o inicio da lista de pedidos despachados).
- Retorno: valor unsigned long estritamente maior que todas as ordens registradas no historico.
*/
unsigned long historico_proxima_ordem(Historico *cabeca) {
    unsigned long proximo = 0;
    Historico *atual;
    for (atual = cabeca; atual != NULL; atual = atual->prox) {
        if (atual->dados_pedidos != NULL && atual->dados_pedidos->ordem_chegada >= proximo) {
            proximo = atual->dados_pedidos->ordem_chegada + 1;
        }
    }
    return proximo;
}

/*
- Percorre a lista do historico e retorna o maior codigo de rastreio cadastrado.
- Parametros: cabeca (ponteiro para o inicio da lista encadeada).
- Retorno: inteiro correspondente ao maior cod_rastreio ou 0 se a lista estiver vazia.
*/
int historico_maior_codigo(Historico *cabeca) {
    int maior = 0;
    Historico *atual;
    for (atual = cabeca; atual != NULL; atual = atual->prox) {
        if (atual->dados_pedidos != NULL && atual->dados_pedidos->cod_rastreio > maior) {
            maior = atual->dados_pedidos->cod_rastreio;
        }
    }
    return maior;
}


/* =============================================================================
 *  3. IMPRESSAO E EXIBICAO PAGINADA (E AUXILIAR DE PAGINACAO)
 * ========================================================================== */

/*
- Imprime os detalhes (codigo de rastreio, valor, peso e prioridade) de um unico pedido processado.
- Parametros: cabeca (ponteiro para o no do historico a ser exibido).
- Retorno: nenhum (void).
*/
void imprimir_historico(Historico *cabeca) {
    if (cabeca == NULL || cabeca->dados_pedidos == NULL) {
        return;
    }
    char *resp = cabeca->dados_pedidos->nome_despachante[0] != '\0'
        ? cabeca->dados_pedidos->nome_despachante
        : "-";
    printf("Codigo de rastreio: %d\n", cabeca->dados_pedidos->cod_rastreio);
    printf("Valor do pedido: %.2f\n", cabeca->dados_pedidos->valor);
    printf("Peso do pacote: %.2f\n", cabeca->dados_pedidos->peso_pacote);
    printf("Prioridade do pedido: %s\n", nome_prioridade(cabeca->dados_pedidos->prioridade));
    printf("Despachante responsavel: %s\n\n", resp);
}

/*
- Percorre toda a lista encadeada imprimindo os pedidos ja despachados.
- Parametros: cabeca (ponteiro para o inicio da lista encadeada).
- Retorno: nenhum (void).
*/
void consultar_historico(Historico *cabeca) {
    if (cabeca == NULL) {
        printf("Nao ha pedidos registrados no historico de despacho.\n");
    } else {
        while (cabeca != NULL) {
            imprimir_historico(cabeca);
            cabeca = cabeca->prox;
        }
    }
}

/*
- Funcao auxiliar interna: imprime uma linha formatada de pedido despachado na listagem paginada do historico.
- Parametros: contexto (vetor de ponteiros para Historico) e indice (posicao na listagem).
- Retorno: nenhum (void).
*/
void imprimir_linha_historico(void *contexto, int indice) {
    Historico **lista = (Historico **) contexto;
    Pedido_entrega *p = lista[indice]->dados_pedidos;
    if (p == NULL) {
        return;
    }
    char *resp = p->nome_despachante[0] != '\0' ? p->nome_despachante : "-";
    printf(" %-3d | %-8d | %-12s | %-5d | %6.2f | %9.2f | %-4lu | %-18.18s\n",
           indice + 1,
           p->cod_rastreio,
           nome_prioridade(p->prioridade),
           p->id_destino,
           p->peso_pacote,
           p->valor,
           p->ordem_chegada,
           resp);
}

/*
- Exibe qualquer lista de historico com navegacao paginada no terminal usando titulo e subtitulo configuraveis.
- Parametros: cabeca (inicio da lista), titulo (titulo da tela), subtitulo (informacao opcional ou NULL) e itens_por_pagina (quantidade por pagina).
- Retorno: nenhum (void).
*/
void exibir_historico_paginado(Historico *cabeca, char *titulo, char *subtitulo, int itens_por_pagina) {
    int total = historico_contar(cabeca);

    if (total == 0) {
        printf("Nao ha pedidos registrados no historico de despacho.\n");
        espera_enter();
        return;
    }

    Historico **indice = (Historico **) malloc(sizeof(Historico *) * (size_t)total);
    verificar_alocacao(indice);

    int pos = 0;
    Historico *atual;
    for (atual = cabeca; atual != NULL; atual = atual->prox) {
        if (atual->dados_pedidos != NULL) {
            indice[pos] = atual;
            pos++;
        }
    }

    exibir_paginado(
        titulo,
        subtitulo,
        " #   | Rastreio | Prioridade   | Dest. | Peso   | Valor     | Ord. | Despachante",
        "-----+----------+--------------+-------+--------+-----------+------+------------------",
        indice,
        total,
        itens_por_pagina,
        imprimir_linha_historico
    );

    free(indice);
}

/*
- Exibe os pedidos registrados no historico de despacho com navegacao paginada no terminal.
- Parametros: cabeca (ponteiro para o inicio da lista encadeada) e itens_por_pagina (quantidade de itens por pagina).
- Retorno: nenhum (void).
*/
void consultar_historico_paginado(Historico *cabeca, int itens_por_pagina) {
    exibir_historico_paginado(
        cabeca,
        "HISTORICO DE PEDIDOS DESPACHADOS",
        NULL,
        itens_por_pagina
    );
}

/*
- Exibe de forma paginada apenas os pedidos despachados pelo login informado (ou todos se login_despachante for NULL).
- Parametros: cabeca (inicio da lista), login_despachante (login para filtrar ou NULL), nome_despachante (nome para o subtitulo) e itens_por_pagina (quantidade por pagina).
- Retorno: nenhum (void).
*/
void consultar_historico_paginado_por_despachante(Historico *cabeca, char *login_despachante, char *nome_despachante, int itens_por_pagina) {
    if (login_despachante == NULL) {
        consultar_historico_paginado(cabeca, itens_por_pagina);
        return;
    }

    int total = 0;
    Historico *atual;
    for (atual = cabeca; atual != NULL; atual = atual->prox) {
        if (atual->dados_pedidos != NULL &&
            strcmp(atual->dados_pedidos->login_despachante, login_despachante) == 0) {
            total++;
        }
    }

    if (total == 0) {
        printf("Voce ainda nao possui pedidos registrados no historico de despacho.\n");
        espera_enter();
        return;
    }

    Historico **indice = (Historico **) malloc(sizeof(Historico *) * (size_t)total);
    verificar_alocacao(indice);

    int pos = 0;
    for (atual = cabeca; atual != NULL; atual = atual->prox) {
        if (atual->dados_pedidos != NULL &&
            strcmp(atual->dados_pedidos->login_despachante, login_despachante) == 0) {
            indice[pos++] = atual;
        }
    }

    char subtitulo[128];
    snprintf(subtitulo, sizeof(subtitulo), "Despachante responsavel: %s (%s)",
             nome_despachante != NULL ? nome_despachante : "-", login_despachante);

    exibir_paginado(
        "MEU HISTORICO DE PEDIDOS DESPACHADOS",
        subtitulo,
        " #   | Rastreio | Prioridade   | Dest. | Peso   | Valor     | Ord. | Despachante",
        "-----+----------+--------------+-------+--------+-----------+------+------------------",
        indice,
        total,
        itens_por_pagina,
        imprimir_linha_historico
    );

    free(indice);
}


/* =============================================================================
 *  4. PERSISTENCIA EM ARQUIVOS (BINARIO E TEXTO)
 * ========================================================================== */

/*
- Le os pedidos salvos de um arquivo binario e reconstroi a lista encadeada do historico.
- Parametros: cabeca (ponteiro para o inicio da lista atual) e nome_arquivo (caminho do arquivo).
- Retorno: ponteiro para a nova cabeca da lista carregada.
*/
Historico *carregar_historico_bin(Historico *cabeca, char *nome_arquivo) {
    if (nome_arquivo == NULL) {
        return cabeca;
    }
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
        pedido_lido->login_despachante[TAM_LOGIN - 1] = '\0';
        pedido_lido->nome_despachante[TAM_NOME_USUARIO - 1] = '\0';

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
- Grava os pedidos do historico em um arquivo binario.
- Parametros: cabeca (ponteiro para o inicio da lista) e nome_arquivo (caminho do arquivo).
- Retorno: 1 em caso de sucesso, ou 0 em caso de erro ao abrir ou gravar o arquivo.
*/
int salvar_historico_bin(Historico *cabeca, char *nome_arquivo) {
    if (nome_arquivo == NULL) {
        return 0;
    }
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
- Salva todos os pedidos da lista encadeada do historico em um arquivo de texto.
- Parametros: cabeca (ponteiro para o inicio da lista) e nome_arquivo (caminho do arquivo).
- Retorno: 1 em caso de sucesso, ou 0 em caso de erro ao abrir o arquivo.
*/
int salvar_historico_txt(Historico *cabeca, char *nome_arquivo) {
    if (nome_arquivo == NULL) {
        return 0;
    }
    FILE *arq = fopen(nome_arquivo, "w");
    if (arq == NULL) {
        return 0; // Falha ao abrir/criar o arquivo
    }

    // Cabecalho para facilitar a leitura do arquivo de texto
    fprintf(arq, "cod_rastreio;prioridade;ordem_chegada;peso_pacote;id_destino;valor;despachante\n");

    Historico *atual = cabeca;
    while (atual != NULL) {
        if (atual->dados_pedidos != NULL) {
            char *resp = atual->dados_pedidos->nome_despachante[0] != '\0'
                ? atual->dados_pedidos->nome_despachante
                : "-";
            fprintf(arq, "%d;%d;%lu;%.2f;%d;%.2f;%s\n",
                    atual->dados_pedidos->cod_rastreio,
                    atual->dados_pedidos->prioridade,
                    atual->dados_pedidos->ordem_chegada,
                    atual->dados_pedidos->peso_pacote,
                    atual->dados_pedidos->id_destino,
                    atual->dados_pedidos->valor,
                    resp);
        }
        atual = atual->prox;
    }

    fclose(arq);
    return 1;
}
