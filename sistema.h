#ifndef SISTEMA_H
#define SISTEMA_H

#include "modelos.h"

#define ARQ_PONTOS_BIN    "pontos.bin"
#define ARQ_PEDIDOS_BIN   "pedidos.bin"
#define ARQ_HISTORICO_BIN "historico.bin"
#define ARQ_HISTORICO_TXT "historico.txt"
#define ARQ_USUARIOS_BIN  "usuarios.bin"

/*
- Inicializa as estruturas do sistema, carrega os dados persistidos em disco e sincroniza a sequencia FIFO.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: 1 em caso de sucesso, 0 em caso de falha critica de inicializacao.
*/
int inicializar_sistema(Sistema *sys);

/*
- Carrega todas as bases de dados salvas anteriormente em arquivos binarios.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void carregar_bases_sistema(Sistema *sys);

/*
- Persiste todas as estruturas do sistema em seus respectivos arquivos em disco.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void salvar_bases_sistema(Sistema *sys);

/*
- Libera toda a memoria dinamica alocada pelas estruturas do sistema e aterra os ponteiros.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void liberar_memoria_sistema(Sistema *sys);

/*
- Persiste todas as estruturas do sistema em disco e libera integralmente a memoria dinamica alocada.
- Parametros: sys (ponteiro para a estrutura principal do sistema).
- Retorno: nenhum (void).
*/
void encerrar_sistema(Sistema *sys);

#endif