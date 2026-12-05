/*
 * =============================================================================
 *  MODULO 4 - Relatorios, Carga de Dados e Ordenacao
 * -----------------------------------------------------------------------------
 *  Secoes deste arquivo:
 *    1. Comparadores e contadores auxiliares
 *    2. Algoritmos de ordenacao e verificacao (Merge Sort e Insertion Sort)
 *    3. Copia do historico e relatorio ordenado (RF-13)
 *    4. Comparacao de algoritmos / benchmark (RF-14)
 *    5. Carga inicial automatizada / variavel (RF-15)
 * =============================================================================
 */

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "relatorio_ordenacao.h"
#include "bst.h"
#include "heap.h"
#include "registros.h"
#include "util.h"

#define SEMENTE_BENCHMARK      42u
#define NUM_VOLUMES            3

#define CARGA_NUM_PONTOS       300
#define CARGA_NUM_PENDENTES    2000
#define CARGA_NUM_DESPACHADOS  1000


/* =============================================================================
 *  1. COMPARADORES E CONTADORES AUXILIARES
 * ========================================================================== */

/*
- Compara dois nos do historico usando o codigo de rastreio como criterio.
- Parametros: a (primeiro no), b (segundo no) e decrescente (inverte sentido quando true).
- Retorno: negativo se 'a' vem antes, 0 se empata, positivo se 'a' vem depois de 'b'.
*/
int comparar_por_cod_rastreio(Historico *a, Historico *b, bool decrescente) {
    int va = a->dados_pedidos->cod_rastreio;
    int vb = b->dados_pedidos->cod_rastreio;
    int resultado = (va > vb) - (va < vb);
    return decrescente ? -resultado : resultado;
}

/*
- Compara dois nos do historico usando o valor monetario do pedido como criterio.
- Parametros: a (primeiro no), b (segundo no) e decrescente (inverte sentido quando true).
- Retorno: negativo se 'a' vem antes, 0 se empata, positivo se 'a' vem depois de 'b'.
*/
int comparar_por_valor(Historico *a, Historico *b, bool decrescente) {
    float va = a->dados_pedidos->valor;
    float vb = b->dados_pedidos->valor;
    int resultado = (va > vb) - (va < vb);
    return decrescente ? -resultado : resultado;
}

/*
- Retorna o nome textual correspondente ao comparador informado.
- Parametros: comparar (ponteiro para funcao comparadora de historico).
- Retorno: string com o nome do criterio ("cod_rastreio", "valor" ou "desconhecido").
*/
char *nome_criterio(ComparadorHistorico comparar) {
    if (comparar == comparar_por_cod_rastreio) return "cod_rastreio";
    if (comparar == comparar_por_valor)        return "valor";
    return "desconhecido";
}

/*
- Funcao auxiliar interna: incrementa o contador de comparacoes quando a instrumentacao esta ativa.
- Parametros: est (ponteiro para EstatisticasOrdenacao ou NULL).
- Retorno: nenhum (void).
*/
void contar_comparacao(EstatisticasOrdenacao *est) {
    if (est != NULL) est->comparacoes++;
}

/*
- Funcao auxiliar interna: incrementa o contador de movimentacoes de nos quando a instrumentacao esta ativa.
- Parametros: est (ponteiro para EstatisticasOrdenacao ou NULL).
- Retorno: nenhum (void).
*/
void contar_movimentacao(EstatisticasOrdenacao *est) {
    if (est != NULL) est->movimentacoes++;
}


/* =============================================================================
 *  2. ALGORITMOS DE ORDENACAO E VERIFICACAO (MERGE SORT E INSERTION SORT)
 * ========================================================================== */

/*
- Funcao auxiliar interna do Merge Sort: parte a lista (>= 2 nos) ao meio com ponteiros lento/rapido.
- Parametros: inicio (ponteiro para o primeiro no da lista).
- Retorno: ponteiro para o inicio da segunda metade (a primeira termina em NULL).
*/
Historico *dividir_lista(Historico *inicio) {
    Historico *lento = inicio;
    Historico *rapido = inicio->prox;

    while (rapido != NULL && rapido->prox != NULL) {
        lento = lento->prox;
        rapido = rapido->prox->prox;
    }

    Historico *segunda_metade = lento->prox;
    lento->prox = NULL;
    return segunda_metade;
}

