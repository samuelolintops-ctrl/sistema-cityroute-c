#ifndef RELATORIO_ORDENACAO_H_INCLUDED
#define RELATORIO_ORDENACAO_H_INCLUDED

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

#include <stdbool.h>
#include <stdint.h>
#include "modelos.h"


/* =============================================================================
 *  1. GERADOR PSEUDOALEATORIO
 * ---------------------------------------------------------------------------
 *  Gerador proprio (SplitMix64). Evita rand(): no Windows RAND_MAX = 32767, o que
 *  prejudica sorteios em faixas grandes, e rand() fica no estado global do programa.
 * ========================================================================== */

/* Maior codigo de rastreio sorteado por gerador_pedido (faixa curta de proposito:
   com N = 10.000 surgem codigos repetidos, o que exercita a estabilidade das ordenacoes). */
#define GERADOR_MAX_COD_RASTREIO 100000

typedef struct gerador {
    uint64_t estado;
} Gerador;

/*
 * Funcao: gerador_semear
 * Complexidade Temporal: O(1) pior caso
 * Inicializa o gerador. A mesma semente sempre produz a mesma sequencia.
 */
void gerador_semear(Gerador *g, uint64_t semente);

/*
 * Funcao: gerador_proximo
 * Complexidade Temporal: O(1) pior caso
 * Retorna o proximo numero pseudoaleatorio de 32 bits.
 */
uint32_t gerador_proximo(Gerador *g);

/*
 * Funcao: gerador_intervalo
 * Complexidade Temporal: O(1) pior caso
 * Retorna um inteiro em [min, max] (ambos inclusos). Requer min <= max.
 */
int gerador_intervalo(Gerador *g, int min, int max);

/*
 * Funcao: gerador_real
 * Complexidade Temporal: O(1) pior caso
 * Retorna um real em [min, max).
 */
double gerador_real(Gerador *g, double min, double max);

/*
 * Funcao: gerador_pedido
 * Complexidade Temporal: O(1) pior caso
 * Monta um Pedido_entrega aleatorio para o destino informado.
 * ordem_chegada sai zerada: quem insere decide (a heap sobrescreve).
 */
Pedido_entrega gerador_pedido(Gerador *g, int id_destino);


/* =============================================================================
 *  2. ORDENACAO DE LISTAS
 * ========================================================================== */

/*
 * Contadores opcionais de uma ordenacao (RF12).
 * - comparacoes: chamadas ao comparador.
 * - movimentacoes: nos religados na lista resultante. Em lista encadeada nao ha
 *   "troca" de valores; cada no reposicionado conta como uma movimentacao.
 */
typedef struct estatisticas_ordenacao {
    long comparacoes;
    long movimentacoes;
} EstatisticasOrdenacao;

/* Assinatura comum dos algoritmos, para o benchmark trata-los de forma generica.
   Passar NULL em 'est' desliga a contagem (usado nas medicoes de tempo). */
typedef Historico *(*FuncaoOrdenacao)(Historico *, ComparadorHistorico, bool, EstatisticasOrdenacao *);

/*
 * Funcao: comparar_por_cod_rastreio / comparar_por_valor
 * Complexidade Temporal: O(1) pior caso
 * Comparadores (ComparadorHistorico): retornam <0, 0 ou >0 conforme 'a' deva
 * vir antes, empatar ou vir depois de 'b'. Com decrescente = true o sentido se inverte.
 */
int comparar_por_cod_rastreio(Historico *a, Historico *b, bool decrescente);
int comparar_por_valor(Historico *a, Historico *b, bool decrescente);

/*
 * Funcao: nome_criterio
 * Complexidade Temporal: O(1) pior caso
 * Nome legivel do comparador ("cod_rastreio", "valor"), ou "desconhecido".
 */
const char *nome_criterio(ComparadorHistorico comparar);

/*
 * Funcao: merge_sort_lista
 * Complexidade Temporal: O(n log n) em todos os casos; espaco extra O(log n) de pilha
 * Ordena a lista RECEBIDA (in-place, apenas religando nos). Estavel.
 * Retorna a nova cabeca; o ponteiro passado nao vale mais depois da chamada.
 */
Historico *merge_sort_lista(Historico *inicio, ComparadorHistorico comparar, bool decrescente,
                            EstatisticasOrdenacao *est);

/*
 * Funcao: insertion_sort_lista
 * Complexidade Temporal: O(n^2) medio e pior caso / O(n) melhor caso (entrada ja ordenada); espaco extra O(1)
 * Ordena a lista RECEBIDA (in-place, apenas religando nos). Estavel.
 * Retorna a nova cabeca; o ponteiro passado nao vale mais depois da chamada.
 */
