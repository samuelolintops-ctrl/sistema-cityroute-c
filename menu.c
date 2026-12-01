#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "menu.h"

#define CAPACIDADE_INICIAL_HEAP 16

/*
- Exibe e gerencia o submenu de operações relacionadas aos pontos de entrega (inserir, buscar, listar, excluir e liberar).
- Parâmetros: ponteiro para a estrutura principal do sistema (sys).
- Retorno: nenhum (void).
*/
void menu_ponto_entrega(Sistema *sys) {
    char *opcoes[] = {
        "Inserir Novo Ponto de Entrega",
        "Buscar Ponto de Entrega",
        "Listar Pontos de Entrega",
        "Excluir Ponto de Entrega",
        "Liberar Todos os Pontos de Entrega",
        "Sair"
    };
    int qtd_opcoes = sizeof(opcoes) / sizeof(opcoes[0]);
    int opc;

    do{
        limpa_tela();
        printf("=== MENU PONTO DE ENTREGA ===\n");
        opc = mostra_menu(opcoes, qtd_opcoes);
        limpa_tela();

        switch (opc) {
            case 1: {
                int id = solicita_int("ID do ponto de entrega: ", 1, INT_MAX);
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
                int id = solicita_int("ID do ponto para busca: ", 1, INT_MAX);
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
                int id = solicita_int("ID do ponto a excluir: ", 1, INT_MAX);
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

/*
- Exibe e gerencia o submenu de operações relacionadas aos pedidos na fila de prioridade (inserir, despachar, visualizar e liberar).
- Parâmetros: ponteiro para a estrutura principal do sistema (sys).
- Retorno: nenhum (void).
*/
void menu_pedidos(Sistema *sys) {
    char *opcoes[] = {
        "Inserir Novo Pedido",
        "Despachar Pedido Prioritario",
        "Consultar Proximo Pedido",
        "Visualizar Pedidos na Fila",
        "Liberar Todos os Pedidos de Entrega",
        "Sair"
    };
    int qtd_opcoes = sizeof(opcoes) / sizeof(opcoes[0]);
    int opc;

    do{
        limpa_tela();
        printf("=== MENU PEDIDOS ===\n");
        opc = mostra_menu(opcoes, qtd_opcoes);
        limpa_tela();

        switch (opc) {
            case 1: {
                int id_dest = solicita_int("ID do ponto de destino: ", 1, INT_MAX);
                if (buscar_ponto(sys->arvore_pontos_de_entrega, id_dest) == NULL) {
                    printf("\nErro: O ponto de destino %d nao esta cadastrado.\n", id_dest);
                } else {
                    Pedido_entrega novo;
                    novo.id_destino = id_dest;

                    novo.cod_rastreio = solicita_int("Codigo de rastreio: ", 1, INT_MAX);
                    if (heap_existe_codigo(sys->pedidos_de_entrega_pendentes, novo.cod_rastreio)) {
                        printf("\nErro: O codigo de rastreio %d ja possui pedido vinculado.\n", novo.cod_rastreio);
                    } else {
                        int prio = solicita_int("Prioridade (1-Expressa, 2-VIP, 3-Convencional): ", 1, 3);
                        novo.prioridade = (Prioridade) prio;
                        novo.peso_pacote = solicita_float("Peso do pacote (kg): ", 0.01f, 10000.0f);
                        novo.valor = solicita_float("Valor do pedido (R$): ", 0.0f, 1000000.0f);

                        if (heap_insere(sys->pedidos_de_entrega_pendentes, novo)) {
                            printf("\nPedido %d inserido na fila de prioridade!\n", novo.cod_rastreio);
                        } else {
                            printf("\nErro ao inserir pedido na fila.\n");
                        }                        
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
                    free(despachado); // Libera a memoria caso nao haja pedidos para despachar
                    printf("Nao ha pedidos pendentes na fila para despachar.\n");
                }
                espera_enter();
                break;
            }
            case 3: {
                Pedido_entrega *prox = heap_consulta_prioritario(sys->pedidos_de_entrega_pendentes);
                if (prox != NULL) {
                    printf("=== PROXIMO PEDIDO PRIORITARIO ===");
                    exibe_pedido(*prox);
                } else {
                    printf("\nNao ha pedidos pendentes na fila.\n");
                }
                espera_enter();
                break;
            }
            case 4: {
                heap_exibir(sys->pedidos_de_entrega_pendentes);
                espera_enter();
                break;
            }
            case 5: { // Perfil ADM
                if (sys->pedidos_de_entrega_pendentes->tamanho == 0) {
                    printf("A fila de pedidos ja esta vazia.\n");
                } else {
                    int confirma = solicita_int("[PERFIL ADM] Confirma liberar TODOS os pedidos da fila? (1-Sim / 2-Nao): ", 1, 2);
                    if (confirma == 1) {
                        heap_destroi(sys->pedidos_de_entrega_pendentes);
                        sys->pedidos_de_entrega_pendentes = (Heap *) malloc(sizeof(Heap));
                        verificar_alocacao(sys->pedidos_de_entrega_pendentes);

                        // Reinicializa a estrutura da fila apos destrui-la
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

            case 6:
                break;
        }
    } while (opc != 6);
}

/*
- Exibe e gerencia o submenu de consulta ao histórico de pedidos já despachados.
- Parâmetros: ponteiro para a estrutura principal do sistema (sys).
- Retorno: nenhum (void).
*/
void menu_historico(Sistema *sys) {
    char *opcoes[] = {
        "Listar Pedidos do Historico",
        "Consultar Pedido por id",
        "Sair"
    };
    int qtd_opcoes = sizeof(opcoes) / sizeof(opcoes[0]);
    int opc;

    do {
        limpa_tela();
        printf("=== MENU HISTORICO ===\n");
        opc = mostra_menu(opcoes, qtd_opcoes);
        limpa_tela();

        switch (opc) {
            case 1:
                consultar_historico(sys->pedidos_de_entrega_despachados);
                espera_enter();
                break;

            case 2: {
                int cod_rastreio = solicita_int("Informe o codigo de rastreio do pedido: ", 1, INT_MAX);
                consultar_pedido_historico(sys->pedidos_de_entrega_despachados, cod_rastreio);
                espera_enter();
                break;
            }

            case 3:
                break;
        }
    } while (opc != 3);
}