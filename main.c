#include <stdio.h>
#include <stdlib.h>
#include "bst.h"
#include "heap.h"
#include "menu.h"
#include "registros.h"
#include "relatorio_ordenacao.h"
#include "util.h"

#define ARQ_PONTOS_BIN    "pontos.bin"
#define ARQ_PEDIDOS_BIN   "pedidos.bin"
#define ARQ_HISTORICO_BIN "historico.bin"
#define ARQ_HISTORICO_TXT "historico.txt"

int main(void) {
    Sistema sys;
    sys.arvore_pontos_de_entrega = NULL;
    sys.pedidos_de_entrega_despachados = NULL;

    sys.pedidos_de_entrega_pendentes = (Heap *) malloc(sizeof(Heap));
    verificar_alocacao(sys.pedidos_de_entrega_pendentes);
    if (!heap_inicializa(sys.pedidos_de_entrega_pendentes, CAPACIDADE_INICIAL_HEAP)) {
        printf("Erro ao inicializar fila de pedidos.\n");
        free(sys.pedidos_de_entrega_pendentes);
        return 1;
    }

    // Carrega pontos de entrega, pedidos pendentes e historico salvos anteriormente em disco
    sys.arvore_pontos_de_entrega = carregar_pontos_bin(
        sys.arvore_pontos_de_entrega, ARQ_PONTOS_BIN
    );
    carregar_pedidos_bin(sys.pedidos_de_entrega_pendentes, ARQ_PEDIDOS_BIN);
    sys.pedidos_de_entrega_despachados = carregar_historico_bin(
        sys.pedidos_de_entrega_despachados, ARQ_HISTORICO_BIN
    );

    // Garante que proximo_ordem continue estritamente acima dos pedidos ja presentes no historico
    for (Historico *h = sys.pedidos_de_entrega_despachados; h != NULL; h = h->prox) {
        if (h->dados_pedidos != NULL &&
            h->dados_pedidos->ordem_chegada >= sys.pedidos_de_entrega_pendentes->proximo_ordem) {
            sys.pedidos_de_entrega_pendentes->proximo_ordem = h->dados_pedidos->ordem_chegada + 1;
        }
    }

    char *opcoes_principal[] = {
        "Pontos de Entrega",
        "Pedidos e Fila de Despacho",
        "Historico de Pedidos",
        "Relatorios e Analise de Desempenho",
        "Sair do Sistema"
    };
    int qtd_opcoes_principal = sizeof(opcoes_principal) / sizeof(opcoes_principal[0]);
    int opc;

    do {
        limpa_tela();
        printf("=========================================\n");
        printf("              CITYROUTE C                \n");
        printf("=========================================\n");
        opc = mostra_menu(opcoes_principal, qtd_opcoes_principal);

        switch (opc) {
            case 1:
                menu_ponto_entrega(&sys);
                break;
            case 2:
                menu_pedidos(&sys);
                break;
            case 3:
                menu_historico(&sys);
                break;
            case 4:
                menu_relatorio(&sys);
                break;
            case 0:
                limpa_tela();
                // Persiste pontos de entrega, pedidos pendentes e historico em disco ao encerrar
                if (salvar_pontos_bin(sys.arvore_pontos_de_entrega, ARQ_PONTOS_BIN)) {
                    printf("Pontos de entrega salvos em '%s'.\n", ARQ_PONTOS_BIN);
                } else {
                    printf("Aviso: Nao foi possivel salvar '%s'.\n", ARQ_PONTOS_BIN);
                }
                if (salvar_pedidos_bin(sys.pedidos_de_entrega_pendentes, ARQ_PEDIDOS_BIN)) {
                    printf("Pedidos pendentes salvos em '%s'.\n", ARQ_PEDIDOS_BIN);
                } else {
                    printf("Aviso: Nao foi possivel salvar '%s'.\n", ARQ_PEDIDOS_BIN);
                }
                if (salvar_historico_bin(sys.pedidos_de_entrega_despachados, ARQ_HISTORICO_BIN)) {
                    printf("Historico salvo em '%s'.\n", ARQ_HISTORICO_BIN);
                } else {
                    printf("Aviso: Nao foi possivel salvar '%s'.\n", ARQ_HISTORICO_BIN);
                }
                salvar_historico_txt(sys.pedidos_de_entrega_despachados, ARQ_HISTORICO_TXT);

                // Libera toda a memoria dinamica antes de finalizar
                sys.arvore_pontos_de_entrega = liberar_arvore(sys.arvore_pontos_de_entrega);
                heap_destroi(sys.pedidos_de_entrega_pendentes);
                free(sys.pedidos_de_entrega_pendentes); 
                sys.pedidos_de_entrega_pendentes = NULL;
                liberar_historico(sys.pedidos_de_entrega_despachados);
                sys.pedidos_de_entrega_despachados = NULL;

                printf("Memoria liberada. Encerrando o sistema...\n");
                break;
        }
    } while (opc != 0);

    return 0;
}