/*
- Funcao auxiliar interna do Merge Sort: intercala duas listas ordenadas de forma iterativa e estavel.
- Parametros: esq (primeira sublista), dir (segunda sublista), comparar (criterio), decrescente (sentido) e est (estatisticas opcionais).
- Retorno: ponteiro para a cabeca da lista intercalada.
*/
Historico *intercalar(Historico *esq, Historico *dir, ComparadorHistorico comparar,
                      bool decrescente, EstatisticasOrdenacao *est) {
    Historico sentinela = { NULL, NULL };
    Historico *cauda = &sentinela;

    while (esq != NULL && dir != NULL) {
        contar_comparacao(est);
        if (comparar(esq, dir, decrescente) <= 0) {
            cauda->prox = esq;
            esq = esq->prox;
        } else {
            cauda->prox = dir;
            dir = dir->prox;
        }
        cauda = cauda->prox;
        contar_movimentacao(est);
    }

    /* O que sobrou ja esta ordenado e encadeado: um unico religamento. */
    cauda->prox = (esq != NULL) ? esq : dir;
    return sentinela.prox;
}

/*
- Ordena uma lista encadeada de historico in-place usando Merge Sort estavel.
- Parametros: inicio (cabeca da lista), comparar (criterio), decrescente (sentido) e est (contadores opcionais ou NULL).
- Retorno: ponteiro para a nova cabeca da lista ordenada.
*/
Historico *merge_sort_lista(Historico *inicio, ComparadorHistorico comparar, bool decrescente,
                            EstatisticasOrdenacao *est) {
    if (inicio == NULL || inicio->prox == NULL) {
        return inicio;
    }

    Historico *segunda = dividir_lista(inicio);
    inicio  = merge_sort_lista(inicio,  comparar, decrescente, est);
    segunda = merge_sort_lista(segunda, comparar, decrescente, est);

    return intercalar(inicio, segunda, comparar, decrescente, est);
}

/*
- Ordena uma lista encadeada de historico in-place usando Insertion Sort estavel.
- Parametros: inicio (cabeca da lista), comparar (criterio), decrescente (sentido) e est (contadores opcionais ou NULL).
- Retorno: ponteiro para a nova cabeca da lista ordenada.
*/
Historico *insertion_sort_lista(Historico *inicio, ComparadorHistorico comparar, bool decrescente,
                                EstatisticasOrdenacao *est) {
    Historico *ordenada = NULL;
    Historico *cauda = NULL;

    while (inicio != NULL) {
        Historico *atual = inicio;
        inicio = inicio->prox;

        if (cauda == NULL) {
            atual->prox = NULL;
            ordenada = atual;
            cauda = atual;
            contar_movimentacao(est);
            continue;
        }

        /* Atalho de cauda: torna o melhor caso (entrada ja ordenada) O(n) mantendo estabilidade. */
        contar_comparacao(est);
        if (comparar(cauda, atual, decrescente) <= 0) {
            atual->prox = NULL;
            cauda->prox = atual;
            cauda = atual;
            contar_movimentacao(est);
            continue;
        }

        Historico *anterior = NULL;
        Historico *candidato = ordenada;
        while (candidato != NULL) {
            contar_comparacao(est);
            if (comparar(candidato, atual, decrescente) > 0) break;
            anterior = candidato;
            candidato = candidato->prox;
        }

        atual->prox = candidato;
        if (anterior == NULL) {
            ordenada = atual;
        } else {
            anterior->prox = atual;
        }
        contar_movimentacao(est);
    }

    return ordenada;
}

/*
- Verifica se todos os pares adjacentes da lista respeitam o criterio e sentido de ordenacao.
- Parametros: cabeca (inicio da lista), comparar (criterio) e decrescente (sentido).
- Retorno: true se estiver ordenada, false caso contrario.
*/
bool historico_esta_ordenado(Historico *cabeca, ComparadorHistorico comparar, bool decrescente) {
    for (; cabeca != NULL && cabeca->prox != NULL; cabeca = cabeca->prox) {
        if (comparar(cabeca, cabeca->prox, decrescente) > 0) {
            return false;
        }
    }
    return true;
}

/*
- Funcao auxiliar interna: verifica se duas listas representam exatamente a mesma permutacao via ordem_chegada.
- Parametros: a (primeira lista) e b (segunda lista).
- Retorno: true se forem identicas, false caso contrario.
*/
bool listas_identicas(Historico *a, Historico *b) {
    while (a != NULL && b != NULL) {
        if (a->dados_pedidos->ordem_chegada != b->dados_pedidos->ordem_chegada) {
            return false;
        }
        a = a->prox;
        b = b->prox;
    }
    return a == NULL && b == NULL;
}


