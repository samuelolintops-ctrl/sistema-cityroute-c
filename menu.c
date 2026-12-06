#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include "menu.h"
#include "util.h"
#include "heap.h"
#include "bst.h"
#include "registros.h"
#include "relatorio_ordenacao.h"
#include "usuarios.h"


/* =============================================================================
 *  1. AUTENTICACAO E ACESSO INICIAL
 * ========================================================================== */

/*
- Funcao auxiliar interna: solicita uma senha e sua confirmacao ate que ambas coincidam (ou EOF).
- Parametros: rotulo (mensagem inicial), senha_out (buffer de destino) e tam (tamanho do buffer).
- Retorno: 1 se a senha foi confirmada com sucesso, 0 em caso de EOF.
*/
int solicitar_senha_confirmada(char *rotulo, char senha_out[], size_t tam) {
    char confirmacao[TAM_SENHA];
    while (1) {
        le_string_nao_vazia(rotulo, senha_out, tam);
        if (feof(stdin)) return 0;
        le_string_nao_vazia("Confirme a senha: ", confirmacao, sizeof(confirmacao));
        if (feof(stdin)) return 0;
        if (strcmp(senha_out, confirmacao) == 0) {
            return 1;
        }
        printf("\nAs senhas nao coincidem. Tente novamente.\n");
    }
}

/*
- Conduz o cadastro interativo do primeiro administrador quando nao ha administradores cadastrados.
- Parametros: sys (ponteiro para a estrutura principal do sistema) e arq_usuarios (caminho do arquivo binario de usuarios).
- Retorno: nenhum (void).
*/
void cadastro_inicial_admin(Sistema *sys, char *arq_usuarios) {
    if (sys == NULL || sys->usuarios == NULL) return;

    char nome[TAM_NOME_USUARIO];
    char login[TAM_LOGIN];
    char senha[TAM_SENHA];

    limpa_tela();
    printf("=========================================\n");
    printf("   CONFIGURACAO INICIAL - CITYROUTE C    \n");
    printf("=========================================\n");
    printf("Nenhum administrador encontrado em '%s'.\n", arq_usuarios != NULL ? arq_usuarios : "usuarios.bin");
    printf("Cadastre o primeiro usuario Administrador para iniciar o sistema.\n");

    le_string_nao_vazia("Nome completo do administrador: ", nome, sizeof(nome));
    if (feof(stdin)) return;

    while (1) {
        le_string_nao_vazia("Login do administrador: ", login, sizeof(login));
        if (feof(stdin)) return;
        if (usuario_buscar_por_login(sys->usuarios, login) == NULL) {
            break;
        }
        printf("\nErro: Ja existe um usuario com o login '%s'. Escolha outro.\n", login);
    }

    if (!solicitar_senha_confirmada("Senha do administrador: ", senha, sizeof(senha))) {
        return;
    }

    if (usuario_cadastrar(sys->usuarios, login, nome, senha, PERFIL_ADMIN)) {
        if (arq_usuarios != NULL) {
            salvar_usuarios_bin(sys->usuarios, arq_usuarios);
        }
        printf("\nAdministrador '%s' cadastrado com sucesso!\n", login);
        printf("Faca login a seguir para acessar o sistema.\n");
    } else {
        printf("\nErro ao cadastrar administrador inicial.\n");
    }
    espera_enter();
}

/*
- Exibe a tela inicial de autenticacao e valida as credenciais do usuario.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: 1 se o usuario foi autenticado com sucesso, 0 se escolheu sair do programa.
*/
int menu_login(Sistema *sys) {
    if (sys == NULL || sys->usuarios == NULL) return 0;

    char *opcoes[] = {
        "Entrar no Sistema",
        "Sair do Sistema"
    };
    int qtd_opcoes = (int)(sizeof(opcoes) / sizeof(opcoes[0]));
    int opc;

    do {
        limpa_tela();
        printf("=========================================\n");
        printf("         CITYROUTE C - LOGIN             \n");
        printf("=========================================\n");
        opc = mostra_menu(opcoes, qtd_opcoes);

        if (opc == 1) {
            limpa_tela();
            printf("=== AUTENTICACAO DE USUARIO ===\n");
            char login[TAM_LOGIN];
            char senha[TAM_SENHA];

            le_string_nao_vazia("Login: ", login, sizeof(login));
            if (feof(stdin)) return 0;
            le_string_nao_vazia("Senha: ", senha, sizeof(senha));
            if (feof(stdin)) return 0;

            Usuario *autenticado = usuario_autenticar(sys->usuarios, login, senha);
            if (autenticado != NULL) {
                sys->usuario_logado = autenticado;
                printf("\nLogin realizado com sucesso! Bem-vindo(a), %s [%s].\n",
                       autenticado->nome,
                       nome_perfil(autenticado->perfil));
                espera_enter();
                return 1;
            }

            printf("\nLogin ou senha invalidos!\n");
            espera_enter();
        }
    } while (opc != 0);

    return 0;
}


