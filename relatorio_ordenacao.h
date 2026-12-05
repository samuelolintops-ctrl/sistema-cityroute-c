#ifndef RELATORIO_ORDENACAO_H_INCLUDED
#define RELATORIO_ORDENACAO_H_INCLUDED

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

#include <stdbool.h>
#include "modelos.h"

/* Limites seguros para a carga inicial variavel. */
#define CARGA_MAX_PONTOS      10000
#define CARGA_MAX_PENDENTES   10000
#define CARGA_MAX_DESPACHADOS 10000

/*
 * Contadores opcionais de uma ordenacao (RF-14).
 * - comparacoes: chamadas ao comparador.
 * - movimentacoes: nos religados na lista resultante.
 */
typedef struct estatisticas_ordenacao {
    long comparacoes;
    long movimentacoes;
} EstatisticasOrdenacao;

/* Assinatura comum dos algoritmos para o benchmark trata-los de forma generica. */
typedef Historico *(*FuncaoOrdenacao)(Historico *, ComparadorHistorico, bool, EstatisticasOrdenacao *);

/* Resultado consolidado da medicao de um algoritmo no benchmark (RF-14). */
typedef struct resultado_bench {
    double tempo_ms;
    EstatisticasOrdenacao est;
    Historico *ordenada;
} ResultadoBench;


/* =============================================================================
 *  1. COMPARADORES E CONTADORES AUXILIARES
 * ========================================================================== */

/*
- Funcao: comparar_por_cod_rastreio
- Complexidade Temporal: O(1) pior caso
- Compara dois nos do historico pelo codigo de rastreio, invertendo o sinal se decrescente = true.
*/
int comparar_por_cod_rastreio(Historico *a, Historico *b, bool decrescente);

/*
- Funcao: comparar_por_valor
- Complexidade Temporal: O(1) pior caso
- Compara dois nos do historico pelo valor do pedido, invertendo o sinal se decrescente = true.
*/
int comparar_por_valor(Historico *a, Historico *b, bool decrescente);

/*
- Funcao: nome_criterio
- Complexidade Temporal: O(1) pior caso
- Retorna o nome legivel do comparador ("cod_rastreio", "valor") ou "desconhecido".
*/
char *nome_criterio(ComparadorHistorico comparar);

/*
- Funcao: contar_comparacao
- Complexidade Temporal: O(1) pior caso
- Funcao auxiliar interna: incrementa o contador de comparacoes quando a instrumentacao esta ativa.
*/
void contar_comparacao(EstatisticasOrdenacao *est);

/*
- Funcao: contar_movimentacao
- Complexidade Temporal: O(1) pior caso
- Funcao auxiliar interna: incrementa o contador de movimentacoes quando a instrumentacao esta ativa.
*/
void contar_movimentacao(EstatisticasOrdenacao *est);


/* =============================================================================
 *  2. ALGORITMOS DE ORDENACAO E VERIFICACAO (MERGE SORT E INSERTION SORT)
 * ========================================================================== */

/*
- Funcao: dividir_lista
- Complexidade Temporal: O(n) pior caso
- Funcao auxiliar interna do Merge Sort: divide a lista ao meio usando ponteiros lento e rapido.
*/
Historico *dividir_lista(Historico *inicio);

/*
- Funcao: intercalar
- Complexidade Temporal: O(n) pior caso
- Funcao auxiliar interna do Merge Sort: intercala duas listas ordenadas de forma estavel.
*/
Historico *intercalar(Historico *esq, Historico *dir, ComparadorHistorico comparar,
                      bool decrescente, EstatisticasOrdenacao *est);

/*
- Funcao: merge_sort_lista
- Complexidade Temporal: O(n log n) pior caso (espaco extra O(log n) de pilha)
- Ordena a lista recebida in-place de forma estavel (religando nos) e retorna a nova cabeca.
*/
Historico *merge_sort_lista(Historico *inicio, ComparadorHistorico comparar, bool decrescente,
                            EstatisticasOrdenacao *est);

/*
- Funcao: insertion_sort_lista
- Complexidade Temporal: O(n^2) medio e pior caso / O(n) melhor caso (espaco extra O(1))
- Ordena a lista recebida in-place de forma estavel (religando nos) e retorna a nova cabeca.
*/
Historico *insertion_sort_lista(Historico *inicio, ComparadorHistorico comparar, bool decrescente,
                                EstatisticasOrdenacao *est);

/*
- Funcao: historico_esta_ordenado
- Complexidade Temporal: O(n) pior caso
- Retorna true se a lista respeita o comparador e o sentido informados.
*/
bool historico_esta_ordenado(Historico *cabeca, ComparadorHistorico comparar, bool decrescente);

/*
- Funcao: listas_identicas
- Complexidade Temporal: O(n) pior caso
- Funcao auxiliar interna: verifica se duas listas possuem exatamente a mesma sequencia de ordem_chegada.
*/
bool listas_identicas(Historico *a, Historico *b);


/* =============================================================================
 *  3. COPIA DO HISTORICO E RELATORIO ORDENADO (RF-13)
 * ========================================================================== */

/*
- Funcao: criar_no
- Complexidade Temporal: O(1) pior caso
- Funcao auxiliar interna: aloca e retorna um novo no de historico contendo o pedido e o ponteiro prox.
*/
Historico *criar_no(Pedido_entrega *p, Historico *prox);

