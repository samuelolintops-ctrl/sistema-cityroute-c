#include <stdio.h>
#include <stdlib.h>
#include "bst.h"
#include "heap.h"
#include "menu.h"
#include "registros.h"
#include "relatorio_ordenacao.h"
#include "usuarios.h"
#include "util.h"

#define ARQ_PONTOS_BIN    "pontos.bin"
#define ARQ_PEDIDOS_BIN   "pedidos.bin"
#define ARQ_HISTORICO_BIN "historico.bin"
#define ARQ_HISTORICO_TXT "historico.txt"
#define ARQ_USUARIOS_BIN  "usuarios.bin"


/* =============================================================================
 *  PROTOTIPOS DAS FUNCOES AUXILIARES DE INICIALIZACAO E ENCERRAMENTO
 * ========================================================================== */

/*
- Funcao: encerrar_sistema
- Complexidade Temporal: O(n) pior caso (persistencia e liberacao de todas as estruturas)
- Funcao auxiliar interna: salva os dados em disco e libera toda a memoria dinamica alocada.
*/
void encerrar_sistema(Sistema *sys);

/*
- Funcao: executar_sessao_usuario
- Complexidade Temporal: O(1) por exibicao do menu principal (varia conforme o submenu escolhido)
- Funcao auxiliar interna: executa o menu principal adaptado ao perfil do usuario logado.
*/
int executar_sessao_usuario(Sistema *sys);


/* =============================================================================
 *  IMPLEMENTACOES
 * ========================================================================== */

/*
- Funcao auxiliar interna: persiste todas as estruturas do sistema em disco e libera integralmente a memoria dinamica alocada.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void encerrar_sistema(Sistema *sys) {
    limpa_tela();
    // Persiste pontos de entrega, pedidos pendentes, historico e usuarios em disco ao encerrar
    if (salvar_pontos_bin(sys->arvore_pontos_de_entrega, ARQ_PONTOS_BIN)) {
        printf("Pontos de entrega salvos em '%s'.\n", ARQ_PONTOS_BIN);
    } else {
        printf("Aviso: Nao foi possivel salvar '%s'.\n", ARQ_PONTOS_BIN);
    }
    if (salvar_pedidos_bin(sys->pedidos_de_entrega_pendentes, ARQ_PEDIDOS_BIN)) {
        printf("Pedidos pendentes salvos em '%s'.\n", ARQ_PEDIDOS_BIN);
    } else {
        printf("Aviso: Nao foi possivel salvar '%s'.\n", ARQ_PEDIDOS_BIN);
    }
    if (salvar_historico_bin(sys->pedidos_de_entrega_despachados, ARQ_HISTORICO_BIN)) {
        printf("Historico salvo em '%s'.\n", ARQ_HISTORICO_BIN);
    } else {
        printf("Aviso: Nao foi possivel salvar '%s'.\n", ARQ_HISTORICO_BIN);
    }
    if (salvar_historico_txt(sys->pedidos_de_entrega_despachados, ARQ_HISTORICO_TXT)) {
        printf("Historico exportado em '%s'.\n", ARQ_HISTORICO_TXT);
    } else {
        printf("Aviso: Nao foi possivel salvar '%s'.\n", ARQ_HISTORICO_TXT);
    }
    if (salvar_usuarios_bin(sys->usuarios, ARQ_USUARIOS_BIN)) {
        printf("Usuarios salvos em '%s'.\n", ARQ_USUARIOS_BIN);
    } else {
        printf("Aviso: Nao foi possivel salvar '%s'.\n", ARQ_USUARIOS_BIN);
    }

    // Libera toda a memoria dinamica antes de finalizar
    sys->arvore_pontos_de_entrega = liberar_arvore(sys->arvore_pontos_de_entrega);
    heap_destroi(sys->pedidos_de_entrega_pendentes);
    free(sys->pedidos_de_entrega_pendentes);
    sys->pedidos_de_entrega_pendentes = NULL;
    liberar_historico(sys->pedidos_de_entrega_despachados);
    sys->pedidos_de_entrega_despachados = NULL;
    usuarios_destroi(sys->usuarios);
    free(sys->usuarios);
    sys->usuarios = NULL;
    sys->usuario_logado = NULL;

    printf("Memoria liberada. Encerrando o sistema...\n");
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
                case 3: menu_alterar_propria_senha(sys); break;
                case 4:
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

/*
- Ponto de entrada do CityRoute C: inicializa estruturas, carrega arquivos binarios, gerencia sessoes e encerra com seguranca.
- Parametros: nenhum (void).
- Retorno: 0 em encerramento bem-sucedido, 1 em falha critica de inicializacao.
*/
int main(void) {
    Sistema sys;
    sys.arvore_pontos_de_entrega = NULL;
    sys.pedidos_de_entrega_despachados = NULL;
    sys.usuario_logado = NULL;

    sys.pedidos_de_entrega_pendentes = (Heap *) malloc(sizeof(Heap));
    verificar_alocacao(sys.pedidos_de_entrega_pendentes);
    if (!heap_inicializa(sys.pedidos_de_entrega_pendentes, CAPACIDADE_INICIAL_HEAP)) {
        printf("Erro ao inicializar fila de pedidos.\n");
        free(sys.pedidos_de_entrega_pendentes);
        return 1;
    }

    sys.usuarios = (TabelaUsuarios *) malloc(sizeof(TabelaUsuarios));
    verificar_alocacao(sys.usuarios);
    if (!usuarios_inicializa(sys.usuarios, CAPACIDADE_INICIAL_USUARIOS)) {
        printf("Erro ao inicializar tabela de usuarios.\n");
        heap_destroi(sys.pedidos_de_entrega_pendentes);
        free(sys.pedidos_de_entrega_pendentes);
        free(sys.usuarios);
        return 1;
    }

    // Carrega pontos de entrega, pedidos pendentes, historico e usuarios salvos anteriormente em disco
    sys.arvore_pontos_de_entrega = carregar_pontos_bin(
        sys.arvore_pontos_de_entrega, ARQ_PONTOS_BIN
    );
    carregar_pedidos_bin(sys.pedidos_de_entrega_pendentes, ARQ_PEDIDOS_BIN);
    sys.pedidos_de_entrega_despachados = carregar_historico_bin(
        sys.pedidos_de_entrega_despachados, ARQ_HISTORICO_BIN
    );
    carregar_usuarios_bin(sys.usuarios, ARQ_USUARIOS_BIN);

    // Garante que proximo_ordem continue estritamente acima dos pedidos ja presentes no historico
    unsigned long ordem_historico = historico_proxima_ordem(sys.pedidos_de_entrega_despachados);
    if (ordem_historico > sys.pedidos_de_entrega_pendentes->proximo_ordem) {
        sys.pedidos_de_entrega_pendentes->proximo_ordem = ordem_historico;
    }

    // Se ainda nao existir nenhum administrador cadastrado, executa cadastro interativo inicial
    if (usuario_contar_perfil(sys.usuarios, PERFIL_ADMIN) == 0) {
        cadastro_inicial_admin(&sys, ARQ_USUARIOS_BIN);
    }

    // Loop de sessoes (login -> menu principal -> logout ou encerramento)
    while (usuario_contar_perfil(sys.usuarios, PERFIL_ADMIN) > 0) {
        if (!menu_login(&sys)) {
            break;
        }
        if (!executar_sessao_usuario(&sys)) {
            break;
        }
    }

    encerrar_sistema(&sys);
    return 0;
}