Historico *insertion_sort_lista(Historico *inicio, ComparadorHistorico comparar, bool decrescente,
                                EstatisticasOrdenacao *est);

/*
 * Funcao: historico_esta_ordenado
 * Complexidade Temporal: O(n) pior caso
 * Retorna true se a lista respeita o comparador (usada nas verificacoes do benchmark e dos testes).
 */
bool historico_esta_ordenado(Historico *cabeca, ComparadorHistorico comparar, bool decrescente);


/* =============================================================================
 *  3. RF11 - RELATORIO ORDENADO
 * ========================================================================== */


typedef enum {
    ALGORITMO_MERGE_SORT = 1,
    ALGORITMO_INSERTION_SORT = 2
} AlgoritmoOrdenacao;

/*
- Funcao: criar_no
- Complexidade Temporal: O(1)
- Aloca e retorna um novo no de historico contendo o pedido e o ponteiro para o proximo elemento fornecidos.
 */
Historico *criar_no(Pedido_entrega *p, Historico *prox);

/*
- Funcao: anexar_no_final
- Complexidade Temporal: O(1)
- Cria e anexa um novo no com o pedido ao final da lista encadeada, atualizando a cabeca e a cauda.
 */
void anexar_no_final(Historico **cabeca, Historico **cauda, Pedido_entrega *p);

/*
- Funcao: copiar_historico
- Complexidade Temporal: O(n) pior caso
- Retorna uma copia profunda de todo o historico original, duplicando cada no e seus respectivos dados de pedidos.
 */
Historico *copiar_historico(const Historico *original);

/*
- Funcao: duplicar_pedido
- Complexidade Temporal: O(1)
- Aloca memoria e retorna uma copia independente do pedido de entrega original fornecido.
 */
Pedido_entrega *duplicar_pedido(const Pedido_entrega *original);


/*
 * Funcao: ordenar_historico_merge_sort
 * Complexidade Temporal: O(n log n) em todos os casos (copia O(n) incluida)
 * Ordena uma COPIA do historico; o original permanece intacto.
 * Retorna a copia ordenada (liberar com liberar_historico) ou NULL se o historico estiver vazio.
 */
Historico *ordenar_historico_merge_sort(Historico *historico_original, ComparadorHistorico comparar,
                                        bool decrescente);

/*
 * Funcao: ordenar_historico_insertion_sort
 * Complexidade Temporal: O(n^2) medio e pior caso / O(n) melhor caso
 * Mesmo contrato de ordenar_historico_merge_sort, com insertion sort.
 */
Historico *ordenar_historico_insertion_sort(Historico *historico_original, ComparadorHistorico comparar,
                                            bool decrescente);

/*
 * Funcao: gerar_relatorio_ordenado
 * Complexidade Temporal: a do algoritmo escolhido + O(n) para imprimir
 * Ordena uma copia do historico, imprime o relatorio e libera a copia.
 * O historico original nao e alterado.
 */
void gerar_relatorio_ordenado(Historico *historico, ComparadorHistorico comparar, bool decrescente);


/* =============================================================================
 *  4. RF12 - COMPARACAO DE ALGORITMOS
 * ========================================================================== */

/*
 * Funcao: comparar_algoritmos
 * Complexidade Temporal: dominada por insertion sort, O(n^2), no maior volume (N = 10.000)
 * Executa merge sort e insertion sort sobre copias identicas de dados aleatorios com
 * N = 100, 1.000 e 10.000 e imprime tempo medio (clock de <time.h>), comparacoes e
 * movimentacoes. Semente fixa: resultados reprodutiveis, sem tocar no rand().
 * O tempo e medido sem contadores; as contagens vem de uma execucao instrumentada a parte.
 */
void comparar_algoritmos(ComparadorHistorico comparar, bool decrescente);


/* =============================================================================
 *  5. RF13 - CARGA INICIAL AUTOMATIZADA
 * ========================================================================== */

/*
 * Funcao: carga_inicial_do_programa
 * Complexidade Temporal: O(P log P + (M + D) * (M + D + H)), com P pontos, M pendentes, D despachados e H ja existentes
 * Popula o sistema com pontos de entrega (arvore), pedidos pendentes (heap) e pedidos
 * despachados (historico) aleatorios nas mesmas estruturas e regras dos dados reais.
 * Modo incremental: chamadas repetidas acumulam dados. Todo pedido aponta para um ponto
 * existente na arvore, compartilha a sequencia ordem_chegada e tem codigo de rastreio
 * unico em todo o sistema (heap e historico). Se a heap nao estiver inicializada, os
 * pedidos pendentes sao pulados. Imprime o que foi realmente inserido.
 */
void carga_inicial_do_programa(Sistema *s);

#endif // RELATORIO_ORDENACAO_H_INCLUDED
