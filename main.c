#include <stdio.h>
#include "menu.h"
#include "sistema.h"
#include "usuarios.h"
#include "util.h"
#include "sistema.h"

int main(void) {
    Sistema sys;

    if (!inicializar_sistema(&sys)) {
        return 1;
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