/* =============================================================================
 *  3. COPIA DO HISTORICO E RELATORIO ORDENADO (RF-13)
 * ========================================================================== */

/*
- Funcao auxiliar interna: aloca um no de historico que aponta para 'p' e para 'prox'.
- Parametros: p (ponteiro para Pedido_entrega) e prox (ponteiro para o proximo no).
- Retorno: ponteiro para o novo no Historico alocado.
*/
Historico *criar_no(Pedido_entrega *p, Historico *prox) {
    Historico *no = (Historico *) malloc(sizeof(Historico));
    verificar_alocacao(no);
    no->dados_pedidos = p;
    no->prox = prox;
    return no;
}

/*
- Funcao auxiliar interna: anexa um novo no ao final de uma lista mantida por (cabeca, cauda) em O(1).
- Parametros: cabeca (ponteiro para cabeca), cauda (ponteiro para cauda) e p (pedido a anexar).
- Retorno: nenhum (void).
*/
void anexar_no_final(Historico **cabeca, Historico **cauda, Pedido_entrega *p) {
    Historico *no = criar_no(p, NULL);
    if (*cauda == NULL) {
        *cabeca = no;
    } else {
        (*cauda)->prox = no;
    }
    *cauda = no;
}

/*
- Funcao auxiliar interna: aloca memoria e retorna uma copia independente do pedido de entrega informado.
- Parametros: original (ponteiro para o Pedido_entrega original).
- Retorno: ponteiro para a copia alocada ou NULL se original for NULL.
*/
Pedido_entrega *duplicar_pedido(Pedido_entrega *original) {
    if (original == NULL) {
        return NULL;
    }
    Pedido_entrega *copia = (Pedido_entrega *) malloc(sizeof(Pedido_entrega));
    verificar_alocacao(copia);
    *copia = *original;
    return copia;
}

/*
- Gera uma copia profunda de toda a lista de historico preservando a ordem original.
- Parametros: original (ponteiro para a cabeca da lista original).
- Retorno: ponteiro para a cabeca da nova lista copiada (ou NULL se vazia).
*/
Historico *copiar_historico(Historico *original) {
    Historico *copia = NULL;
    Historico *cauda = NULL;

    for (Historico *atual = original; atual != NULL; atual = atual->prox) {
        if (atual->dados_pedidos != NULL) {
            anexar_no_final(&copia, &cauda, duplicar_pedido(atual->dados_pedidos));
        }
    }
    return copia;
}

/*
- Cria uma copia do historico e a ordena utilizando Merge Sort sem alterar a lista original.
- Parametros: historico_original (lista fonte), comparar (criterio) e decrescente (sentido).
- Retorno: ponteiro para a copia ordenada (liberar com liberar_historico).
*/
Historico *ordenar_historico_merge_sort(Historico *historico_original, ComparadorHistorico comparar,
                                        bool decrescente) {
    return merge_sort_lista(copiar_historico(historico_original), comparar, decrescente, NULL);
}

/*
- Cria uma copia do historico e a ordena utilizando Insertion Sort sem alterar a lista original.
- Parametros: historico_original (lista fonte), comparar (criterio) e decrescente (sentido).
- Retorno: ponteiro para a copia ordenada (liberar com liberar_historico).
*/
Historico *ordenar_historico_insertion_sort(Historico *historico_original, ComparadorHistorico comparar,
                                            bool decrescente) {
    return insertion_sort_lista(copiar_historico(historico_original), comparar, decrescente, NULL);
}

/*
- Ordena uma copia do historico com Merge Sort, exibe o relatorio paginado reutilizando registros.h e libera a copia.
- Parametros: historico (lista original), comparar (criterio de ordenacao) e decrescente (sentido).
- Retorno: nenhum (void).
*/
void gerar_relatorio_ordenado(Historico *historico, ComparadorHistorico comparar, bool decrescente) {
    if (historico == NULL) {
        printf("Nao ha pedidos registrados no historico de despacho.\n");
        espera_enter();
        return;
    }

    Historico *copia = ordenar_historico_merge_sort(historico, comparar, decrescente);

    char subtitulo[128];
    snprintf(subtitulo, sizeof(subtitulo),
             "Criterio: %s | Ordem: %s",
             nome_criterio(comparar),
             decrescente ? "decrescente" : "crescente");

    exibir_historico_paginado(
        copia,
        "RELATORIO DE PEDIDOS DESPACHADOS",
        subtitulo,
        PAGINACAO_ITENS_PADRAO
    );

    liberar_historico(copia);
}


