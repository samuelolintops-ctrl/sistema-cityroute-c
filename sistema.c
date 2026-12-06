#include <stdio.h>
#include <stdlib.h>
#include "sistema.h"
#include "bst.h"
#include "heap.h"
#include "registros.h"
#include "usuarios.h"
#include "util.h"
#include "menu.h"


/* =============================================================================
-  1. CARREGAMENTO E PERSISTENCIA DAS BASES
- ========================================================================== */

/*
- Carrega todas as bases de dados salvas anteriormente em arquivos binarios.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void carregar_bases_sistema(Sistema *sys) {
    if (sys == NULL) return;

    sys->arvore_pontos_de_entrega = carregar_pontos_bin(
        sys->arvore_pontos_de_entrega, ARQ_PONTOS_BIN
    );
    carregar_pedidos_bin(sys->pedidos_de_entrega_pendentes, ARQ_PEDIDOS_BIN);
    sys->pedidos_de_entrega_despachados = carregar_historico_bin(
        sys->pedidos_de_entrega_despachados, ARQ_HISTORICO_BIN
    );
    carregar_usuarios_bin(sys->usuarios, ARQ_USUARIOS_BIN);
}

/*
- Persiste todas as estruturas do sistema em seus respectivos arquivos em disco.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void salvar_bases_sistema(Sistema *sys) {
    if (sys == NULL) return;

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
}


/* =============================================================================
-  2. CICLO DE VIDA DO SISTEMA (INICIALIZACAO E ENCERRAMENTO)
- ========================================================================== */

/*
- Inicializa as estruturas do sistema, carrega os dados persistidos em disco e sincroniza a sequencia FIFO.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: 1 em caso de sucesso, 0 em caso de falha critica de inicializacao.
*/
int inicializar_sistema(Sistema *sys) {
    if (sys == NULL) return 0;

    sys->arvore_pontos_de_entrega = NULL;
    sys->pedidos_de_entrega_despachados = NULL;
    sys->usuario_logado = NULL;

    sys->pedidos_de_entrega_pendentes = (Heap *) malloc(sizeof(Heap));
    verificar_alocacao(sys->pedidos_de_entrega_pendentes);
    if (!heap_inicializa(sys->pedidos_de_entrega_pendentes, CAPACIDADE_INICIAL_HEAP)) {
        printf("Erro ao inicializar fila de pedidos.\n");
        free(sys->pedidos_de_entrega_pendentes);
        sys->pedidos_de_entrega_pendentes = NULL;
        return 0;
    }

    sys->usuarios = (TabelaUsuarios *) malloc(sizeof(TabelaUsuarios));
    verificar_alocacao(sys->usuarios);
    if (!usuarios_inicializa(sys->usuarios, CAPACIDADE_INICIAL_USUARIOS)) {
        printf("Erro ao inicializar tabela de usuarios.\n");
        heap_destroi(sys->pedidos_de_entrega_pendentes);
        free(sys->pedidos_de_entrega_pendentes);
        sys->pedidos_de_entrega_pendentes = NULL;
        free(sys->usuarios);
        sys->usuarios = NULL;
        return 0;
    }

    carregar_bases_sistema(sys);

    // Garante que proximo_ordem continue estritamente acima dos pedidos ja presentes no historico
    unsigned long ordem_historico = historico_proxima_ordem(sys->pedidos_de_entrega_despachados);
    if (ordem_historico > sys->pedidos_de_entrega_pendentes->proximo_ordem) {
        sys->pedidos_de_entrega_pendentes->proximo_ordem = ordem_historico;
    }

    return 1;
}

/*
- Libera toda a memoria dinamica alocada pelas estruturas do sistema e aterra os ponteiros.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void liberar_memoria_sistema(Sistema *sys) {
    if (sys == NULL) return;

    sys->arvore_pontos_de_entrega = liberar_arvore(sys->arvore_pontos_de_entrega);

    if (sys->pedidos_de_entrega_pendentes != NULL) {
        heap_destroi(sys->pedidos_de_entrega_pendentes);
        free(sys->pedidos_de_entrega_pendentes);
        sys->pedidos_de_entrega_pendentes = NULL;
    }

    liberar_historico(sys->pedidos_de_entrega_despachados);
    sys->pedidos_de_entrega_despachados = NULL;

    if (sys->usuarios != NULL) {
        usuarios_destroi(sys->usuarios);
        free(sys->usuarios);
        sys->usuarios = NULL;
    }

    sys->usuario_logado = NULL;
}

/*
- Persiste todas as estruturas do sistema em disco e libera integralmente a memoria dinamica alocada.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void encerrar_sistema(Sistema *sys) {
    if (sys == NULL) return;

    limpa_tela();
    salvar_bases_sistema(sys);
    liberar_memoria_sistema(sys);
    printf("Memoria liberada. Encerrando o sistema...\n");
}