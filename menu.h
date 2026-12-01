#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

#include "modelos.h"

#define CAPACIDADE_INICIAL_HEAP 16

/*
- Funcao: menu_ponto_entrega
- Complexidade Temporal: O(1) para exibicao do menu (varia conforme a operacao escolhida na arvore/heap, ate O(n))
- Exibe e gerencia o submenu de operacoes relacionadas aos pontos de entrega (inserir, buscar, listar, excluir e liberar).
 */
void menu_ponto_entrega(Sistema *sys);

/*
- Funcao: menu_pedidos
- Complexidade Temporal: O(1) para exibicao do menu (varia conforme a operacao na fila de prioridade, de O(log n) a O(n))
- Exibe e gerencia o submenu de operacoes relacionadas aos pedidos na fila de prioridade (inserir, despachar, visualizar e liberar).
 */
void menu_pedidos(Sistema *sys);

/*
- Funcao: menu_historico
- Complexidade Temporal: O(1) para exibicao do menu (O(n) nas operacoes internas de listagem e consulta no historico)
- Exibe e gerencia o submenu de consulta ao historico de pedidos ja despachados.
 */
void menu_historico(Sistema *sys);

/*
- Funcao: menu_relatorio
- Complexidade Temporal: O(1) para exibicao do menu (varia conforme a operacao escolhida)
- Exibe e gerencia o submenu de relatorios, ordenacao, benchmark e carga inicial.
 */
void menu_relatorio(Sistema *sys);

#endif