/* =============================================================================
 *  4. COMPARACAO DE ALGORITMOS / BENCHMARK (RF-14)
 * ========================================================================== */

/*
- Funcao auxiliar interna: gera uma lista de n pedidos com rand() para o benchmark de ordenacao.
- Parametros: n (quantidade de pedidos a gerar).
- Retorno: ponteiro para a cabeca da lista gerada.
*/
Historico *gerar_historico_teste(int n) {
    Historico *cabeca = NULL;
    for (int i = 0; i < n; i++) {
        Pedido_entrega *p = (Pedido_entrega *) malloc(sizeof(Pedido_entrega));
        verificar_alocacao(p);
        memset(p, 0, sizeof(Pedido_entrega));
        p->cod_rastreio  = (rand() % 10000) + 1;
        p->prioridade    = (Prioridade)((rand() % 3) + 1);
        p->ordem_chegada = (unsigned long)i;
        p->peso_pacote   = 0.5f + (float)(rand() % 500) / 10.0f;
        p->id_destino    = (rand() % 1000) + 1;
        p->valor         = (float)((rand() % 10000) + 1) / 10.0f;
        cabeca = registrar_pedido_processado(cabeca, p);
    }
    return cabeca;
}

/*
- Funcao auxiliar interna: mede um algoritmo sobre copias de 'fonte' (1 execucao instrumentada e 'repeticoes' cronometradas).
- Parametros: algoritmo (funcao de ordenacao), fonte (lista base), comparar (criterio), decrescente (sentido) e repeticoes (quantidade de medicoes).
- Retorno: estrutura ResultadoBench com tempo medio, contagens e copia ordenada.
*/
ResultadoBench medir(FuncaoOrdenacao algoritmo, Historico *fonte, ComparadorHistorico comparar,
                     bool decrescente, int repeticoes) {
    ResultadoBench r = { 0.0, { 0, 0 }, NULL };

    r.ordenada = algoritmo(copiar_historico(fonte), comparar, decrescente, &r.est);

    clock_t total = 0;
    for (int i = 0; i < repeticoes; i++) {
        Historico *copia = copiar_historico(fonte);

        clock_t inicio = clock();
        copia = algoritmo(copia, comparar, decrescente, NULL);
        total += clock() - inicio;

        liberar_historico(copia);
    }
    r.tempo_ms = 1000.0 * ((double)total / CLOCKS_PER_SEC) / repeticoes;
    return r;
}

/*
- Funcao auxiliar interna: imprime uma linha formatada com os resultados de benchmark de um algoritmo.
- Parametros: nome (rotulo do algoritmo) e r (ponteiro para ResultadoBench).
- Retorno: nenhum (void).
*/
void imprimir_linha_benchmark(char *nome, ResultadoBench *r) {
    printf("  %-14s | %14.4f | %14ld | %14ld\n", nome, r->tempo_ms, r->est.comparacoes, r->est.movimentacoes);
}

/*
- Executa o comparativo entre Merge Sort e Insertion Sort para N = 100, 1.000 e 10.000 e exibe os resultados.
- Parametros: comparar (criterio de ordenacao) e decrescente (sentido).
- Retorno: nenhum (void).
*/
void comparar_algoritmos(ComparadorHistorico comparar, bool decrescente) {
    int volumes[NUM_VOLUMES]    = {  100, 1000, 10000 };
    int repeticoes[NUM_VOLUMES] = { 1000,  100,    10 };

    srand(SEMENTE_BENCHMARK);

    printf("==============================================================\n");
    printf(" Comparacao de algoritmos de ordenacao\n");
    printf(" Criterio: %s | Ordem: %s\n", nome_criterio(comparar), decrescente ? "decrescente" : "crescente");
    printf(" Tempo: so a ordenacao (copia e free ficam fora da medicao)\n");
    printf(" Movimentacoes: nos religados (lista encadeada nao faz trocas de valores)\n");
    printf("==============================================================\n\n");

    for (int v = 0; v < NUM_VOLUMES; v++) {
        Historico *fonte = gerar_historico_teste(volumes[v]);

        printf("N = %d  (media de %d execucoes)\n", volumes[v], repeticoes[v]);
        printf("  %-14s | %14s | %14s | %14s\n", "Algoritmo", "Tempo (ms)", "Comparacoes", "Movimentacoes");
        printf("  ---------------|----------------|----------------|----------------\n");

        ResultadoBench merge    = medir(merge_sort_lista,     fonte, comparar, decrescente, repeticoes[v]);
        ResultadoBench insercao = medir(insertion_sort_lista, fonte, comparar, decrescente, repeticoes[v]);

        imprimir_linha_benchmark("Merge Sort", &merge);
        imprimir_linha_benchmark("Insertion Sort", &insercao);

        bool correto = historico_esta_ordenado(merge.ordenada, comparar, decrescente)
                    && historico_esta_ordenado(insercao.ordenada, comparar, decrescente)
                    && listas_identicas(merge.ordenada, insercao.ordenada);
        printf("  Verificacao (ordenado e identico nos dois): %s\n\n", correto ? "OK" : "FALHOU");

        liberar_historico(merge.ordenada);
        liberar_historico(insercao.ordenada);
        liberar_historico(fonte);
    }
}


