/*
// pra compilar:
// gcc main.c bst.c heap.c registros.c util.c -o prog
// ./prog


#include <stdio.h>
#include <stdlib.h>
#include "modelos.h"
#include "bst.h"
#include "heap.h"
#include "registros.h"
#include "util.h"

#define ARQ_HISTORICO_BIN "historico.bin"
#define ARQ_HISTORICO_TXT "historico.txt"
#define CAPACIDADE_INICIAL_HEAP 16

// Auxiliar para leitura validada de coordenadas (double)
static double solicita_double(const char *mensagem, double min, double max) {
    double valor;
    int valido;
    while (1) {
        printf("\n%s", mensagem);
        valido = scanf("%lf", &valor);
        limpa_buffer();
        if (valido == 1 && valor >= min && valor <= max) {
            return valor;
        }
        printf("\nValor invalido! Digite um numero entre %.2f e %.2f.", min, max);
        espera_enter();
    }
}

// 2º Menu: Ponto de Entrega
static void menu_ponto_entrega(Sistema *sys) {
    char *opcoes[] = {
        "Inserir Novo Ponto de Entrega",
        "Buscar Ponto de Entrega",
        "Listar Pontos de Entrega",
        "Excluir Ponto de Entrega",
        "Liberar Todos os Pontos de Entrega",
        "Sair"
    };
    int opc;

    do {
        limpa_tela();
        printf("=== MENU PONTO DE ENTREGA ===\n");
        opc = mostra_menu(opcoes, 6);
        limpa_tela();

        switch (opc) {
            case 1: {
                int id = solicita_int("ID do ponto de entrega: ", 1, 999999);
                if (buscar_ponto(sys->arvore_pontos_de_entrega, id) != NULL) {
                    printf("\nErro: Ja existe um ponto cadastrado com o ID %d.\n", id);
                } else {
                    char nome[TAM_NOME_LOCAL];
                    le_string("Nome do local: ", nome, TAM_NOME_LOCAL);
                    double lat = solicita_double("Latitude (-90 a 90): ", -90.0, 90.0);
                    double lon = solicita_double("Longitude (-180 a 180): ", -180.0, 180.0);

                    sys->arvore_pontos_de_entrega = cadastrar_ponto(
                        sys->arvore_pontos_de_entrega, id, nome, lat, lon
                    );
                    printf("\nPonto de entrega cadastrado com sucesso!\n");
                }
                espera_enter();
                break;
            }

            case 2: {
                int id = solicita_int("ID do ponto para busca: ", 1, 999999);
                NoBST *encontrado = buscar_ponto(sys->arvore_pontos_de_entrega, id);
                if (encontrado != NULL) {
                    printf("\nPonto encontrado:\n");
                    printf("ID: %d | Local: %s | Latitude: %.6f | Longitude: %.6f\n",
                           encontrado->dados.id_ponto,
                           encontrado->dados.nome_local,
                           encontrado->dados.latitude,
                           encontrado->dados.longitude);
                } else {
                    printf("\nPonto de entrega nao encontrado.\n");
                }
                espera_enter();
                break;
            }

            case 3: {
                if (sys->arvore_pontos_de_entrega == NULL) {
                    printf("Nenhum ponto de entrega cadastrado.\n");
                } else {
                    listar_pontos(sys->arvore_pontos_de_entrega);
                }
                espera_enter();
                break;
            }

            case 4: {
                int id = solicita_int("ID do ponto a excluir: ", 1, 999999);
                if (buscar_ponto(sys->arvore_pontos_de_entrega, id) == NULL) {
                    printf("\nPonto de entrega nao encontrado.\n");
                } else if (heap_existe_destino(sys->pedidos_de_entrega_pendentes, id)) {
                    printf("\nOperacao bloqueada: Existem pedidos pendentes para o destino %d.\n", id);
                } else {
                    sys->arvore_pontos_de_entrega = remover_ponto(sys->arvore_pontos_de_entrega, id);
                    printf("\nPonto de entrega removido com sucesso.\n");
                }
                espera_enter();
                break;
            }

            case 5: { // Perfil ADM
                if (sys->arvore_pontos_de_entrega == NULL) {
                    printf("A arvore de pontos de entrega ja esta vazia.\n");
                } else if (sys->pedidos_de_entrega_pendentes->tamanho > 0) {
                    printf("Operacao bloqueada: Libere ou despache todos os pedidos pendentes antes de limpar os pontos.\n");
                } else {
                    int confirma = solicita_int("[PERFIL ADM] Confirma liberar TODOS os pontos? (1-Sim / 2-Nao): ", 1, 2);
                    if (confirma == 1) {
                        sys->arvore_pontos_de_entrega = liberar_arvore(sys->arvore_pontos_de_entrega);
                        printf("\nTodos os pontos de entrega foram liberados.\n");
                    } else {
                        printf("\nOperacao cancelada.\n");
                    }
                }
                espera_enter();
                break;
            }

            case 6:
                break;
        }
    } while (opc != 6);
}

// 3º Menu: Pedidos
static void menu_pedidos(Sistema *sys) {
    char *opcoes[] = {
        "Inserir Novo Pedido",
        "Despachar Pedido Prioritario",
        "Visualizar Pedidos na Fila",
        "Liberar Todos os Pedidos de Entrega",
        "Sair"
    };
    int opc;

    do {
        limpa_tela();
        printf("=== MENU PEDIDOS ===\n");
        opc = mostra_menu(opcoes, 5);
        limpa_tela();

        switch (opc) {
            case 1: {
                int id_dest = solicita_int("ID do ponto de destino: ", 1, 999999);
                if (buscar_ponto(sys->arvore_pontos_de_entrega, id_dest) == NULL) {
                    printf("\nErro: O ponto de destino %d nao esta cadastrado.\n", id_dest);
                } else {
                    Pedido_entrega novo;
                    novo.id_destino = id_dest;
                    novo.cod_rastreio = solicita_int("\nCodigo de rastreio: ", 1, 9999999);
                    int prio = solicita_int("\nPrioridade (1-Expressa, 2-VIP, 3-Convencional): ", 1, 3);
                    novo.prioridade = (Prioridade) prio;
                    novo.peso_pacote = solicita_float("Peso do pacote (kg): ", 0, 10000);
                    novo.valor = solicita_float("Valor do pedido (R$): ", 0, 1000000);

                    if (heap_insere(sys->pedidos_de_entrega_pendentes, novo)) {
                        printf("\nPedido %d inserido na fila de prioridade!\n", novo.cod_rastreio);
                    } else {
                        printf("\nErro ao inserir pedido na fila.\n");
                    }
                }
                espera_enter();
                break;
            }

            case 2: {
                Pedido_entrega *despachado = (Pedido_entrega *) malloc(sizeof(Pedido_entrega));
                verificar_alocacao(despachado);

                if (heap_remove_prioritario(sys->pedidos_de_entrega_pendentes, despachado) == 1) {
                    sys->pedidos_de_entrega_despachados = registrar_pedido_processado(
                        sys->pedidos_de_entrega_despachados, despachado
                    );
                    printf("Pedido %d despachado e registrado no historico com sucesso!\n",
                           despachado->cod_rastreio);
                } else {
                    free(despachado);
                    printf("Nao ha pedidos pendentes na fila para despachar.\n");
                }
                espera_enter();
                break;
            }

            case 3: {
                heap_exibir(sys->pedidos_de_entrega_pendentes);
                espera_enter();
                break;
            }

            case 4: { // Perfil ADM
                if (sys->pedidos_de_entrega_pendentes->tamanho == 0) {
                    printf("A fila de pedidos ja esta vazia.\n");
                } else {
                    int confirma = solicita_int("[PERFIL ADM] Confirma liberar TODOS os pedidos da fila? (1-Sim / 2-Nao): ", 1, 2);
                    if (confirma == 1) {
                        heap_destroi(sys->pedidos_de_entrega_pendentes);
                        sys->pedidos_de_entrega_pendentes = (Heap *) malloc(sizeof(Heap));
                        verificar_alocacao(sys->pedidos_de_entrega_pendentes);

                        if (!heap_inicializa(sys->pedidos_de_entrega_pendentes, CAPACIDADE_INICIAL_HEAP)) {
                            printf("\nErro critico ao reinicializar a fila de pedidos.\n");
                            exit(1);
                        }
                        printf("\nTodos os pedidos pendentes foram liberados.\n");
                    } else {
                        printf("\nOperacao cancelada.\n");
                    }
                }
                espera_enter();
                break;
            }

            case 5:
                break;
        }
    } while (opc != 5);
}

// 4º Menu: Histórico
static void menu_historico(Sistema *sys) {
    char *opcoes[] = {
        "Listar Pedidos do Historico",
        "Consultar Pedido por id",
        "Sair"
    };
    int opc;

    do {
        limpa_tela();
        printf("=== MENU HISTORICO ===\n");
        opc = mostra_menu(opcoes, 3);
        limpa_tela();

        switch (opc) {
            case 1:
                consultar_historico(sys->pedidos_de_entrega_despachados);
                espera_enter();
                break;

            case 2: {
                int cod_rastreio = solicita_int("Informe o codigo de rastreio do pedido: ", 1, 9999999);
                consultar_pedido_historico(sys->pedidos_de_entrega_despachados, cod_rastreio);
                espera_enter();
                break;
            }

            case 3:
                break;
        }
    } while (opc != 3);
}

// 1º Menu: Principal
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
    int opc;

    do {
        limpa_tela();
        printf("=========================================\n");
        printf("              CITYROUTE C                \n");
        printf("=========================================\n");
        opc = mostra_menu(opcoes_principal, 5);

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
                printf("Modulo de relatorios ordenados ainda nao integrado.\n");
                espera_enter();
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
*/