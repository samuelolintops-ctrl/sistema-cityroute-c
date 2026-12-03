/*
 * =============================================================================
 *  MODULO 4 - Relatórios, Carga de Dados e Ordenação
 * -----------------------------------------------------------------------------
 *  Secoes deste arquivo:
 *    1. Gerador pseudoaleatorio (ajudo no RF14 e RF15)
 *    2. Ordenacao de pedidos despachados (utilizando merge sort e insertion sort)
 *    3. RF13 - Relatorio ordenado
 *    4. RF14 - Comparacao de algoritmos
 *    5. RF15 - Carga inicial automatizada
 * =============================================================================
 */

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "relatorio_ordenacao.h"
#include "bst.h"
#include "heap.h"
#include "registros.h"
#include "util.h"


/* =============================================================================
 *  1. GERADOR PSEUDOALEATORIO
 * ========================================================================== */

#define SPLITMIX_INCREMENTO 0x9E3779B97F4A7C15ull

void gerador_semear(Gerador *g, uint64_t semente) {
    g->estado = semente;
}

uint32_t gerador_proximo(Gerador *g) {
    uint64_t z = (g->estado += SPLITMIX_INCREMENTO);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return (uint32_t)((z ^ (z >> 31)) >> 32);
}

int gerador_intervalo(Gerador *g, int min, int max) {
    uint32_t amplitude = (uint32_t)(max - min) + 1u;
    return min + (int)(gerador_proximo(g) % amplitude);
}

double gerador_real(Gerador *g, double min, double max) {
    return min + (max - min) * ((double)gerador_proximo(g) / 4294967296.0);
}

Pedido_entrega gerador_pedido(Gerador *g, int id_destino) {
    Pedido_entrega p;
    memset(&p, 0, sizeof(Pedido_entrega));
    p.cod_rastreio  = gerador_intervalo(g, 1, GERADOR_MAX_COD_RASTREIO);
    p.prioridade    = (Prioridade)gerador_intervalo(g, PRIORIDADE_EXPRESSA, PRIORIDADE_CONVENCIONAL);
    p.ordem_chegada = 0;
    p.peso_pacote   = 0.1f + (float)gerador_intervalo(g, 0, 499) / 10.0f;
    p.id_destino    = id_destino;
    p.valor         = (float)gerador_intervalo(g, 0, 99999) / 100.0f;
    return p;
}


/* =============================================================================
 *  2. ORDENACAO DE LISTAS
 * ========================================================================== */

/* ---------- Comparadores ---------- */

int comparar_por_cod_rastreio(Historico *a, Historico *b, bool decrescente) {
    int va = a->dados_pedidos->cod_rastreio;
    int vb = b->dados_pedidos->cod_rastreio;
    int resultado = (va > vb) - (va < vb);
    return decrescente ? -resultado : resultado;
}

int comparar_por_valor(Historico *a, Historico *b, bool decrescente) {
    float va = a->dados_pedidos->valor;
    float vb = b->dados_pedidos->valor;
    int resultado = (va > vb) - (va < vb);
    return decrescente ? -resultado : resultado;
}

const char *nome_criterio(ComparadorHistorico comparar) {
    if (comparar == comparar_por_cod_rastreio) return "cod_rastreio";
    if (comparar == comparar_por_valor)        return "valor";
    return "desconhecido";
}

/* ---------- Contagem (no-op quando est == NULL) ---------- */

static void contar_comparacao(EstatisticasOrdenacao *est) {
    if (est != NULL) est->comparacoes++;
}

static void contar_movimentacao(EstatisticasOrdenacao *est) {
    if (est != NULL) est->movimentacoes++;
}

/* ---------- Merge sort ---------- */

/* Parte a lista (>= 2 nos) ao meio com ponteiros lento/rapido.
   Retorna o inicio da segunda metade; a primeira termina em NULL. */
