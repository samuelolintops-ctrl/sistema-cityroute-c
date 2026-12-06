#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "usuarios.h"
#include "util.h"


/* =============================================================================
 *  1. CICLO DE VIDA DA TABELA
 * ========================================================================== */

/*
- Inicializa a tabela de usuarios alocando dinamicamente o vetor inicial.
- Parametros: t (ponteiro para TabelaUsuarios) e capacidade (capacidade inicial desejada).
- Retorno: 1 em caso de sucesso, 0 se os parametros forem invalidos.
*/
int usuarios_inicializa(TabelaUsuarios *t, int capacidade){
    if(t == NULL || capacidade < 1){
        return 0;
    }
    t->dados = (Usuario *) malloc(sizeof(Usuario) * (size_t)capacidade);
    verificar_alocacao(t->dados);
    t->tamanho = 0;
    t->capacidade = capacidade;
    return 1;
}

/*
- Libera a memoria alocada dinamicamente pelo vetor de usuarios e zera seus campos.
- Parametros: t (ponteiro para TabelaUsuarios).
- Retorno: nenhum (void).
*/
void usuarios_destroi(TabelaUsuarios *t){
    if(t == NULL) return;
    if(t->dados != NULL){
        free(t->dados);
        t->dados = NULL;
    }
    t->tamanho = 0;
    t->capacidade = 0;
}


/* =============================================================================
 *  2. BUSCA, AUTENTICACAO E GERENCIAMENTO (E AUXILIAR DE BUSCA)
 * ========================================================================== */

/*
- Funcao auxiliar interna: localiza o indice de um usuario na tabela atraves do login (insensivel a maiusculas/minusculas).
- Parametros: t (ponteiro para TabelaUsuarios) e login (string de identificacao do usuario).
- Retorno: indice inteiro no vetor dados, ou -1 caso nao exista.
*/
int usuario_buscar_indice(TabelaUsuarios *t, char *login){
    if(t == NULL || t->dados == NULL || login == NULL){
        return -1;
    }
    if(strlen(login) >= TAM_LOGIN){
        return -1;
    }

    char login_busca[TAM_LOGIN];
    strncpy(login_busca, login, TAM_LOGIN - 1);
    login_busca[TAM_LOGIN - 1] = '\0';
    string_para_minusculo(login_busca);

    int i;
    for(i = 0; i < t->tamanho; i++){
        if(strcmp(t->dados[i].login, login_busca) == 0){
            return i;
        }
    }
    return -1;
}
/*
- Busca um usuario na tabela atraves do login exato.
- Parametros: t (ponteiro para TabelaUsuarios) e login (string de identificacao do usuario).
- Retorno: ponteiro para o Usuario encontrado ou NULL caso nao exista.
*/
Usuario *usuario_buscar_por_login(TabelaUsuarios *t, char *login){
    int idx = usuario_buscar_indice(t, login);
    if(idx == -1){
        return NULL;
    }
    return &t->dados[idx];
}

/*
- Conta quantos usuarios cadastrados possuem determinado perfil de acesso.
- Parametros: t (ponteiro para TabelaUsuarios) e perfil (PerfilUsuario a contabilizar).
- Retorno: quantidade inteira de usuarios com o perfil informado.
*/
int usuario_contar_perfil(TabelaUsuarios *t, PerfilUsuario perfil){
    if(t == NULL || t->dados == NULL){
        return 0;
    }
    int total = 0;
    int i;
    for(i = 0; i < t->tamanho; i++){
        if(t->dados[i].perfil == perfil){
            total++;
        }
    }
    return total;
}

