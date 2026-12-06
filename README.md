# CityRoute C — Sistema de Logística Urbana e Gerenciamento de Pedidos

Projeto desenvolvido em C (C11) para a disciplina de **Estrutura de Dados I** (Ciência da Computação — UESC).  
O sistema simula uma central de distribuição urbana via terminal, oferecendo gerenciamento de pontos de entrega, fila de despacho por prioridade, histórico de operações com rastreabilidade de despachante, controle de acesso por perfis de usuário, listagens paginadas, persistência automática em disco e análise comparativa de algoritmos de ordenação.

> Para documentação completa com fluxogramas detalhados e guia de mensagens de erro, consulte também o [MANUAL_DO_SISTEMA.pdf](MANUAL_DO_SISTEMA.pdf).

---

## Estruturas de Dados e Algoritmos

* **Árvore Binária de Busca Balanceada — BST / AVL (`bst.c`, `bst.h`):** cadastro, busca, remoção (com bloqueio caso existam pedidos pendentes para o destino), rebalanceamento automático por rotações simples e duplas ($O(\log n)$ no pior caso) e listagem *in-order* paginada dos Pontos de Entrega.
* **Heap Binário — Min-Heap Dinâmico (`heap.c`, `heap.h`):** gerenciamento da Fila de Prioridade de pedidos pendentes (`1 = Expressa`, `2 = VIP`, `3 = Convencional`), com critério de desempate FIFO por contador incremental (`ordem_chegada`) preservado entre execuções e redimensionamento automático do vetor.
* **Lista Encadeada Simples (`registros.c`, `registros.h`):** armazenamento em memória do Histórico de Pedidos Despachados (mais recentes primeiro), com registro do despachante responsável por cada operação e busca por código de rastreio.
* **Vetor Dinâmico de Usuários (`usuarios.c`, `usuarios.h`):** tabela dinâmica (`TabelaUsuarios`) para autenticação e controle de acesso por perfis, com validação de unicidade de login e travas de segurança para remoção de contas.
* **Algoritmos de Ordenação e Benchmark (`relatorio_ordenacao.c`, `relatorio_ordenacao.h`):** implementação de **Merge Sort** $O(n \log n)$ e **Insertion Sort** $O(n^2)$ diretamente sobre listas encadeadas, usados na geração de relatórios ordenados (cópia profunda do histórico via Merge Sort) e no comparativo de desempenho para $N = 100$, $1.000$ e $10.000$ elementos (tempo médio, comparações, movimentações de nós e verificação de consistência).

---

## Arquitetura de Módulos e Persistência

O projeto é composto por 18 arquivos-fonte em C (9 `.c` e 9 `.h`):

* `main.c` — ponto de entrada e laço principal de sessões (inicialização, cadastro inicial do administrador, login e encerramento).
* `sistema.c` / `sistema.h` — ciclo de vida da aplicação, sincronização da sequência FIFO, carregamento/salvamento das bases e liberação integral de memória.
* `menu.c` / `menu.h` — interface interativa de terminal, autenticação e submenus adaptados ao perfil logado.
* `bst.c` / `bst.h` — árvore BST/AVL de pontos de entrega e sua persistência.
* `heap.c` / `heap.h` — fila de prioridade (Min-Heap) de pedidos pendentes e sua persistência.
* `registros.c` / `registros.h` — histórico de despachos, filtragem por despachante e exportação.
* `relatorio_ordenacao.c` / `relatorio_ordenacao.h` — relatório ordenado, benchmark e carga inicial variável.
* `usuarios.c` / `usuarios.h` — gerenciamento de contas, perfis e autenticação.
* `util.c` / `util.h` — validação de entradas, padronização de strings, limpeza de tela e paginação interativa.
* `modelos.h` — definição centralizada de structs, enums e constantes.

### Persistência em Disco

Ao encerrar o programa pela opção **`0` (Sair do Sistema)**, todas as estruturas são gravadas automaticamente no diretório atual e recarregadas na próxima execução:

| Arquivo | Conteúdo |
| :--- | :--- |
| `pontos.bin` | Pontos de entrega da árvore BST/AVL (gravados em pré-ordem) |
| `pedidos.bin` | Contador FIFO (`proximo_ordem`) e pedidos pendentes da fila Min-Heap |
| `historico.bin` | Pedidos já despachados e respectivos despachantes (recarregamento automático) |
| `historico.txt` | Exportação legível do histórico em CSV separado por `;` (`cod_rastreio;prioridade;ordem_chegada;peso_pacote;id_destino;valor;despachante`) |
| `usuarios.bin` | Contas de usuários e seus perfis de acesso |

> Arquivos ausentes na primeira execução iniciam as estruturas vazias sem erro.

---

## Perfis de Acesso

| Funcionalidade | Administrador | Despachante | Analista |
| :--- | :---: | :---: | :---: |
| Pontos de Entrega — Inserir, Excluir e Liberar Todos | Sim | Não | Não |
| Pontos de Entrega — Buscar e Listar | Sim | Consulta | Consulta |
| Pedidos — Inserir Novo Pedido e Liberar Todos | Sim | Não | Não |
| Pedidos — Despachar, Consultar Próximo e Visualizar Fila | Sim | Sim | Não |
| Histórico — Listar e Consultar por Rastreio | Todos | Apenas próprios | Todos |
| Relatórios — Relatório Ordenado e Comparar Algoritmos | Sim | Não | Sim |
| Relatórios — Carga Inicial Variável | Sim | Não | Não |
| Gerenciamento de Usuários | Sim | Não | Não |
| Alterar Minha Senha, Logout e Sair do Sistema | Sim | Sim | Sim |

---

## Breve Manual de Uso

### 1. Pré-requisitos e Compilação

É necessário um compilador **GCC com suporte a C11** (Linux: `gcc`; Windows: MinGW-w64/MSYS2) e terminal com largura recomendada de pelo menos 84 colunas.

No diretório do projeto, compile e execute:

**Linux / macOS:**
```bash
gcc -Wall -Wextra -std=c11 main.c menu.c sistema.c usuarios.c bst.c heap.c registros.c relatorio_ordenacao.c util.c -o cityroute
./cityroute
```

**Windows (Prompt de Comando / PowerShell com MinGW):**
```powershell
gcc -Wall -Wextra -std=c11 main.c menu.c sistema.c usuarios.c bst.c heap.c registros.c relatorio_ordenacao.c util.c -o cityroute.exe
.\cityroute.exe
```

### 2. Primeiro Acesso e Autenticação

1. **Cadastro Inicial do Administrador:** se ainda não existir nenhum usuário com perfil `ADMINISTRADOR` em `usuarios.bin`, o sistema abrirá automaticamente a tela de configuração inicial solicitando **Nome completo**, **Login** único e **Senha** (com confirmação), salvando `usuarios.bin` imediatamente.
2. **Tela de Login:** escolha `1. Entrar no Sistema` e informe login e senha (ou `0. Sair do Sistema` para encerrar).
3. **Troca de Conta (Logout):** no menu principal, a opção **Trocar de Usuario (Logout)** retorna à tela de login mantendo os dados atuais em memória.

### 3. Regras Gerais de Navegação e Entrada

* **Opção `0`:** sempre retorna ao menu anterior ou encerra o sistema (no menu principal ou na tela de login).
* **Paginação interativa:** todas as listagens tabulares exibem **20 registros por página**, com os comandos `1` (Próxima página), `2` (Página anterior), `3` (Selecionar página) e `0` (Voltar).
* **Formatação e validações:**
  * Números decimais (latitude, longitude, peso e valor) devem usar **ponto (`.`)** como separador decimal.
  * Campos de texto não aceitam entrada vazia ou apenas espaços.
  * Nomes de locais e de usuários são padronizados automaticamente em **Title Case**.
  * Logins são armazenados em **minúsculas** (busca *case-insensitive*); senhas diferenciam maiúsculas e minúsculas (*case-sensitive*).