static Historico *dividir_lista(Historico *inicio) {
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

/* Intercala duas listas ja ordenadas. Iterativo (a versao recursiva empilhava
   ate n chamadas) e estavel: em empate sai o no da esquerda. */
static Historico *intercalar(Historico *esq, Historico *dir, ComparadorHistorico comparar,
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

/* ---------- Insertion sort ---------- */

Historico *insertion_sort_lista(Historico *inicio, ComparadorHistorico comparar, bool decrescente,
                                EstatisticasOrdenacao *est) {
    Historico *ordenada = NULL;  /* lista ordenada em construcao */
    Historico *cauda = NULL;     /* ultimo no da lista ordenada */

    while (inicio != NULL) {
        Historico *atual = inicio;
        inicio = inicio->prox;  /* guarda o proximo antes de mexer em atual->prox */

        if (cauda == NULL) {  /* primeiro elemento */
            atual->prox = NULL;
            ordenada = atual;
            cauda = atual;
            contar_movimentacao(est);
            continue;
        }

        /* Atalho: se atual vem depois (ou empata com) o maior elemento, vai para o fim.
           Torna o melhor caso (entrada ja ordenada) O(n) e continua estavel. */
        contar_comparacao(est);
        if (comparar(cauda, atual, decrescente) <= 0) {
            atual->prox = NULL;
            cauda->prox = atual;
            cauda = atual;
            contar_movimentacao(est);
            continue;
        }

        /* Procura o ponto de insercao: avanca enquanto o no ordenado "vem antes ou empata".
           atual entra DEPOIS dos iguais, preservando a ordem original (estabilidade).
           Ja sabemos que existe um no maior que atual, entao a busca para antes do fim. */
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

/* ---------- Verificacao ---------- */

bool historico_esta_ordenado(Historico *cabeca, ComparadorHistorico comparar, bool decrescente) {
    for (; cabeca != NULL && cabeca->prox != NULL; cabeca = cabeca->prox) {
        if (comparar(cabeca, cabeca->prox, decrescente) > 0) {
            return false;
        }
    }
    return true;
}


/* =============================================================================
 *  3. RF11 - RELATORIO ORDENADO
 * ========================================================================== */

 /* Aloca um no que aponta para 'p' e para 'prox'. */
Historico *criar_no(Pedido_entrega *p, Historico *prox) {
    Historico *no = (Historico *) malloc(sizeof(Historico));
    verificar_alocacao(no);
    no->dados_pedidos = p;
    no->prox = prox;
    return no;
}

 /* Anexa um novo no ao final de uma lista mantida por (cabeca, cauda). O(1). */
void anexar_no_final(Historico **cabeca, Historico **cauda, Pedido_entrega *p) {
    Historico *no = criar_no(p, NULL);
    if (*cauda == NULL) {
        *cabeca = no;
    } else {
        (*cauda)->prox = no;
    }
    *cauda = no;
}

Historico *copiar_historico(const Historico *original) {
    Historico *copia = NULL;
    Historico *cauda = NULL;

    for (const Historico *atual = original; atual != NULL; atual = atual->prox) {
        if (atual->dados_pedidos != NULL) {
            anexar_no_final(&copia, &cauda, duplicar_pedido(atual->dados_pedidos));
        }
    }
    return copia;
}

Pedido_entrega *duplicar_pedido(const Pedido_entrega *original) {
    if (original == NULL) {
        return NULL;
    }
    Pedido_entrega *copia = (Pedido_entrega *) malloc(sizeof(Pedido_entrega));
    verificar_alocacao(copia);
    *copia = *original;
    return copia;
}

Historico *ordenar_historico_merge_sort(Historico *historico_original, ComparadorHistorico comparar,
                                        bool decrescente) {
    return merge_sort_lista(copiar_historico(historico_original), comparar, decrescente, NULL);
}

Historico *ordenar_historico_insertion_sort(Historico *historico_original, ComparadorHistorico comparar,
                                            bool decrescente) {
    return insertion_sort_lista(copiar_historico(historico_original), comparar, decrescente, NULL);
}

void gerar_relatorio_ordenado(Historico *historico, ComparadorHistorico comparar, bool decrescente) {
    if (historico == NULL) {
        printf("Nao ha pedidos registrados no historico de despacho.\n");
        return;
    }

    Historico *copia = ordenar_historico_merge_sort(historico, comparar, decrescente);

    printf("==============================================================\n");
    printf(" RF11 - Relatorio de pedidos despachados\n");
    printf(" Criterio: %s | Ordem: %s | Algoritmo: Merge Sort\n",
           nome_criterio(comparar),
           decrescente ? "decrescente" : "crescente");
    printf("==============================================================\n\n");

    int total = 0;
    for (Historico *no = copia; no != NULL; no = no->prox) {
        imprimir_historico(no);
        printf("\n");
        total++;
    }
    printf("Total de pedidos no relatorio: %d\n", total);

    liberar_historico(copia);
}


/* =============================================================================
 *  4. RF12 - COMPARACAO DE ALGORITMOS
 * ========================================================================== */

#define SEMENTE_BENCHMARK 42u
#define NUM_VOLUMES 3

typedef struct resultado_bench {
    double tempo_ms;            /* media por execucao */
    EstatisticasOrdenacao est;  /* contagens de uma execucao */
    Historico *ordenada;        /* saida da execucao instrumentada (o chamador libera) */
} ResultadoBench;

/* Gera uma lista de n pedidos aleatorios; ordem_chegada = 0..n-1 serve de identificador unico. */
static Historico *gerar_historico_aleatorio(int n, Gerador *g) {
    Historico *cabeca = NULL;
    Pedido_entrega p;
    for (int i = 0; i < n; i++) {
        p = gerador_pedido(g, gerador_intervalo(g, 1, 1000));
        p.ordem_chegada = (unsigned long)i;
        cabeca = registrar_pedido_processado(cabeca, duplicar_pedido(&p));
    }
    return cabeca;
}

/* Mede um algoritmo sobre copias de 'fonte'.
   1) uma execucao COM contadores (contagens sao deterministicas);
   2) 'repeticoes' execucoes SEM contadores, cronometrando so a ordenacao
      (copia e liberacao ficam fora do clock). */
static ResultadoBench medir(FuncaoOrdenacao algoritmo, Historico *fonte, ComparadorHistorico comparar,
                            bool decrescente, int repeticoes) {
    ResultadoBench r = { 0.0, { 0, 0 }, NULL };

    r.ordenada = algoritmo(copiar_historico(fonte), comparar, decrescente, &r.est);
    Historico *copia;
    clock_t inicio;

    clock_t total = 0;
    for (int i = 0; i < repeticoes; i++) {
        copia = copiar_historico(fonte);

        inicio = clock();
        copia = algoritmo(copia, comparar, decrescente, NULL);
        total += clock() - inicio;

        liberar_historico(copia);
    }
    r.tempo_ms = 1000.0 * ((double)total / CLOCKS_PER_SEC) / repeticoes;
    return r;
}

/* Duas listas sao a mesma permutacao se o identificador (ordem_chegada) coincide posicao a posicao.
   Como ambos os algoritmos sao estaveis, o resultado deve ser identico. */
static bool listas_identicas(const Historico *a, const Historico *b) {
    while (a != NULL && b != NULL) {
        if (a->dados_pedidos->ordem_chegada != b->dados_pedidos->ordem_chegada) {
            return false;
        }
        a = a->prox;
        b = b->prox;
    }
    return a == NULL && b == NULL;
}

static void imprimir_linha_benchmark(const char *nome, const ResultadoBench *r) {
    printf("  %-14s | %14.4f | %14ld | %14ld\n", nome, r->tempo_ms, r->est.comparacoes, r->est.movimentacoes);
}

void comparar_algoritmos(ComparadorHistorico comparar, bool decrescente) {
    /* Repeticoes altas nos volumes pequenos: clock() tem resolucao baixa e uma unica
       ordenacao de 100 elementos pode medir 0 ms. */
    static const int volumes[NUM_VOLUMES]    = {  100, 1000, 10000 };
    static const int repeticoes[NUM_VOLUMES] = { 1000,  100,    10 };
    Historico *fonte;
    ResultadoBench merge;
    ResultadoBench insercao;
    bool correto;

    Gerador gerador;
    gerador_semear(&gerador, SEMENTE_BENCHMARK);

    printf("==============================================================\n");
    printf(" RF12 - Comparacao de algoritmos de ordenacao\n");
    printf(" Criterio: %s | Ordem: %s\n", nome_criterio(comparar), decrescente ? "decrescente" : "crescente");
    printf(" Tempo: so a ordenacao (copia e free ficam fora da medicao)\n");
    printf(" Movimentacoes: nos religados (lista encadeada nao faz trocas de valores)\n");
    printf("==============================================================\n\n");

    for (int v = 0; v < NUM_VOLUMES; v++) {
        fonte = gerar_historico_aleatorio(volumes[v], &gerador);

        printf("N = %d  (media de %d execucoes)\n", volumes[v], repeticoes[v]);
        printf("  %-14s | %14s | %14s | %14s\n", "Algoritmo", "Tempo (ms)", "Comparacoes", "Movimentacoes");
        printf("  ---------------|----------------|----------------|----------------\n");

        merge    = medir(merge_sort_lista,     fonte, comparar, decrescente, repeticoes[v]);
        insercao = medir(insertion_sort_lista, fonte, comparar, decrescente, repeticoes[v]);

        imprimir_linha_benchmark("Merge Sort", &merge);
        imprimir_linha_benchmark("Insertion Sort", &insercao);

        correto = historico_esta_ordenado(merge.ordenada, comparar, decrescente)
                    && historico_esta_ordenado(insercao.ordenada, comparar, decrescente)
                    && listas_identicas(merge.ordenada, insercao.ordenada);
        printf("  Verificacao (ordenado e identico nos dois): %s\n\n", correto ? "OK" : "FALHOU");

        liberar_historico(merge.ordenada);
        liberar_historico(insercao.ordenada);
        liberar_historico(fonte);
    }
}


/* =============================================================================
 *  5. RF13 - CARGA INICIAL AUTOMATIZADA
 * ========================================================================== */

/* Volumes por chamada. Ajuste para mais/menos estresse. */
#define CARGA_NUM_PONTOS       300
#define CARGA_NUM_PENDENTES    2000
#define CARGA_NUM_DESPACHADOS  1000

/* Faixa ampla de IDs para reduzir colisoes; cada sorteio repetido e descartado. */
#define CARGA_RANGE_ID_PONTOS      1000000
#define CARGA_TENTATIVAS_POR_PONTO 20

/* Estado do modulo: semeado uma unica vez, entao chamadas seguintes geram dados novos. */
static Gerador gerador_carga;
static bool gerador_carga_iniciado = false;
static uint32_t contador_codigos = 0;
static unsigned long proxima_ordem_despachados = 0;

static void garantir_gerador_carga(void) {
    if (!gerador_carga_iniciado) {
        gerador_semear(&gerador_carga, (uint64_t)time(NULL));
        contador_codigos = gerador_proximo(&gerador_carga);
        gerador_carga_iniciado = true;
    }
}

/* Codigo de rastreio unico: multiplicar por um numero impar e uma bijecao modulo 2^30,
   entao o contador gera ate ~1 bilhao de codigos distintos com aparencia aleatoria.
   Valida unicidade contra pedidos pendentes (heap) e despachados (historico), exatamente como dados reais. */
static int proximo_codigo_rastreio(Sistema *s) {
    int cod;
    do {
        contador_codigos++;
        cod = 1 + (int)((contador_codigos * 2654435761u) & 0x3FFFFFFFu);
    } while (heap_existe_codigo(s->pedidos_de_entrega_pendentes, cod) ||
             consultar_pedido_historico(s->pedidos_de_entrega_despachados, cod, 0) != NULL);
    return cod;
}

/* Cadastra ate 'max' pontos novos na arvore; guarda os IDs em ids[]. Retorna quantos entraram. */
static int carregar_pontos(Sistema *s, int ids[], int max) {
    int inseridos = 0;
    int tentativas = 0;

    while (inseridos < max && tentativas < max * CARGA_TENTATIVAS_POR_PONTO) {
        tentativas++;
        int id = gerador_intervalo(&gerador_carga, 1, CARGA_RANGE_ID_PONTOS);
        if (buscar_ponto(s->arvore_pontos_de_entrega, id) != NULL) {
            continue;  /* cadastrar_ponto recusaria o duplicado */
        }

        char nome[TAM_NOME_LOCAL];
        snprintf(nome, sizeof nome, "Ponto_%06d", id);

        /* Coordenadas dentro de uma caixa que cobre a Bahia. */
        double latitude  = gerador_real(&gerador_carga, -18.0, -8.5);
        double longitude = gerador_real(&gerador_carga, -46.5, -37.5);

        s->arvore_pontos_de_entrega = cadastrar_ponto(s->arvore_pontos_de_entrega, id, nome, latitude, longitude);
        ids[inseridos++] = id;
    }
    return inseridos;
}

static int carregar_pendentes(Sistema *s, const int ids[], int num_ids, int quantidade) {
    int inseridos = 0;
    Pedido_entrega p;
    for (int i = 0; i < quantidade; i++) {
        p = gerador_pedido(&gerador_carga, ids[gerador_intervalo(&gerador_carga, 0, num_ids - 1)]);
        p.cod_rastreio = proximo_codigo_rastreio(s);
        if (!heap_insere(s->pedidos_de_entrega_pendentes, p)) {  /* heap_insere define ordem_chegada */
            break;
        }
        inseridos++;
    }
    return inseridos;
}

static int carregar_despachados(Sistema *s, const int ids[], int num_ids, int quantidade) {
    Pedido_entrega p;

    for (int i = 0; i < quantidade; i++) {
        p = gerador_pedido(&gerador_carga, ids[gerador_intervalo(&gerador_carga, 0, num_ids - 1)]);
        p.cod_rastreio = proximo_codigo_rastreio(s);
        if (s->pedidos_de_entrega_pendentes != NULL) {
            p.ordem_chegada = s->pedidos_de_entrega_pendentes->proximo_ordem++;
        } else {
            p.ordem_chegada = proxima_ordem_despachados++;
        }
        s->pedidos_de_entrega_despachados =
            registrar_pedido_processado(s->pedidos_de_entrega_despachados, duplicar_pedido(&p));
    }
    return quantidade;
}

void carga_inicial_do_programa(Sistema *s) {
    if (s == NULL) {
        printf("Erro: sistema nao inicializado.\n");
        return;
    }
    garantir_gerador_carga();

    int ids[CARGA_NUM_PONTOS];
    int num_ids = carregar_pontos(s, ids, CARGA_NUM_PONTOS);
    int pendentes = 0;
    int despachados = 0;

    if (num_ids > 0) {
        if (s->pedidos_de_entrega_pendentes != NULL) {
            pendentes = carregar_pendentes(s, ids, num_ids, CARGA_NUM_PENDENTES);
        }
        despachados = carregar_despachados(s, ids, num_ids, CARGA_NUM_DESPACHADOS);
    }

    printf("Carga inicial concluida (modo incremental):\n");
    printf("  + Pontos de entrega (arvore):      %d\n", num_ids);
    printf("  + Pedidos pendentes (heap):        %d\n", pendentes);
    printf("  + Pedidos despachados (historico): %d\n", despachados);
    if (s->pedidos_de_entrega_pendentes == NULL) {
        printf("  Aviso: heap nao inicializada, pedidos pendentes nao foram gerados.\n");
    } else {
        printf("  Total atual de pedidos pendentes:  %d\n", s->pedidos_de_entrega_pendentes->tamanho);
    }
}