/*
- Cadastra um novo usuario na tabela dinamica, padronizando login em minusculo e nome em Title Case.
- Parametros: t (ponteiro para TabelaUsuarios), login (identificador unico), nome (nome completo), senha (senha de acesso) e perfil (nivel de permissao).
- Retorno: 1 em caso de sucesso, 0 em caso de dados invalidos ou login ja existente.
*/
int usuario_cadastrar(TabelaUsuarios *t, char *login, char *nome, char *senha, PerfilUsuario perfil){
    if(t == NULL || t->dados == NULL || login == NULL || nome == NULL || senha == NULL){
        return 0;
    }
    if(login[0] == '\0' || nome[0] == '\0' || senha[0] == '\0'){
        return 0;
    }
    if(perfil != PERFIL_ADMIN && perfil != PERFIL_DESPACHANTE && perfil != PERFIL_ANALISTA){
        return 0;
    }
    if(usuario_buscar_por_login(t, login) != NULL){
        return 0;
    }

    if(t->tamanho == t->capacidade){
        if(t->capacidade > INT_MAX / 2) return 0;
        int nova_capacidade = t->capacidade * 2;
        Usuario *temp = (Usuario *) realloc(t->dados, sizeof(Usuario) * (size_t)nova_capacidade);
        verificar_alocacao(temp);
        t->dados = temp;
        t->capacidade = nova_capacidade;
    }

    Usuario novo;
    memset(&novo, 0, sizeof(Usuario));

    strncpy(novo.login, login, TAM_LOGIN - 1);
    novo.login[TAM_LOGIN - 1] = '\0';
    string_para_minusculo(novo.login);

    strncpy(novo.nome, nome, TAM_NOME_USUARIO - 1);
    novo.nome[TAM_NOME_USUARIO - 1] = '\0';
    string_para_title(novo.nome);

    strncpy(novo.senha, senha, TAM_SENHA - 1);
    novo.senha[TAM_SENHA - 1] = '\0';
    novo.perfil = perfil;

    t->dados[t->tamanho] = novo;
    t->tamanho++;
    return 1;
}

/*
- Remove um usuario da tabela pelo login, garantindo que ao menos um administrador permaneca ativo.
- Parametros: t (ponteiro para TabelaUsuarios) e login (identificador do usuario a remover).
- Retorno: 1 em caso de sucesso, 0 se nao encontrado ou se for o ultimo administrador.
*/
int usuario_remover(TabelaUsuarios *t, char *login){
    int idx = usuario_buscar_indice(t, login);
    if(idx == -1){
        return 0;
    }

    if(t->dados[idx].perfil == PERFIL_ADMIN && usuario_contar_perfil(t, PERFIL_ADMIN) <= 1){
        return 0;
    }

    int i;
    for(i = idx; i < t->tamanho - 1; i++){
        t->dados[i] = t->dados[i + 1];
    }
    t->tamanho--;
    return 1;
}

/*
- Atualiza a senha de um usuario existente na tabela.
- Parametros: t (ponteiro para TabelaUsuarios), login (identificador do usuario) e nova_senha (nova senha a registrar).
- Retorno: 1 em caso de sucesso, 0 se o usuario nao existir ou a senha for invalida.
*/
int usuario_alterar_senha(TabelaUsuarios *t, char *login, char *nova_senha){
    if(t == NULL || login == NULL || nova_senha == NULL || nova_senha[0] == '\0'){
        return 0;
    }
    Usuario *u = usuario_buscar_por_login(t, login);
    if(u == NULL){
        return 0;
    }
    memset(u->senha, 0, sizeof(u->senha));
    strncpy(u->senha, nova_senha, TAM_SENHA - 1);
    u->senha[TAM_SENHA - 1] = '\0';
    return 1;
}

/*
- Verifica se as credenciais informadas correspondem a um usuario cadastrado.
- Parametros: t (ponteiro para TabelaUsuarios), login (login digitado) e senha (senha digitada).
- Retorno: ponteiro para o Usuario autenticado ou NULL se as credenciais forem invalidas.
*/
Usuario *usuario_autenticar(TabelaUsuarios *t, char *login, char *senha){
    if(t == NULL || login == NULL || senha == NULL){
        return NULL;
    }
    Usuario *u = usuario_buscar_por_login(t, login);
    if(u == NULL){
        return NULL;
    }
    if(strcmp(u->senha, senha) == 0){
        return u;
    }
    return NULL;
}


/* =============================================================================
 *  3. EXIBICAO PAGINADA (E AUXILIAR DE PAGINACAO)
 * ========================================================================== */