* **Encerramento seguro:** finalize sempre pela opção **`0` (Sair do Sistema)** para persistir os arquivos em disco e liberar toda a memória alocada. Encerrar abruptamente com `Ctrl+C` descarta alterações não salvas da sessão.

### 4. Fluxos Operacionais

* **Pontos de Entrega:**
  * *Inserir Novo Ponto (ADM):* informe ID único (`>= 1`), nome do local (até 80 caracteres), latitude (`-90` a `90`) e longitude (`-180` a `180`).
  * *Buscar / Listar:* consulta por ID ou exibição paginada em ordem crescente de ID.
  * *Excluir / Liberar Todos (ADM):* a exclusão de um ponto é bloqueada se houver pedidos pendentes para aquele destino; liberar todos exige a fila de pedidos vazia e confirmação.

* **Pedidos e Fila de Despacho:**
  * *Inserir Novo Pedido (ADM):* exige ponto de destino já cadastrado na árvore, código de rastreio único (ausente na fila e no histórico), prioridade (`1-Expressa`, `2-VIP`, `3-Convencional`), peso (`0.01` a `10000` kg) e valor (`> 0.00` até `1000000`).
  * *Despachar Pedido Prioritário (ADM / Despachante):* remove automaticamente o topo do Min-Heap (maior prioridade e menor ordem de chegada), associa o usuário logado como despachante responsável e grava o pedido no histórico.
  * *Consultar Próximo / Visualizar Fila:* inspeciona o topo sem remover ou exibe a fila paginada destacando a posição 1 (`[PROX]`).
  * *Liberar Todos os Pedidos (ADM):* esvazia a fila mediante confirmação, preservando o contador FIFO (`proximo_ordem`) sem enviar os itens ao histórico.

* **Histórico de Pedidos:**
  * *Listar Pedidos do Histórico* e *Consultar por Código de Rastreio*: exibem os pedidos já despachados junto ao despachante responsável. Administradores e Analistas visualizam todo o histórico; Despachantes visualizam e consultam apenas os pedidos despachados por eles próprios.

* **Relatórios, Benchmark e Carga Inicial:**
  * *Relatório Ordenado (ADM / Analista):* escolhe o critério (`Código de rastreio` ou `Valor do pedido`) e o sentido (`Crescente` ou `Decrescente`). Ordena uma cópia profunda do histórico com **Merge Sort** sem alterar o histórico original e exibe o resultado paginado.
  * *Comparar Algoritmos (ADM / Analista):* executa **Merge Sort** e **Insertion Sort** sobre listas sintéticas geradas com semente fixa (`42`) para `N = 100` (1.000×), `N = 1.000` (100×) e `N = 10.000` (10×), imprimindo tempo médio (ms), comparações, movimentações e status de verificação.
  * *Carga Inicial Variável (ADM):* popula o sistema de forma **incremental** (sem duplicar IDs ou códigos de rastreio) usando presets — **Pequena** (20 pontos, 50 pendentes, 50 despachados), **Média** (100 / 500 / 500), **Grande** (300 / 2.000 / 1.000) — ou **Personalizada** (`0` a `10.000` por item; se novos pontos = `0`, reaproveita os pontos já cadastrados).

* **Gerenciamento de Usuários e Senha:**
  * *Gerenciamento de Usuários (ADM):* cadastrar novos usuários (`1-Administrador`, `2-Despachante`, `3-Analista`), listar usuários paginados (sem expor senhas), alterar senha de qualquer usuário e remover usuários (bloqueia a auto-remoção e a exclusão do último Administrador).
  * *Alterar Minha Senha (Todos os perfis):* disponível no menu principal mediante validação da senha atual e confirmação da nova senha.

---

## Autores

* **Discentes:** Rodrigo Freitas, Samuel Olinto, Thaissa Sampaio e Vinicius Lopes
* **Curso:** Ciência da Computação — Universidade Estadual de Santa Cruz (UESC)