/* =============================================================================
 *  2. SUBMENUS DE OPERACOES LOGISTICAS
 * ========================================================================== */

/*
- Exibe e gerencia o submenu de operacoes relacionadas aos pontos de entrega conforme o perfil logado.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void menu_ponto_entrega(Sistema *sys) {
    if (sys == NULL || sys->usuario_logado == NULL) return;

    int eh_admin = (sys->usuario_logado->perfil == PERFIL_ADMIN);
    char *opcoes_admin[] = {
        "Inserir Novo Ponto de Entrega",
        "Buscar Ponto de Entrega",
        "Listar Pontos de Entrega",
        "Excluir Ponto de Entrega",
        "Liberar Todos os Pontos de Entrega",
        "Voltar"
    };
    char *opcoes_consulta[] = {
        "Buscar Ponto de Entrega",
        "Listar Pontos de Entrega",
        "Voltar"
    };
    int qtd_opcoes = eh_admin
        ? (int)(sizeof(opcoes_admin) / sizeof(opcoes_admin[0]))
        : (int)(sizeof(opcoes_consulta) / sizeof(opcoes_consulta[0]));
    int opc;

    do {
        limpa_tela();
        printf("=== MENU PONTO DE ENTREGA ===\n");
        opc = mostra_menu(eh_admin ? opcoes_admin : opcoes_consulta, qtd_opcoes);
        limpa_tela();

        // Mapeia a escolha para a acao correspondente ao perfil
        int acao = opc;
        if (!eh_admin && opc != 0) {
            acao = (opc == 1) ? 2 : 3;
        }

        switch (acao) {
            case 1: {
                if (!eh_admin) {
                    printf("Acesso negado: operacao restrita ao Administrador.\n");
                    espera_enter();
                    break;
                }
                int id = solicita_int("ID do ponto de entrega: ", 1, INT_MAX);
                if (buscar_ponto(sys->arvore_pontos_de_entrega, id) != NULL) {
                    printf("\nErro: Ja existe um ponto cadastrado com o ID %d.\n", id);
                } else {
                    char nome[TAM_NOME_LOCAL];
                    le_string_nao_vazia("Nome do local: ", nome, TAM_NOME_LOCAL);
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
                listar_pontos_paginado(sys->arvore_pontos_de_entrega, PAGINACAO_ITENS_PADRAO);
                break;
            }

            case 4: {
                if (!eh_admin) {
                    printf("Acesso negado: operacao restrita ao Administrador.\n");
                    espera_enter();
                    break;
                }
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
                if (!eh_admin) {
                    printf("Acesso negado: operacao restrita ao Administrador.\n");
                    espera_enter();
                    break;
                }
                if (sys->arvore_pontos_de_entrega == NULL) {
                    printf("A arvore de pontos de entrega ja esta vazia.\n");
                } else if (sys->pedidos_de_entrega_pendentes != NULL && sys->pedidos_de_entrega_pendentes->tamanho > 0) {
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

            case 0:
                break;
        }
    } while (opc != 0);
}

/*
- Exibe e gerencia o submenu de operacoes relacionadas aos pedidos na fila de prioridade conforme o perfil logado.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void menu_pedidos(Sistema *sys) {
    if (sys == NULL || sys->usuario_logado == NULL) return;

    PerfilUsuario perfil = sys->usuario_logado->perfil;
    if (perfil != PERFIL_ADMIN && perfil != PERFIL_DESPACHANTE) {
        printf("Acesso negado: seu perfil nao possui permissao para gerenciar a fila de pedidos.\n");
        espera_enter();
        return;
    }

    int eh_admin = (perfil == PERFIL_ADMIN);
    char *opcoes_admin[] = {
        "Inserir Novo Pedido",
        "Despachar Pedido Prioritario",
        "Consultar Proximo Pedido",
        "Visualizar Pedidos na Fila",
        "Liberar Todos os Pedidos de Entrega",
        "Voltar"
    };
    char *opcoes_despachante[] = {
        "Despachar Pedido Prioritario",
        "Consultar Proximo Pedido",
        "Visualizar Pedidos na Fila",
        "Voltar"
    };
    int qtd_opcoes = eh_admin
        ? (int)(sizeof(opcoes_admin) / sizeof(opcoes_admin[0]))
        : (int)(sizeof(opcoes_despachante) / sizeof(opcoes_despachante[0]));
    int opc;

    do {
        limpa_tela();
        printf("=== MENU PEDIDOS ===\n");
        opc = mostra_menu(eh_admin ? opcoes_admin : opcoes_despachante, qtd_opcoes);
        limpa_tela();

        // Despachante acessa apenas despachar (2), consultar proximo (3) e visualizar fila (4)
        int acao = opc;
        if (!eh_admin && opc != 0) {
            acao = opc + 1;
        }

        switch (acao) {
            case 1: {
                if (!eh_admin) {
                    printf("Acesso negado: apenas Administradores podem inserir novos pedidos.\n");
                    espera_enter();
                    break;
                }
                int id_dest = solicita_int("\nID do ponto de destino: ", 1, INT_MAX);
                if (buscar_ponto(sys->arvore_pontos_de_entrega, id_dest) == NULL) {
                    printf("\nErro: O ponto de destino %d nao esta cadastrado.\n", id_dest);
                } else {
                    Pedido_entrega novo;
                    // Zera todos os bytes da struct novo na memoria para evitar lixo e warnings
                    memset(&novo, 0, sizeof(Pedido_entrega));
                    novo.id_destino = id_dest;
                    novo.cod_rastreio = solicita_int("\nCodigo de rastreio: ", 1, INT_MAX);
                    if (heap_existe_codigo(sys->pedidos_de_entrega_pendentes, novo.cod_rastreio) ||
                        consultar_pedido_historico(sys->pedidos_de_entrega_despachados, novo.cod_rastreio, 0) != NULL) {
                        printf("\nErro: O codigo de rastreio %d ja possui pedido vinculado.\n", novo.cod_rastreio);
                    } else {
                        int prio = solicita_int("\nPrioridade (1-Expressa, 2-VIP, 3-Convencional): ", 1, 3);
                        novo.prioridade = (Prioridade) prio;
                        novo.peso_pacote = solicita_float("\nPeso do pacote (kg): ", 0.01f, 10000.0f);
                        novo.valor = solicita_float("\nValor do pedido (R$): ", 0.0f, 1000000.0f);

                        if (heap_insere(sys->pedidos_de_entrega_pendentes, novo)) {
                            printf("\nPedido inserido na fila de prioridade!\n");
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
                    strncpy(despachado->login_despachante, sys->usuario_logado->login, TAM_LOGIN - 1);
                    despachado->login_despachante[TAM_LOGIN - 1] = '\0';
                    strncpy(despachado->nome_despachante, sys->usuario_logado->nome, TAM_NOME_USUARIO - 1);
                    despachado->nome_despachante[TAM_NOME_USUARIO - 1] = '\0';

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
                heap_exibir_paginado(sys->pedidos_de_entrega_pendentes, PAGINACAO_ITENS_PADRAO);
                break;
            }

            case 5: { // Perfil ADM
                if (!eh_admin) {
                    printf("Acesso negado: operacao restrita ao Administrador.\n");
                    espera_enter();
                    break;
                }
                if (sys->pedidos_de_entrega_pendentes == NULL || sys->pedidos_de_entrega_pendentes->tamanho == 0) {
                    printf("A fila de pedidos ja esta vazia.\n");
                } else {
                    int confirma = solicita_int("[PERFIL ADM] Confirma liberar TODOS os pedidos da fila? (1-Sim / 2-Nao): ", 1, 2);
                    if (confirma == 1) {
                        unsigned long ordem_anterior = sys->pedidos_de_entrega_pendentes->proximo_ordem;
                        unsigned long ordem_historico = historico_proxima_ordem(sys->pedidos_de_entrega_despachados);
                        unsigned long ordem_preservada = (ordem_anterior > ordem_historico) ? ordem_anterior : ordem_historico;

                        heap_destroi(sys->pedidos_de_entrega_pendentes);

                        // Reinicializa a estrutura da fila apos destrui-la
                        if (!heap_inicializa(sys->pedidos_de_entrega_pendentes, CAPACIDADE_INICIAL_HEAP)) {
                            printf("\nErro ao reinicializar a fila de pedidos.\n");
                            exit(1);
                        }
                        sys->pedidos_de_entrega_pendentes->proximo_ordem = ordem_preservada;
                        printf("\nTodos os pedidos pendentes foram liberados.\n");
                    } else {
                        printf("\nOperacao cancelada.\n");
                    }
                }
                espera_enter();
                break;
            }

            case 0:
                break;
        }
    } while (opc != 0);
}

/*
- Exibe e gerencia o submenu de consulta ao historico de pedidos ja despachados.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void menu_historico(Sistema *sys) {
    if (sys == NULL || sys->usuario_logado == NULL) return;

    PerfilUsuario perfil = sys->usuario_logado->perfil;
    int apenas_proprios = (perfil == PERFIL_DESPACHANTE);

    char *opcoes[] = {
        "Listar Pedidos do Historico",
        "Consultar Pedido por Codigo de Rastreio",
        "Voltar"
    };
    int qtd_opcoes = (int)(sizeof(opcoes) / sizeof(opcoes[0]));
    int opc;

    do {
        limpa_tela();
        printf("=== MENU HISTORICO ===\n");
        opc = mostra_menu(opcoes, qtd_opcoes);
        limpa_tela();

        switch (opc) {
            case 1:
                if (apenas_proprios) {
                    consultar_historico_paginado_por_despachante(
                        sys->pedidos_de_entrega_despachados,
                        sys->usuario_logado->login,
                        sys->usuario_logado->nome,
                        PAGINACAO_ITENS_PADRAO
                    );
                } else {
                    consultar_historico_paginado(sys->pedidos_de_entrega_despachados, PAGINACAO_ITENS_PADRAO);
                }
                break;

            case 2: {
                int cod_rastreio = solicita_int("Informe o codigo de rastreio do pedido: ", 1, INT_MAX);
                if (apenas_proprios) {
                    Historico *encontrado = consultar_pedido_historico(sys->pedidos_de_entrega_despachados, cod_rastreio, 0);
                    if (encontrado != NULL && encontrado->dados_pedidos != NULL &&
                        strcmp(encontrado->dados_pedidos->login_despachante, sys->usuario_logado->login) == 0) {
                        imprimir_historico(encontrado);
                    } else {
                        printf("Pedido nao registrado no seu historico de despacho.\n");
                    }
                } else {
                    consultar_pedido_historico(sys->pedidos_de_entrega_despachados, cod_rastreio, 1);
                }
                espera_enter();
                break;
            }

            case 0:
                break;
        }
    } while (opc != 0);
}


/* =============================================================================
 *  3. SUBMENU DE RELATORIOS, BENCHMARK E CARGA (E AUXILIARES)
 * ========================================================================== */