/*
- Retorna o rotulo legivel associado a um valor de PerfilUsuario.
- Parametros: perfil (valor enumerado do perfil).
- Retorno: string descrevendo o perfil.
*/
char *nome_perfil(PerfilUsuario perfil){
    switch(perfil){
        case PERFIL_ADMIN:       return "ADMINISTRADOR";
        case PERFIL_DESPACHANTE: return "DESPACHANTE";
        case PERFIL_ANALISTA:    return "ANALISTA";
        default:                 return "DESCONHECIDO";
    }
}

/*
- Funcao auxiliar interna: imprime uma linha formatada da tabela paginada de usuarios sem exibir a senha.
- Parametros: contexto (ponteiro para TabelaUsuarios) e indice (posicao do usuario no vetor).
- Retorno: nenhum (void).
*/
void imprimir_linha_usuario(void *contexto, int indice){
    TabelaUsuarios *t = (TabelaUsuarios *) contexto;
    Usuario *u = &t->dados[indice];
    printf(" %-4d | %-20.20s | %-30.30s | %-15s\n",
           indice + 1,
           u->login,
           u->nome,
           nome_perfil(u->perfil));
}

/*
- Exibe todos os usuarios cadastrados com navegacao paginada no terminal.
- Parametros: t (ponteiro para TabelaUsuarios) e itens_por_pagina (quantidade de itens por pagina).
- Retorno: nenhum (void).
*/
void usuarios_listar_paginado(TabelaUsuarios *t, int itens_por_pagina){
    if(t == NULL || t->dados == NULL || t->tamanho == 0){
        printf("Nenhum usuario cadastrado.\n");
        espera_enter();
        return;
    }

    exibir_paginado(
        "USUARIOS CADASTRADOS",
        NULL,
        " #    | Login                | Nome                           | Perfil",
        "------+----------------------+--------------------------------+-----------------",
        t,
        t->tamanho,
        itens_por_pagina,
        imprimir_linha_usuario
    );
}


/* =============================================================================
 *  4. PERSISTENCIA EM ARQUIVO BINARIO
 * ========================================================================== */

/*
- Grava todos os registros da tabela de usuarios em um arquivo binario.
- Parametros: t (ponteiro para TabelaUsuarios) e nome_arquivo (caminho do arquivo binario).
- Retorno: 1 em caso de sucesso, 0 em caso de erro ao abrir ou gravar o arquivo.
*/
int salvar_usuarios_bin(TabelaUsuarios *t, char *nome_arquivo){
    if(t == NULL || nome_arquivo == NULL){
        return 0;
    }

    FILE *arq = fopen(nome_arquivo, "wb");
    if(arq == NULL){
        return 0;
    }

    if(t->tamanho > 0 && t->dados != NULL){
        if(fwrite(t->dados, sizeof(Usuario), (size_t)t->tamanho, arq) != (size_t)t->tamanho){
            fclose(arq);
            return 0;
        }
    }

    fclose(arq);
    return 1;
}

/*
- Le os usuarios gravados em um arquivo binario e popula a tabela dinamica.
- Parametros: t (ponteiro para TabelaUsuarios inicializada) e nome_arquivo (caminho do arquivo binario).
- Retorno: 1 em caso de sucesso, 0 se o arquivo nao existir ou ocorrer falha na leitura.
*/
int carregar_usuarios_bin(TabelaUsuarios *t, char *nome_arquivo){
    if(t == NULL || t->dados == NULL || nome_arquivo == NULL){
        return 0;
    }

    FILE *arq = fopen(nome_arquivo, "rb");
    if(arq == NULL){
        return 0;
    }

    Usuario lido;
    while(fread(&lido, sizeof(Usuario), 1, arq) == 1){
        lido.login[TAM_LOGIN - 1] = '\0';
        lido.nome[TAM_NOME_USUARIO - 1] = '\0';
        lido.senha[TAM_SENHA - 1] = '\0';
        usuario_cadastrar(t, lido.login, lido.nome, lido.senha, lido.perfil);
    }

    fclose(arq);
    return 1;
}