/* =============================================================================
 *  5. CARGA INICIAL AUTOMATIZADA / VARIAVEL (RF-15)
 * ========================================================================== */

/*
- Funcao auxiliar interna: monta uma estrutura Pedido_entrega com dados deterministicos para a carga inicial.
- Parametros: cod_rastreio (codigo unico do pedido), id_destino (ponto de entrega valido) e indice (indice do laco).
- Retorno: estrutura Pedido_entrega preenchida (com ordem_chegada zerada).
*/
Pedido_entrega criar_pedido_carga(int cod_rastreio, int id_destino, int indice) {
    Pedido_entrega p;
    memset(&p, 0, sizeof(Pedido_entrega));
    p.cod_rastreio  = cod_rastreio;
    p.prioridade    = (Prioridade)((indice % 3) + 1);
    p.ordem_chegada = 0;
    p.peso_pacote   = 0.5f + (float)((indice * 13 + cod_rastreio) % 500) / 10.0f;
    p.id_destino    = id_destino;
    p.valor         = 10.0f + (float)((indice * 37 + cod_rastreio * 11) % 9900) / 10.0f;
    return p;
}

/*
- Funcao auxiliar interna: cadastra 'max' pontos novos sequenciais na arvore e guarda os IDs gerados em ids[].
- Parametros: s (ponteiro para Sistema), ids (vetor dinamico de destino) e max (quantidade desejada).
- Retorno: quantidade de pontos efetivamente inseridos.
*/
int carregar_pontos(Sistema *s, int ids[], int max) {
    int prox_id = bst_maior_id(s->arvore_pontos_de_entrega) + 1;

    for (int i = 0; i < max; i++) {
        int id = prox_id + i;
        char nome[TAM_NOME_LOCAL];
        snprintf(nome, sizeof nome, "Ponto_%06d", id);

        /* Coordenadas variando de forma simples na regiao da Bahia. */
        double latitude  = -18.0 + (double)((id * 37) % 950) / 100.0;
        double longitude = -46.5 + (double)((id * 53) % 900) / 100.0;

        s->arvore_pontos_de_entrega = cadastrar_ponto(s->arvore_pontos_de_entrega, id, nome, latitude, longitude);
        ids[i] = id;
    }
    return max;
}

/*
- Funcao auxiliar interna: gera e insere a quantidade solicitada de pedidos pendentes na heap de prioridade.
- Parametros: s (ponteiro para Sistema), ids (vetor de IDs validos), num_ids (tamanho de ids), quantidade (pedidos a criar) e prox_cod (proximo codigo unico).
- Retorno: quantidade de pedidos pendentes efetivamente inseridos.
*/
int carregar_pendentes(Sistema *s, int ids[], int num_ids, int quantidade, int *prox_cod) {
    int inseridos = 0;
    for (int i = 0; i < quantidade; i++) {
        Pedido_entrega p = criar_pedido_carga((*prox_cod)++, ids[i % num_ids], i);
        if (!heap_insere(s->pedidos_de_entrega_pendentes, p)) {
            break;
        }
        inseridos++;
    }
    return inseridos;
}