/*
- Funcao auxiliar interna: exibe o submenu de escolha de criterio de ordenacao usado pelo relatorio (RF-13) e benchmark (RF-14).
- Parametros: criterio (ponteiro de saida que recebe o comparador escolhido).
- Retorno: true se escolheu um criterio valido, false se escolheu "Voltar".
*/
bool escolher_criterio(ComparadorHistorico *criterio) {
    char *opcoes[] = { "Codigo de rastreio", "Valor do pedido", "Voltar" };
    limpa_tela();
    printf("=== CRITERIO DE ORDENACAO ===\n");
    int opc = mostra_menu(opcoes, 3);
    if (opc == 0) return false;
    *criterio = (opc == 1) ? comparar_por_cod_rastreio : comparar_por_valor;
    return true;
}

/*
- Funcao auxiliar interna: exibe o submenu de escolha de sentido de ordenacao usado pelo relatorio (RF-13) e benchmark (RF-14).
- Parametros: decrescente (ponteiro de saida: true para decrescente, false para crescente).
- Retorno: true se escolheu um sentido valido, false se escolheu "Voltar".
*/
bool escolher_sentido(bool *decrescente) {
    char *opcoes[] = { "Crescente", "Decrescente", "Voltar" };
    limpa_tela();
    printf("=== SENTIDO DA ORDENACAO ===\n");
    int opc = mostra_menu(opcoes, 3);
    if (opc == 0) return false;
    *decrescente = (opc == 2);
    return true;
}