/*
- Funcao: anexar_no_final
- Complexidade Temporal: O(1) pior caso
- Funcao auxiliar interna: anexa um novo no ao final da lista mantida por (cabeca, cauda).
*/
void anexar_no_final(Historico **cabeca, Historico **cauda, Pedido_entrega *p);

/*
- Funcao: duplicar_pedido
- Complexidade Temporal: O(1) pior caso
- Funcao auxiliar interna: aloca memoria e retorna uma copia independente do pedido original.
*/
Pedido_entrega *duplicar_pedido(Pedido_entrega *original);

/*
- Funcao: copiar_historico
- Complexidade Temporal: O(n) pior caso
- Retorna uma copia profunda de todo o historico original, duplicando cada no e seus pedidos.
*/
Historico *copiar_historico(Historico *original);

/*
- Funcao: ordenar_historico_merge_sort
- Complexidade Temporal: O(n log n) pior caso (copia O(n) incluida)
- Ordena uma copia do historico com Merge Sort sem alterar o original.
*/
Historico *ordenar_historico_merge_sort(Historico *historico_original, ComparadorHistorico comparar,
                                        bool decrescente);

/*
- Funcao: ordenar_historico_insertion_sort
- Complexidade Temporal: O(n^2) medio e pior caso / O(n) melhor caso
- Ordena uma copia do historico com Insertion Sort sem alterar o original.
*/
Historico *ordenar_historico_insertion_sort(Historico *historico_original, ComparadorHistorico comparar,
                                            bool decrescente);

/*
- Funcao: gerar_relatorio_ordenado
- Complexidade Temporal: O(n log n) para ordenacao + O(n) para indexacao + O(k) por pagina exibida
- Ordena uma copia do historico com Merge Sort, exibe o relatorio paginado e libera a copia.
*/
void gerar_relatorio_ordenado(Historico *historico, ComparadorHistorico comparar, bool decrescente);


/* =============================================================================
 *  4. COMPARACAO DE ALGORITMOS / BENCHMARK (RF-14)
 * ========================================================================== */

/*
- Funcao: gerar_historico_teste
- Complexidade Temporal: O(n) pior caso
- Funcao auxiliar interna: gera uma lista de n pedidos com rand() para o benchmark de ordenacao.
*/
Historico *gerar_historico_teste(int n);

/*
- Funcao: medir
- Complexidade Temporal: O(r * T(n)) (onde r e repeticoes e T(n) e o custo do algoritmo avaliado)
- Funcao auxiliar interna: mede tempo medio e contagens de um algoritmo sobre copias de 'fonte'.
*/
ResultadoBench medir(FuncaoOrdenacao algoritmo, Historico *fonte, ComparadorHistorico comparar,
                     bool decrescente, int repeticoes);

/*
- Funcao: imprimir_linha_benchmark
- Complexidade Temporal: O(1) pior caso
- Funcao auxiliar interna: imprime uma linha formatada com os resultados de benchmark de um algoritmo.
*/
void imprimir_linha_benchmark(char *nome, ResultadoBench *r);

/*
- Funcao: comparar_algoritmos
- Complexidade Temporal: O(n^2) pior caso (dominada pelo Insertion Sort em N = 10.000)
- Executa Merge Sort e Insertion Sort com N = 100, 1.000 e 10.000 e imprime tempo medio, comparacoes e movimentacoes.
*/
void comparar_algoritmos(ComparadorHistorico comparar, bool decrescente);


/* =============================================================================
 *  5. CARGA INICIAL AUTOMATIZADA / VARIAVEL (RF-15)
 * ========================================================================== */

/*
- Funcao: criar_pedido_carga
- Complexidade Temporal: O(1) pior caso
- Funcao auxiliar interna: monta um Pedido_entrega com dados deterministicos para a carga inicial.
*/
Pedido_entrega criar_pedido_carga(int cod_rastreio, int id_destino, int indice);

/*
- Funcao: carregar_pontos
- Complexidade Temporal: O(P log P) pior caso (em arvore AVL)
- Funcao auxiliar interna: cadastra P pontos novos sequenciais na arvore e guarda seus IDs em ids[].
*/
int carregar_pontos(Sistema *s, int ids[], int max);

/*
- Funcao: carregar_pendentes
- Complexidade Temporal: O(M log M) pior caso
- Funcao auxiliar interna: gera e insere M pedidos pendentes na heap com codigos sequenciais unicos.
*/
int carregar_pendentes(Sistema *s, int ids[], int num_ids, int quantidade, int *prox_cod);

/*
- Funcao: carregar_despachados
- Complexidade Temporal: O(D + H) pior caso (H apenas se heap for nula)
- Funcao auxiliar interna: gera e registra D pedidos despachados no historico com codigos unicos.
*/
int carregar_despachados(Sistema *s, int ids[], int num_ids, int quantidade, int *prox_cod);

/*
- Funcao: carga_inicial_personalizada
- Complexidade Temporal: O(P log P + M log M + D + H) pior caso
- Popula o sistema de forma incremental com as quantidades informadas de pontos, pendentes e despachados.
*/
void carga_inicial_personalizada(Sistema *s, int qtd_pontos, int qtd_pendentes, int qtd_despachados);

/*
- Funcao: carga_inicial_do_programa
- Complexidade Temporal: O(P log P + M log M + D + H) pior caso
- Executa a carga inicial automatizada com os volumes padrao do sistema.
*/
void carga_inicial_do_programa(Sistema *s);

#endif // RELATORIO_ORDENACAO_H_INCLUDED