/*
- Funcao auxiliar interna: gera e registra a quantidade solicitada de pedidos despachados no historico.
- Parametros: s (ponteiro para Sistema), ids (vetor de IDs validos), num_ids (tamanho de ids), quantidade (pedidos a criar) e prox_cod (proximo codigo unico).
- Retorno: quantidade de pedidos despachados efetivamente registrados.
*/
int carregar_despachados(Sistema *s, int ids[], int num_ids, int quantidade, int *prox_cod) {
    unsigned long prox_ordem = 0;
    if (s->pedidos_de_entrega_pendentes == NULL) {
        prox_ordem = historico_proxima_ordem(s->pedidos_de_entrega_despachados);
    }

    for (int i = 0; i < quantidade; i++) {
        Pedido_entrega p = criar_pedido_carga((*prox_cod)++, ids[i % num_ids], i);
        if (s->pedidos_de_entrega_pendentes != NULL) {
            p.ordem_chegada = s->pedidos_de_entrega_pendentes->proximo_ordem++;
        } else {
            p.ordem_chegada = prox_ordem++;
        }
        s->pedidos_de_entrega_despachados =
            registrar_pedido_processado(s->pedidos_de_entrega_despachados, duplicar_pedido(&p));
    }
    return quantidade;
}

/*
- Popula o sistema de forma incremental com as quantidades informadas de pontos, pedidos pendentes e despachados.
- Parametros: s (ponteiro para Sistema), qtd_pontos (novos pontos), qtd_pendentes (novos pendentes) e qtd_despachados (novos despachados).
- Retorno: nenhum (void).
*/
void carga_inicial_personalizada(Sistema *s, int qtd_pontos, int qtd_pendentes, int qtd_despachados) {
    if (s == NULL) {
        printf("Erro: sistema nao inicializado.\n");
        return;
    }
    if (qtd_pontos < 0) qtd_pontos = 0;
    if (qtd_pendentes < 0) qtd_pendentes = 0;
    if (qtd_despachados < 0) qtd_despachados = 0;

    int *ids = NULL;
    int num_ids = 0;
    int pontos_inseridos = 0;

    if (qtd_pontos > 0) {
        ids = (int *) malloc(sizeof(int) * (size_t)qtd_pontos);
        verificar_alocacao(ids);
        pontos_inseridos = carregar_pontos(s, ids, qtd_pontos);
        num_ids = pontos_inseridos;
    }

    /* Se nenhum ponto novo foi inserido (ex.: qtd_pontos == 0), reaproveita pontos ja existentes na arvore. */
    if (num_ids == 0 && (qtd_pendentes > 0 || qtd_despachados > 0)) {
        free(ids);
        ids = NULL;
        int existentes = bst_contar_pontos(s->arvore_pontos_de_entrega);
        if (existentes > 0) {
            ids = (int *) malloc(sizeof(int) * (size_t)existentes);
            verificar_alocacao(ids);
            int pos = 0;
            bst_coletar_ids(s->arvore_pontos_de_entrega, ids, &pos);
            num_ids = pos;
        }
    }

    int pendentes = 0;
    int despachados = 0;

    if (num_ids > 0 && (qtd_pendentes > 0 || qtd_despachados > 0)) {
        int maior_heap = heap_maior_codigo(s->pedidos_de_entrega_pendentes);
        int maior_hist = historico_maior_codigo(s->pedidos_de_entrega_despachados);
        int prox_cod = (maior_heap > maior_hist ? maior_heap : maior_hist) + 1;

        if (s->pedidos_de_entrega_pendentes != NULL && qtd_pendentes > 0) {
            pendentes = carregar_pendentes(s, ids, num_ids, qtd_pendentes, &prox_cod);
        }
        if (qtd_despachados > 0) {
            despachados = carregar_despachados(s, ids, num_ids, qtd_despachados, &prox_cod);
        }
    }

    free(ids);

    printf("Carga inicial concluida (modo incremental):\n");
    printf("  + Pontos de entrega (arvore):      %d\n", pontos_inseridos);
    printf("  + Pedidos pendentes (heap):        %d\n", pendentes);
    printf("  + Pedidos despachados (historico): %d\n", despachados);
    if (num_ids == 0 && (qtd_pendentes > 0 || qtd_despachados > 0)) {
        printf("  Aviso: nao ha pontos cadastrados na arvore; pedidos nao foram gerados.\n");
    }
    if (s->pedidos_de_entrega_pendentes == NULL) {
        printf("  Aviso: heap nao inicializada, pedidos pendentes nao foram gerados.\n");
    } else {
        printf("  Total atual de pedidos pendentes:  %d\n", s->pedidos_de_entrega_pendentes->tamanho);
    }
}

/*
- Executa a carga inicial automatizada utilizando os volumes padrao do sistema.
- Parametros: s (ponteiro para Sistema).
- Retorno: nenhum (void).
*/
void carga_inicial_do_programa(Sistema *s) {
    carga_inicial_personalizada(s, CARGA_NUM_PONTOS, CARGA_NUM_PENDENTES, CARGA_NUM_DESPACHADOS);
}
