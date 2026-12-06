#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

#include <stddef.h>
#include <stdbool.h>
#include "modelos.h"

#define CAPACIDADE_INICIAL_HEAP     16
#define CAPACIDADE_INICIAL_USUARIOS 8


/* =============================================================================
 *  1. AUTENTICACAO E ACESSO INICIAL
 * ========================================================================== */

/*
- Funcao: solicitar_senha_confirmada
- Complexidade Temporal: O(k * m) pior caso (onde k e o numero de tentativas e m o tamanho da senha)
- Funcao auxiliar interna: solicita uma senha e sua confirmacao ate coincidirem (retorna 1 em sucesso, 0 em EOF).
*/
int solicitar_senha_confirmada(char *rotulo, char senha_out[], size_t tam);

/*
- Funcao: cadastro_inicial_admin
- Complexidade Temporal: O(n) pior caso (onde n e a quantidade de usuarios cadastrados)
- Conduz o cadastro interativo do primeiro administrador quando nao ha administradores em disco.
*/
void cadastro_inicial_admin(Sistema *sys, char *arq_usuarios);

/*
- Funcao: menu_login
- Complexidade Temporal: O(n) por autenticacao
- Exibe a tela inicial de autenticacao. Retorna 1 se o usuario autenticou, 0 se escolheu sair.
*/
int menu_login(Sistema *sys);



/* =============================================================================
 *  2. SUBMENUS DE OPERACOES LOGISTICAS
 * ========================================================================== */

/*
- Funcao: menu_ponto_entrega
- Complexidade Temporal: O(1) para exibicao do menu (varia conforme a operacao escolhida na arvore/heap, ate O(n))
- Exibe e gerencia o submenu de pontos de entrega conforme as permissoes do perfil logado.
*/
void menu_ponto_entrega(Sistema *sys);

/*
- Funcao: menu_pedidos
- Complexidade Temporal: O(1) para exibicao do menu (varia conforme a operacao na fila de prioridade, de O(log n) a O(n))
- Exibe e gerencia o submenu de pedidos na fila de prioridade conforme as permissoes do perfil logado.
*/
void menu_pedidos(Sistema *sys);

/*
- Funcao: menu_historico
- Complexidade Temporal: O(1) para exibicao do menu (O(n) nas operacoes internas de listagem e consulta no historico)
- Exibe e gerencia o submenu de consulta ao historico de pedidos ja despachados.
*/
void menu_historico(Sistema *sys);


/* =============================================================================
 *  3. SUBMENU DE RELATORIOS, BENCHMARK E CARGA (E AUXILIARES)
 * ========================================================================== */

/*
- Funcao: escolher_criterio
- Complexidade Temporal: O(1) pior caso (por escolha valida)
- Funcao auxiliar interna: exibe o submenu de escolha de criterio de ordenacao (codigo ou valor).
*/
bool escolher_criterio(ComparadorHistorico *criterio);

/*
- Funcao: escolher_sentido
- Complexidade Temporal: O(1) pior caso (por escolha valida)
- Funcao auxiliar interna: exibe o submenu de escolha de sentido de ordenacao (crescente ou decrescente).
*/
bool escolher_sentido(bool *decrescente);

/*
- Funcao: relatorio_ordenado
- Complexidade Temporal: O(n log n) pior caso (dominada pelo Merge Sort)
- Funcao auxiliar interna: conduz o fluxo interativo do RF-13 (relatorio ordenado sobre copia do historico).
*/
void relatorio_ordenado(Sistema *sys);

/*
- Funcao: comparar_algoritmos_menu
- Complexidade Temporal: O(n^2) pior caso (dominada pelo Insertion Sort no benchmark)
- Funcao auxiliar interna: conduz o fluxo interativo do RF-14 (comparacao Merge Sort x Insertion Sort).
*/
void comparar_algoritmos_menu(void);

/*
- Funcao: carga_inicial_menu
- Complexidade Temporal: O(P log P + M log M + D + H) pior caso
- Funcao auxiliar interna: exibe o submenu de carga inicial variavel (presets ou quantidades personalizadas).
*/
void carga_inicial_menu(Sistema *sys);

/*
- Funcao: menu_relatorio
- Complexidade Temporal: O(1) para exibicao do menu (varia conforme a operacao escolhida)
- Exibe e gerencia o submenu de relatorios, ordenacao, benchmark e carga inicial conforme o perfil logado.
*/
void menu_relatorio(Sistema *sys);


/* =============================================================================
 *  4. SUBMENU DE USUARIOS E SENHA
 * ========================================================================== */

/*
- Funcao: menu_usuarios
- Complexidade Temporal: O(1) para exibicao do menu (O(n) nas operacoes sobre a tabela de usuarios)
- Exibe e gerencia o submenu de cadastro, listagem, alteracao de senha e remocao de usuarios (exclusivo ADM).
*/
void menu_usuarios(Sistema *sys);

/*
- Funcao: menu_alterar_propria_senha
- Complexidade Temporal: O(n) pior caso
- Permite ao usuario autenticado alterar sua propria senha mediante confirmacao da senha atual.
*/
void menu_alterar_propria_senha(Sistema *sys);

/*
- Funcao: executar_sessao_usuario
- Complexidade Temporal: O(1) por exibicao do menu principal (varia conforme o submenu escolhido)
- Funcao auxiliar interna: executa o menu principal adaptado ao perfil do usuario logado.
*/
int executar_sessao_usuario(Sistema *sys);

#endif // MENU_H_INCLUDED
