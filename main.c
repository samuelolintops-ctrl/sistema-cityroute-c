#include <stdio.h>
#include <stdlib.h>
#include "bst.h"
#include "heap.h"
#include "menu.h"
#include "registros.h"
#include "relatorio_ordenacao.h"
#include "util.h"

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

    // Carrega historico salvo anteriormente em disco (RF-17)
    sys.pedidos_de_entrega_despachados = carregar_historico_bin(
        sys.pedidos_de_entrega_despachados, ARQ_HISTORICO_BIN
    );

    char *opcoes_principal[] = {
        "Cadastro de Ponto de Entrega",
        "Cadastro de Pedidos",
        "Consultar Historico dos Pedidos",
        "Relatorio de Pedidos Despachados",
        "Sair"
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
                limpa_tela();
                menu_relatorio(&sys);
                break;
            case 5:
                limpa_tela();
                // Persiste o historico em arquivo binario e texto ao encerrar
                if (salvar_historico_bin(sys.pedidos_de_entrega_despachados, ARQ_HISTORICO_BIN)) {
                    printf("Historico salvo em '%s'.\n", ARQ_HISTORICO_BIN);
                } else {
                    printf("Aviso: Nao foi possivel salvar '%s'.\n", ARQ_HISTORICO_BIN);
                }
                salvar_historico_txt(sys.pedidos_de_entrega_despachados, ARQ_HISTORICO_TXT);

                // Libera toda a memoria dinamica antes de finalizar
                sys.arvore_pontos_de_entrega = liberar_arvore(sys.arvore_pontos_de_entrega);
                heap_destroi(sys.pedidos_de_entrega_pendentes);
                sys.pedidos_de_entrega_pendentes = NULL;
                liberar_historico(sys.pedidos_de_entrega_despachados);
                sys.pedidos_de_entrega_despachados = NULL;

                printf("Memoria liberada. Encerrando o sistema...\n");
                break;
        }
    } while (opc != 5);

    return 0;
}
