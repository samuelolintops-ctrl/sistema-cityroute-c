#ifndef USUARIOS_H_INCLUDED
#define USUARIOS_H_INCLUDED

#include "modelos.h"


/* =============================================================================
 *  1. CICLO DE VIDA DA TABELA
 * ========================================================================== */

/*
- Funcao: usuarios_inicializa
- Complexidade Temporal: O(1) pior caso
- Aloca o vetor dinamico de usuarios. Retorna 1 em sucesso, 0 em falha.
*/
int usuarios_inicializa(TabelaUsuarios *t, int capacidade);

/*
- Funcao: usuarios_destroi
- Complexidade Temporal: O(1) pior caso
- Libera a memoria alocada dinamicamente pela tabela de usuarios e zera seus campos.
*/
void usuarios_destroi(TabelaUsuarios *t);


/* =============================================================================
 *  2. BUSCA, AUTENTICACAO E GERENCIAMENTO (E AUXILIAR DE BUSCA)
 * ========================================================================== */

/*
- Funcao: usuario_buscar_indice
- Complexidade Temporal: O(n) pior caso
- Funcao auxiliar interna: retorna o indice do usuario na tabela pelo login, ou -1 se nao encontrado.
*/
int usuario_buscar_indice(TabelaUsuarios *t, char *login);

/*
- Funcao: usuario_buscar_por_login
- Complexidade Temporal: O(n) pior caso
- Busca um usuario pelo login na tabela. Retorna ponteiro para o usuario ou NULL se nao encontrado.
*/
Usuario *usuario_buscar_por_login(TabelaUsuarios *t, char *login);

/*
- Funcao: usuario_contar_perfil
- Complexidade Temporal: O(n) pior caso
- Conta quantos usuarios cadastrados possuem o perfil informado.
*/
int usuario_contar_perfil(TabelaUsuarios *t, PerfilUsuario perfil);

/*
- Funcao: usuario_cadastrar
- Complexidade Temporal: O(n) pior caso (devido a verificacao de duplicidade e eventual realloc)
- Cadastra um novo usuario na tabela sem permitir logins duplicados. Retorna 1 em sucesso, 0 em falha.
*/
int usuario_cadastrar(TabelaUsuarios *t, char *login, char *nome, char *senha, PerfilUsuario perfil);

/*
- Funcao: usuario_remover
- Complexidade Temporal: O(n) pior caso
- Remove um usuario pelo login, bloqueando a exclusao do ultimo administrador. Retorna 1 em sucesso, 0 em falha.
*/
int usuario_remover(TabelaUsuarios *t, char *login);

/*
- Funcao: usuario_alterar_senha
- Complexidade Temporal: O(n) pior caso
- Altera a senha de um usuario existente identificado pelo login. Retorna 1 em sucesso, 0 em falha.
*/
int usuario_alterar_senha(TabelaUsuarios *t, char *login, char *nova_senha);

/*
- Funcao: usuario_autenticar
- Complexidade Temporal: O(n) pior caso
- Valida login e senha contra os registros da tabela. Retorna ponteiro para o usuario autenticado ou NULL.
*/
Usuario *usuario_autenticar(TabelaUsuarios *t, char *login, char *senha);


/* =============================================================================
 *  3. EXIBICAO PAGINADA (E AUXILIAR DE PAGINACAO)
 * ========================================================================== */

/*
- Funcao: nome_perfil
- Complexidade Temporal: O(1) pior caso
- Retorna a descricao textual correspondente ao perfil de acesso informado.
*/
char *nome_perfil(PerfilUsuario perfil);

/*
- Funcao: imprimir_linha_usuario
- Complexidade Temporal: O(1) pior caso
- Funcao auxiliar interna: imprime uma linha formatada da tabela paginada de usuarios sem exibir a senha.
*/
void imprimir_linha_usuario(void *contexto, int indice);

/*
- Funcao: usuarios_listar_paginado
- Complexidade Temporal: O(k) por pagina exibida
- Exibe de forma paginada os usuarios cadastrados (login, nome e perfil), sem expor senhas.
*/
void usuarios_listar_paginado(TabelaUsuarios *t, int itens_por_pagina);


/* =============================================================================
 *  4. PERSISTENCIA EM ARQUIVO BINARIO
 * ========================================================================== */

/*
- Funcao: salvar_usuarios_bin
- Complexidade Temporal: O(n) pior caso
- Grava todos os usuarios cadastrados em um arquivo binario. Retorna 1 em sucesso, 0 em falha.
*/
int salvar_usuarios_bin(TabelaUsuarios *t, char *nome_arquivo);

/*
- Funcao: carregar_usuarios_bin
- Complexidade Temporal: O(n) pior caso
- Carrega os usuarios gravados em arquivo binario para a tabela dinamica. Retorna 1 em sucesso, 0 em falha.
*/
int carregar_usuarios_bin(TabelaUsuarios *t, char *nome_arquivo);

#endif // USUARIOS_H_INCLUDED