/*
- Funcao auxiliar interna: conduz o fluxo interativo do RF-13 (relatorio ordenado paginado sobre copia do historico).
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void relatorio_ordenado(Sistema *sys) {
    if (sys->pedidos_de_entrega_despachados == NULL) {
        printf("Nao ha pedidos no historico de despacho.\n"
               "Despache pedidos ou use a Carga Inicial Variavel.\n");
        espera_enter();
        return;
    }

    ComparadorHistorico criterio;
    bool decrescente;
    int etapa = 0;

    while (true) {
        if (etapa == 0) {
            if (!escolher_criterio(&criterio)) return;
            etapa = 1;
        }
        else if (etapa == 1) {
            if (!escolher_sentido(&decrescente)) {
                etapa = 0;
                continue;
            }

            limpa_tela();
            gerar_relatorio_ordenado(sys->pedidos_de_entrega_despachados, criterio, decrescente);
            break;
        }
    }
}

/*
- Funcao auxiliar interna: conduz o fluxo interativo do RF-14 (comparacao Merge Sort x Insertion Sort com N = 100, 1.000 e 10.000).
- Parametros: nenhum (void).
- Retorno: nenhum (void).
*/
void comparar_algoritmos_menu(void) {
    ComparadorHistorico criterio;
    bool decrescente;
    int etapa = 0;

    while (true) {
        if (etapa == 0) {
            if (!escolher_criterio(&criterio)) return; // Sai para o menu pai
            etapa = 1;
        }
        else if (etapa == 1) {
            if (!escolher_sentido(&decrescente)) {
                etapa = 0; // Volta para o Criterio
                continue;
            }

            limpa_tela();
            printf("Executando (o Insertion Sort com N = 10000 pode levar alguns segundos)...\n\n");
            comparar_algoritmos(criterio, decrescente);
            espera_enter();
            break; // Finaliza o fluxo com sucesso
        }
    }
}

/*
- Funcao auxiliar interna: exibe o submenu da carga inicial variavel (RF-15) permitindo escolher presets ou quantidades personalizadas.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void carga_inicial_menu(Sistema *sys) {
    char *opcoes[] = {
        "Carga Pequena (20 pontos, 50 pendentes, 50 despachados)",
        "Carga Media (100 pontos, 500 pendentes, 500 despachados)",
        "Carga Grande (300 pontos, 2.000 pendentes, 1.000 despachados)",
        "Carga Personalizada (Digitar quantidades)",
        "Voltar"
    };
    int qtd_opcoes = (int)(sizeof(opcoes) / sizeof(opcoes[0]));
    int opc;

    do {
        limpa_tela();
        printf("=== CARGA INICIAL VARIAVEL (MODO INCREMENTAL) ===\n");
        opc = mostra_menu(opcoes, qtd_opcoes);
        limpa_tela();

        switch (opc) {
            case 1:
                carga_inicial_personalizada(sys, 20, 50, 50);
                espera_enter();
                break;

            case 2:
                carga_inicial_personalizada(sys, 100, 500, 500);
                espera_enter();
                break;

            case 3:
                carga_inicial_do_programa(sys);
                espera_enter();
                break;

            case 4: {
                int pontos_existentes = bst_contar_pontos(sys->arvore_pontos_de_entrega);
                printf("=== CARGA PERSONALIZADA ===\n");
                printf("Pontos ja cadastrados na arvore: %d\n\n", pontos_existentes);

                int qtd_pontos = solicita_int("Quantidade de novos pontos de entrega (0 a 10000): ", 0, CARGA_MAX_PONTOS);
                int qtd_pendentes = solicita_int("Quantidade de pedidos pendentes (0 a 10000): ", 0, CARGA_MAX_PENDENTES);
                int qtd_despachados = solicita_int("Quantidade de pedidos despachados (0 a 10000): ", 0, CARGA_MAX_DESPACHADOS);

                printf("\n");
                carga_inicial_personalizada(sys, qtd_pontos, qtd_pendentes, qtd_despachados);
                espera_enter();
                break;
            }

            case 0:
                break;
        }
    } while (opc != 0);
}

/*
- Exibe e gerencia o submenu de relatorios, ordenacao, benchmark e carga de dados conforme o perfil logado.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void menu_relatorio(Sistema *sys) {
    if (sys == NULL || sys->usuario_logado == NULL) return;

    PerfilUsuario perfil = sys->usuario_logado->perfil;
    if (perfil != PERFIL_ADMIN && perfil != PERFIL_ANALISTA) {
        printf("Acesso negado: seu perfil nao possui permissao para acessar relatorios.\n");
        espera_enter();
        return;
    }

    int eh_admin = (perfil == PERFIL_ADMIN);
    char *opcoes_admin[] = {
        "Relatorio Ordenado",
        "Comparar Algoritmos de Ordenacao",
        "Carga Inicial Variavel",
        "Voltar"
    };
    char *opcoes_analista[] = {
        "Relatorio Ordenado",
        "Comparar Algoritmos de Ordenacao",
        "Voltar"
    };
    int qtd_opcoes = eh_admin
        ? (int)(sizeof(opcoes_admin) / sizeof(opcoes_admin[0]))
        : (int)(sizeof(opcoes_analista) / sizeof(opcoes_analista[0]));
    int opc;

    do {
        limpa_tela();
        printf("=== MENU RELATORIO ===\n");
        opc = mostra_menu(eh_admin ? opcoes_admin : opcoes_analista, qtd_opcoes);
        limpa_tela();

        switch (opc) {
            case 1:
                relatorio_ordenado(sys);
                break;

            case 2:
                comparar_algoritmos_menu();
                break;

            case 3:
                if (!eh_admin) {
                    printf("Acesso negado: operacao restrita ao Administrador.\n");
                    espera_enter();
                } else {
                    carga_inicial_menu(sys);
                }
                break;

            case 0:
                break;
        }
    } while (opc != 0);
}


/* =============================================================================
 *  4. SUBMENU DE USUARIOS E SENHA
 * ========================================================================== */

/*
- Exibe e gerencia o submenu de usuarios (cadastrar, listar, alterar senha e remover), exclusivo para Administradores.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void menu_usuarios(Sistema *sys) {
    if (sys == NULL || sys->usuario_logado == NULL || sys->usuarios == NULL) return;

    if (sys->usuario_logado->perfil != PERFIL_ADMIN) {
        printf("Acesso negado: gerenciamento de usuarios e restrito ao Administrador.\n");
        espera_enter();
        return;
    }

    char *opcoes[] = {
        "Cadastrar Novo Usuario",
        "Listar Usuarios Cadastrados",
        "Alterar Senha de Usuario",
        "Remover Usuario",
        "Voltar"
    };
    int qtd_opcoes = (int)(sizeof(opcoes) / sizeof(opcoes[0]));
    int opc;

    do {
        limpa_tela();
        printf("=== MENU GERENCIAMENTO DE USUARIOS ===\n");
        opc = mostra_menu(opcoes, qtd_opcoes);
        limpa_tela();

        switch (opc) {
            case 1: {
                char login_atual[TAM_LOGIN];
                strncpy(login_atual, sys->usuario_logado->login, TAM_LOGIN - 1);
                login_atual[TAM_LOGIN - 1] = '\0';

                char login[TAM_LOGIN];
                char nome[TAM_NOME_USUARIO];
                char senha[TAM_SENHA];

                printf("=== CADASTRAR NOVO USUARIO ===\n");
                le_string_nao_vazia("Login: ", login, sizeof(login));
                if (feof(stdin)) break;

                if (usuario_buscar_por_login(sys->usuarios, login) != NULL) {
                    printf("\nErro: Ja existe um usuario cadastrado com o login '%s'.\n", login);
                    espera_enter();
                    break;
                }

                le_string_nao_vazia("Nome completo: ", nome, sizeof(nome));
                if (feof(stdin)) break;

                int perfil_opc = solicita_int("\nPerfil (1-Administrador, 2-Despachante, 3-Analista): ", 1, 3);

                if (!solicitar_senha_confirmada("Senha: ", senha, sizeof(senha))) {
                    break;
                }

                if (usuario_cadastrar(sys->usuarios, login, nome, senha, (PerfilUsuario) perfil_opc)) {
                    // Reatualiza ponteiro do usuario logado caso realloc tenha movido o vetor
                    sys->usuario_logado = usuario_buscar_por_login(sys->usuarios, login_atual);
                    printf("\nUsuario '%s' [%s] cadastrado com sucesso!\n",
                           login, nome_perfil((PerfilUsuario) perfil_opc));
                } else {
                    printf("\nErro ao cadastrar usuario.\n");
                }
                espera_enter();
                break;
            }

            case 2:
                usuarios_listar_paginado(sys->usuarios, PAGINACAO_ITENS_PADRAO);
                break;

            case 3: {
                char login[TAM_LOGIN];
                char nova_senha[TAM_SENHA];

                printf("=== ALTERAR SENHA DE USUARIO ===\n");
                le_string_nao_vazia("Login do usuario: ", login, sizeof(login));
                if (feof(stdin)) break;

                if (usuario_buscar_por_login(sys->usuarios, login) == NULL) {
                    printf("\nUsuario '%s' nao encontrado.\n", login);
                    espera_enter();
                    break;
                }

                if (!solicitar_senha_confirmada("Nova senha: ", nova_senha, sizeof(nova_senha))) {
                    break;
                }

                if (usuario_alterar_senha(sys->usuarios, login, nova_senha)) {
                    printf("\nSenha do usuario '%s' atualizada com sucesso!\n", login);
                } else {
                    printf("\nErro ao atualizar senha.\n");
                }
                espera_enter();
                break;
            }

            case 4: {
                char login_atual[TAM_LOGIN];
                strncpy(login_atual, sys->usuario_logado->login, TAM_LOGIN - 1);
                login_atual[TAM_LOGIN - 1] = '\0';

                char login[TAM_LOGIN];
                printf("=== REMOVER USUARIO ===\n");
                le_string_nao_vazia("Login do usuario a remover: ", login, sizeof(login));
                if (feof(stdin)) break;

                if (strcmp(login, login_atual) == 0) {
                    printf("\nOperacao bloqueada: voce nao pode remover o proprio usuario logado.\n");
                } else {
                    Usuario *alvo = usuario_buscar_por_login(sys->usuarios, login);
                    if (alvo == NULL) {
                        printf("\nUsuario '%s' nao encontrado.\n", login);
                    } else if (alvo->perfil == PERFIL_ADMIN &&
                               usuario_contar_perfil(sys->usuarios, PERFIL_ADMIN) <= 1) {
                        printf("\nOperacao bloqueada: nao e possivel remover o ultimo administrador.\n");
                    } else {
                        int confirma = solicita_int("\nConfirma a remocao deste usuario? (1-Sim / 2-Nao): ", 1, 2);
                        if (confirma == 1) {
                            if (usuario_remover(sys->usuarios, login)) {
                                // Reatualiza ponteiro do usuario logado apos deslocamento do vetor
                                sys->usuario_logado = usuario_buscar_por_login(sys->usuarios, login_atual);
                                printf("\nUsuario '%s' removido com sucesso.\n", login);
                            } else {
                                printf("\nNao foi possivel remover o usuario.\n");
                            }
                        } else {
                            printf("\nOperacao cancelada.\n");
                        }
                    }
                }
                espera_enter();
                break;
            }

            case 0:
                break;
        }
    } while (opc != 0);
}

/*
- Permite ao usuario autenticado alterar sua propria senha validando a senha atual.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void menu_alterar_propria_senha(Sistema *sys) {
    if (sys == NULL || sys->usuario_logado == NULL || sys->usuarios == NULL) return;

    char senha_atual[TAM_SENHA];
    char nova_senha[TAM_SENHA];

    limpa_tela();
    printf("=== ALTERAR MINHA SENHA ===\n");
    le_string_nao_vazia("Senha atual: ", senha_atual, sizeof(senha_atual));
    if (feof(stdin)) return;

    if (strcmp(sys->usuario_logado->senha, senha_atual) != 0) {
        printf("\nSenha atual incorreta. Operacao cancelada.\n");
        espera_enter();
        return;
    }

    if (!solicitar_senha_confirmada("Nova senha: ", nova_senha, sizeof(nova_senha))) {
        return;
    }

    if (usuario_alterar_senha(sys->usuarios, sys->usuario_logado->login, nova_senha)) {
        printf("\nSua senha foi alterada com sucesso!\n");
    } else {
        printf("\nErro ao alterar senha.\n");
    }
    espera_enter();
}

/*
- Funcao auxiliar interna: executa o menu principal adaptado ao perfil do usuario autenticado.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: 1 se o usuario escolheu trocar de conta (logout), 0 se escolheu sair do sistema.
*/
int executar_sessao_usuario(Sistema *sys) {
    char *opcoes_admin[] = {
        "Pontos de Entrega",
        "Pedidos e Fila de Despacho",
        "Historico de Pedidos",
        "Relatorios e Analise de Desempenho",
        "Gerenciamento de Usuarios",
        "Alterar Minha Senha",
        "Trocar de Usuario (Logout)",
        "Sair do Sistema"
    };
    char *opcoes_despachante[] = {
        "Pedidos e Fila de Despacho",
        "Pontos de Entrega (Consulta)",
        "Historico de Pedidos (Meus Despachos)",
        "Alterar Minha Senha",
        "Trocar de Usuario (Logout)",
        "Sair do Sistema"
    };
    char *opcoes_analista[] = {
        "Pontos de Entrega (Consulta)",
        "Historico de Pedidos",
        "Relatorios e Analise de Desempenho",
        "Alterar Minha Senha",
        "Trocar de Usuario (Logout)",
        "Sair do Sistema"
    };

    while (sys->usuario_logado != NULL) {
        PerfilUsuario perfil = sys->usuario_logado->perfil;
        char **opcoes;
        int qtd_opcoes;

        if (perfil == PERFIL_ADMIN) {
            opcoes = opcoes_admin;
            qtd_opcoes = (int)(sizeof(opcoes_admin) / sizeof(opcoes_admin[0]));
        } else if (perfil == PERFIL_DESPACHANTE) {
            opcoes = opcoes_despachante;
            qtd_opcoes = (int)(sizeof(opcoes_despachante) / sizeof(opcoes_despachante[0]));
        } else {
            opcoes = opcoes_analista;
            qtd_opcoes = (int)(sizeof(opcoes_analista) / sizeof(opcoes_analista[0]));
        }

        limpa_tela();
        printf("=========================================\n");
        printf("              CITYROUTE C                \n");
        printf("=========================================\n");
        printf(" Usuario: %s (%s)\n", sys->usuario_logado->nome, sys->usuario_logado->login);
        printf(" Perfil : %s\n", nome_perfil(perfil));
        printf("=========================================\n");

        int opc = mostra_menu(opcoes, qtd_opcoes);

        if (opc == 0) {
            return 0; // Sair do sistema
        }

        if (perfil == PERFIL_ADMIN) {
            switch (opc) {
                case 1: menu_ponto_entrega(sys); break;
                case 2: menu_pedidos(sys); break;
                case 3: menu_historico(sys); break;
                case 4: menu_relatorio(sys); break;
                case 5: menu_usuarios(sys); break;
                case 6: menu_alterar_propria_senha(sys); break;
                case 7:
                    sys->usuario_logado = NULL;
                    return 1; // Logout
            }
        } else if (perfil == PERFIL_DESPACHANTE) {
            switch (opc) {
                case 1: menu_pedidos(sys); break;
                case 2: menu_ponto_entrega(sys); break;
                case 3: menu_historico(sys); break;
                case 4: menu_alterar_propria_senha(sys); break;
                case 5:
                    sys->usuario_logado = NULL;
                    return 1; // Logout
            }
        } else {
            switch (opc) {
                case 1: menu_ponto_entrega(sys); break;
                case 2: menu_historico(sys); break;
                case 3: menu_relatorio(sys); break;
                case 4: menu_alterar_propria_senha(sys); break;
                case 5:
                    sys->usuario_logado = NULL;
                    return 1; // Logout
            }
        }
    }

    return 1;
}
