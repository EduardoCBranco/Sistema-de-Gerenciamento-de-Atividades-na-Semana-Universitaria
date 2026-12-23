# Sistema de Gerenciamento de Atividades da Semana Universitária

<div align="center">

[ \[Resumo\] ](./README.md) | **[Documentação Técnica]**

</div>

## Sumário

- [Resumo](#resumo)
- [Interação com o Usuário](#interação-com-o-usuário)
- [Organização do Código](#organização-do-código)
- [Arquitetura dos TADs](#arquitetura-dos-tads)
    - [Lista de Inscritos](#lista-de-inscritos)
    - [Fila de Espera](#fila-de-espera)
    - [Histórico](#histórico)
    - [Atividade](#atividade)
    - [Árvore de Atividade](#árvore-de-atividades)
 - [Fluxos dos Sistemas](#fluxos-do-sistema)
 - [Invariantes](#invariantes)
 - [Complexidades](#complexidades)
 - [Tabela de Testes](#tabela-de-testes)
 - [Instruções de Execução](#instruções-de-execução)
 - [Vídeo de Execução](#vídeo-de-execução)

## Resumo

O sistema desenvolvido em C11 tem como objetivo **gerenciar as atividades de uma Semana Universitária**. Sendo assim, ele é responsável por criar atividades, inscrever pessoas nas atividades (sendo que o aluno pode ser alocado na lista de inscritos ou na fila de espera, a depender da quantidade de vagas disponíveis), cancelar pessoas nas atividades (sendo que o aluno pode ser removido da lista de inscritos ou da fila de espera), aumentar a capacidade de atividades, promover alunos entre a fila de espera e a lista de inscritos, buscar atividades, imprimir a lista de inscritos e a fila de espera, imprimir a situação atual da árvore que contém as atividades (imprime o número de nós e a altura), gerenciar e imprimir o histórico e imprimir um relatório que mostra o resumo das atividades. O usuário consegue executar os comandos escrevendo-os em um arquivo, compilando o código e executando o programa com esse arquivo de entrada.

Para poder realizar todas essas operações, o programa apresenta várias estruturas de dados, como listas encadeadas, filas e uma AVL (a ABB foi substituída por uma AVL, a fim de evitar o seu degeneramento, o que poderia causar um impacto na complexidade). Abaixo segue uma tabela mostrando, de forma resumida, quais estruturas de dados foram utilizadas e as suas funções no sistema.

| Estrutura do Sistema | Estrutura de Dados Correspondente | Responsabilidade |
| :---: | :---: | :--- |
| Lista de Inscritos | Lista Simplesmente Encadeada | Responsável por armazenar os alunos que estão inscritos em uma atividade. |
| Fila de Espera | Fila | Responsável por armazenar os alunos que estão esperando por uma liberação de vagas na lista de inscritos em uma atividade. |
| Histórico | Lista Simplesmente Encadeada | Responsável por armazenar os diversos eventos que podem ocorrer na execução do código. Os eventos possíveis são: CADASTRO, INSCRICAO, ENTRADA_ESPERA, CANCEL_INSCRICAO, CANCEL_ESPERA, PROMOCAO e AUMENTO_CAPACIDADE. |
| Árvore de Atividades | AVL | Responsável por armazenar as atividades criadas. |

## Interação com o Usuário

Para poder utilizar o sistema, o usuário deve escrever em um **arquivo** os comandos de sua preferência e colocar o comando FIM para indicar que finalizou a escrita do arquivo. Feito isso, o usuário deve compilar o código e executar o programa com esse arquivo de entrada (ver seção **Instruções de Execução**).

Abaixo seguem todos os comandos disponíveis para o usuário.

### Comandos de Alteração de Estado

| Comando | Descrição | Exemplo |
| :---: | :--- | :---: |
| CRIAR *codigo_da_atividade capacidade_da_atividade titulo* | Cria uma nova atividade com código, capacidade inicial e título. Após isso, imprime no arquivo de saída OK CRIAR *codigo_da_atividade* | CRIAR 10 3 Oficina_Java |
| INSCREVER *codigo_da_atividade matricula_do_aluno nome_do_aluno* | Inscreve um aluno em uma atividade. Caso haja vagas disponíveis, o aluno entra na lista de inscritos e ocorre a impressão de OK INSCRITOS *codigo_da_atividade matricula_do_aluno*. Entretanto, caso não haja vagas disponíveis, ele será alocado na fila de espera e ocorre a impressão de OK ESPERA *codigo_da_atividade matricula_do_aluno posicao_na_fila_de_espera*. | INSCREVER 16 101 Gabriel |
| CANCELAR *codigo_da_atividade matricula_do_aluno* | Cancela um aluno em uma atividade. O cancelamento pode ser efetuado tanto sobre a lista de inscritos (com a impressão de OK CANCELADO_INSCRITO *codigo_da_atividade matricula_do_aluno*), como sobre a fila de espera (com a impressão de OK CANCELADO_ESPERA *codigo_da_atividade matricula_do_aluno*). Caso um aluno seja removido da lista de inscritos e a fila de espera não esteja vazia, o primeiro aluno da fila de espera é promovido para a lista de inscritos e há a impressão de PROMOVIDO *codigo_da_atividade matricula_do_aluno_promovido*. | CANCELAR 10 101 |
| AUMENTAR *codigo_da_atividade incremento* | Aumenta a capacidade de uma atividade e imprime OK AUMENTAR *codigo_da_atividade nova_capacidade numero_de_promocoes*. Caso haja alunos na fila de espera, eles são promovidos, na ordem da fila, para a lista de inscritos até a fila ficar vazia ou acabar o número de vagas disponíveis e é impresso, na ordem da fila, para cada promoção PROMOVIDO *codigo_da_atividade matricula_do_aluno*. Caso nenhum seja promovido, *numero_de_promocoes* = *0* e nenhuma linha PROMOVIDO é impressa. | AUMENTAR 10 5 |

### Comandos de Consulta e de Encerramento

| Comando | Descrição | Exemplo |
| :---: | :--- | :---: |
| BUSCAR *codigo_da_atividade* | Busca uma atividade e imprime no arquivo de saída a seguinte linha: ATIVIDADE *codigo_da_atividade titulo capacidade quantidade_de_alunos_na_lista_de_inscritos quantidade_de_alunos_na_fila_de_espera*. | BUSCAR 10 |
| INSCRITOS *codigo_da_atividade* | Imprime a seguinte linha no arquivo de saída: INSCRITOS *codigo_da_atividade quantidade_de_alunos_na_lista_de_inscritos lista_das_matriculas_dos_inscritos_na_ordem_da_lista*. Caso não haja inscritos, a seguinte mensagem é impressa no arquivo de saída: INSCRITOS *codigo_da_atividade 0*. | INSCRITOS 15 |
| ESPERA *codigo_da_atividade* | Imprime a seguinte linha no arquivo de saída: ESPERA *codigo_da_atividade quantidade_de_alunos_na_fila_de_espera lista_das_matriculas_dos_alunos_da_fila_de_espera_na_ordem_da_fila*. Caso não haja alunos na fila de espera, a seguinte mensagem é impressa no arquivo de saída: ESPERA *codigo_da_atividade 0*. | ESPERA 40 |
| LISTAR | Imprime a seguinte linha no arquivo de saída: LISTAR *quantidade_de_atividades_na_AVL*. Em seguida, imprime ATIVIDADE *codigo_da_atividade titulo capacidade quantidade_de_alunos_na_lista_de_inscritos quantidade_de_alunos_na_fila_de_espera* para cada atividade na AVL, em ordem crescente de código. Se não houver atividades na AVL, imprime LISTAR *0*. | LISTAR |
| ARVORE | Imprime no arquivo de saída ARVORE *numero_de_nos_da_AVL altura_da_AVL*. Caso não haja nós na AVL, imprime ARVORE *0 -1*. Caso haja somente a raiz, imprime ARVORE *1 0*. | ARVORE |
| HISTORICO | Imprime no arquivo de saída HISTORICO *quantidade_de_eventos*. Em seguida, imprime para cada evento a seguinte linha: EVENTO *numero_sequencial_do_evento tipo_de_evento codigo_da_atividade matricula_do_aluno*. A impressão das linhas é feita em ordem cronológica. Os eventos CADASTRO e AUMENTO_CAPACIDADE usam *matricula_do_aluno* = *0*. Caso não haja eventos no histórico, é impresso HISTORICO *0*. | HISTORICO |
| RELATORIO | Imprime no arquivo de saída RELATORIO *quantidade_de_atividades*. Em seguida, para cada atividade, imprime RESUMO *codigo_da_atividade capacidade quantidade_de_alunos_na_lista_de_inscritos quantidade_de_alunos_na_fila_de_espera*. A impressão é feita em ordem crescente de código. Caso não haja atividades, é impresso RELATORIO *0*. | RELATORIO |
| FIM | Imprime no arquivo de saída FIM, libera a memória e encerra o programa. **Nenhum outro comando é executado após a leitura do comando FIM**. | FIM |

<div align="right">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

## Organização do Código

```
Sistema de Gerenciamento de Atividades da Semana Universitária/
│
├── src/
│   ├── main.c
│   ├── abb.c
│   ├── abb.h
│   ├── atividade.c
│   ├── atividade.h
│   ├── historico.c
│   ├── historico.h
│   ├── fila.c
│   ├── fila.h
│   ├── lista.c
│   └── lista.h
│
├── testes/
│   ├── t01.in
│   ├── t01.out
│   ├── t02.in
│   ├── t02.out
│   ├── t03.in
│   ├── t03.out
│   ├── t04.in
│   ├── t04.out
│   ├── t05.in
│   └── t05.out
│
├── bin/
│   └── eventos
│
├── assets/
│
├── Makefile
├── DOCUMENTACAO.md
└── README.md
```

<div align="right">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

## Arquitetura dos TADs

No projeto, foram implementados 5 TADs: lista de inscritos, fila de espera, histórico, atividade e árvore de atividade. Abaixo há uma descrição básica desses 5 TADs e uma explicação sobre cada função dos TADs.

### Lista de Inscritos

O TAD da lista de inscritos foi implementado a partir de lista.h e lista.c. Segue descrição básica desse TAD.

<table>
  <tr>
    <th colspan="2"><div align="center">LISTA DE INSCRITOS</div></th>
  </tr>
  <tr>
    <td><strong>Estrutura de Dados</strong></td>
    <td>Lista Simplesmente Encadeada.</td>
  </tr>
  <tr>
    <td><strong>Dados Armazenados no Nó</strong></td>
    <td>Matrícula e nome do aluno inscrito e ponteiro para o próximo elemento da lista.</td>
  </tr>
  <tr>
    <td><strong>Dados Armazenados na Struct da Estrutura</strong></td>
    <td> Ponteiro apontando para o início da lista (*inicio) e ponteiro apontando para o fim da lista (*fim).</td>
  </tr>
  <tr>
    <td><strong>Responsabilidade de Armazenamento</strong></td>
    <td>Responsável por armazenar os alunos que estão inscritos em uma atividade.</td>
  </tr>
  <tr>
    <td><strong>Funcionalidades</strong></td>
    <td>Apresenta funções para inicializar a lista, finalizar a lista, inserir um aluno no fim da lista, remover um aluno da lista, buscar um aluno na lista e imprimir a lista.</td>
  </tr>
</table>

Abaixo segue uma explicação sobre cada função desse TAD.

| Função | Explicação |
| :--- | :--- |
| `ListaInscritos *inicializarLista(void)` | Promove uma alocação dinâmica sobre o ponteiro `*lista` e inicializa `lista->inicio = NULL` e `lista->fim = NULL`. Há verificação para analisar se a alocação foi bem sucedida. |
| `int finalizarLista(ListaInscritos *lista)` | Libera toda a lista, por meio da liberação individual de cada nó e, ao final, `free(lista)`. Há verificação para analisar se o ponteiro passado `*lista` é nulo. |
| `int inserirFimLista(ListaInscritos *lista, int matricula, const char *nome)` | Insere um novo nó ao final da lista, passando os valores do novo nó e tratando o caso de inserção em uma lista vazia e em uma lista não vazia. Há verificação para analisar se o ponteiro passado `*lista` é nulo, se o nome passado é nulo e para analisar se a alocação foi bem sucedida.  |
| `int removerMatriculaLista(ListaInscritos *lista, int matricula)` | Um nó é removido da lista, por meio do ponteiro `*alvo` (utilizou-se a função `buscarElementoLista`). O nó pode estar no início, meio ou fim da lista. No caso do nó estar no meio ou no fim, um ponteiro `*aux` aponta para um nó antes de `*alvo`. Há verificação para analisar se o ponteiro `*lista` é nulo, se `lista->inicio` é nulo e se o elemento está na lista. |
| `NoLista *buscarElementoLista(const ListaInscritos *lista, int matricula)` | Um nó é buscado na lista, por meio da verificação da matrícula e da utilização de um ponteiro `*aux`. Caso o elemento não esteja na lista, `NULL` é retornado. Há verificação para analisar se o ponteiro passado `*lista` é nulo. |
| `int imprimirLista(const ListaInscritos *lista)` | As matrículas presentes na lista são impressas, por meio do auxílio do ponteiro `*aux`. Há verificação para analisar se o ponteiro passado `*lista` é nulo. |

<div align="right">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

### Fila de Espera

O TAD da fila de espera foi implementado a partir de fila.h e fila.c. Segue descrição básica desse TAD.

<table>
  <tr>
    <th colspan="2"><div align="center">FILA DE ESPERA</div></th>
  </tr>
  <tr>
    <td><strong>Estrutura de Dados</strong></td>
    <td>Fila.</td>
  </tr>
  <tr>
    <td><strong>Dados Armazenados no Nó</strong></td>
    <td>Matrícula e nome do aluno da fila de espera e ponteiro para o próximo elemento da fila.</td>
  </tr>
  <tr>
    <td><strong>Dados Armazenados na Struct da Estrutura</strong></td>
    <td> Ponteiro apontando para o início da fila (*inicio) e ponteiro apontando para o fim da fila (*fim).</td>
  </tr>
  <tr>
    <td><strong>Responsabilidade de Armazenamento</strong></td>
    <td>Responsável por armazenar os alunos que estão esperando por uma liberação de vagas na lista de inscritos em uma atividade.</td>
  </tr>
  <tr>
    <td><strong>Funcionalidades</strong></td>
    <td>Apresenta funções para inicializar a fila, liberar a fila, inserir um aluno no fim da fila (enqueue), remover um aluno do início da fila (dequeue), remover uma matrícula da fila (independentemente da matrícula estar no início, meio ou fim da fila), buscar um aluno na fila, consultar o início da fila e imprimir a fila.</td>
  </tr>
</table>

Abaixo segue uma explicação sobre cada função desse TAD.

| Função | Explicação |
| :--- | :--- |
| `FilaEspera *inicializarFila(void)` | Promove uma alocação dinâmica sobre o ponteiro `*fila` e inicializa `fila->inicio = NULL` e `fila->fim = NULL`. Há verificação para analisar se a alocação foi bem sucedida. |
| `int liberarFila(FilaEspera *fila)` | Libera toda a fila, por meio da liberação individual de cada nó e, ao final, `free(fila)`. Há verificação para analisar se o ponteiro passado `*fila` é nulo. |
| `int enqueue(FilaEspera *fila, int matricula, const char *nome)` | Insere um novo nó ao final da fila, passando os valores do novo nó e tratando o caso de inserção em uma fila vazia e em uma fila não vazia. Há verificação para analisar se o ponteiro passado `*fila` é nulo, se o nome passado é nulo e para analisar se a alocação foi bem sucedida. |
| `int dequeue(FilaEspera *fila, int *matriculaRemovida, char *nomeRemovido, int tamNome)` | Um nó é removido do início da fila, por meio do ponteiro `*removido`.  Há verificação para analisar se o ponteiro `*fila` é nulo, se `fila->inicio` é nulo, se `matriculaRemovida == NULL`, `nomeRemovido == NULL` e se `tamNome > 0`. |
| `int removerMatriculaFila(FilaEspera *fila, int matricula)` | Um nó é removido da fila, por meio do ponteiro `*alvo` (utilizou-se a função `buscarElementoFila`). O nó pode estar no início, meio ou fim da fila. No caso do nó estar no meio ou no fim, um ponteiro `*aux` aponta para um nó antes de `*alvo`. Há verificação para analisar se o ponteiro `*fila` é nulo, se `fila->inicio` é nulo e se o elemento está na fila. |
| `NoFila *buscarElementoFila(const FilaEspera *fila, int matricula)` | Um nó é buscado na fila, por meio da verificação da matrícula e da utilização de um ponteiro `*aux`. Caso o elemento não esteja na fila, `NULL` é retornado. Há verificação para analisar se o ponteiro passado `*fila` é nulo. |
| `int frontFila(const FilaEspera *fila, int *matricula, char *nome)` | Os ponteiros `*matricula` e `*nome` recebem a matrícula e o nome, respectivamente, do aluno do início da fila. Há verificação para analisar se `fila == NULL`, se `fila->inicio == NULL`, se `matricula == NULL` e `nome == NULL`. |
| `int imprimirFila(const FilaEspera *fila)` | As matrículas presentes na fila são impressas, por meio do auxílio do ponteiro `*aux`. Há verificação para analisar se o ponteiro passado `*fila` é nulo. |

<div align="right">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

### Histórico

O TAD do histórico foi implementado a partir de historico.h e historico.c. Segue descrição básica desse TAD.

<table>
  <tr>
    <th colspan="2"><div align="center">HISTÓRICO</div></th>
  </tr>
  <tr>
    <td><strong>Estrutura de Dados</strong></td>
    <td>Lista Simplesmente Encadeada.</td>
  </tr>
  <tr>
    <td><strong>Dados Armazenados no Nó</strong></td>
    <td>Número de sequência, tipo de evento, código da atividade, matrícula do aluno e ponteiro para o próximo nó do histórico.</td>
  </tr>
  <tr>
    <td><strong>Dados Armazenados na Struct da Estrutura</strong></td>
    <td> Ponteiro apontando para o início da lista (*inicio), ponteiro apontando para o fim da lista (*fim), o número total de eventos e número de sequência do próximo elemento.</td>
  </tr>
  <tr>
    <td><strong>Responsabilidade de Armazenamento</strong></td>
    <td>Responsável por armazenar os diversos eventos que podem ocorrer na execução do código. Os eventos possíveis são: CADASTRO, INSCRICAO, ENTRADA_ESPERA, CANCEL_INSCRICAO, CANCEL_ESPERA, PROMOCAO e AUMENTO_CAPACIDADE.</td>
  </tr>
  <tr>
    <td><strong>Funcionalidades</strong></td>
    <td>Apresenta funções para inicializar o histórico, liberar o histórico, inserir um evento no fim do histórico e imprimir o histórico.</td>
  </tr>
</table>

Abaixo segue uma explicação sobre cada função desse TAD.

| Função | Explicação |
| :--- | :--- |
| `Historico *inicializarHistorico(void)` | Promove uma alocação dinâmica sobre o ponteiro `*historico` e inicializa `historico->inicio = NULL`, `historico->fim = NULL`, `historico->total = 0` e `historico->proximoSeq = 1`. Há verificação para analisar se a alocação foi bem sucedida. |
| `int liberarHistorico(Historico *historico)` | Libera todo o histórico, por meio da liberação individual de cada nó e, ao final, `free(historico)`. Há verificação para analisar se o ponteiro passado `*historico` é nulo. |
| `int inserirFimHistorico(Historico *historico, const char *tipo, int codigoAtividade, int matricula)` | Insere um novo nó ao final do histórico, passando os valores do novo nó e tratando o caso de inserção em um histórico vazio e em um histórico não vazio. Há verificação para analisar se o ponteiro passado `*historico` é nulo, se o tipo passado é nulo e para analisar se a alocação foi bem sucedida. |
| `int imprimirHistorico(const Historico *historico)` | **É responsável por executar o comando HISTORICO**, fazendo isso por meio do ponteiro `*aux` que percorre todo o histórico. Há verificação para analisar se o ponteiro passado `*historico` é nulo. |

<div align="right">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

### Atividade

O TAD da atividade foi implementado a partir de atividade.h e atividade.c. Segue descrição básica desse TAD.

<table>
  <tr>
    <th colspan="2"><div align="center">ATIVIDADE</div></th>
  </tr>
  <tr>
    <td><strong>Estrutura de Dados</strong></td>
    <td>Não há estrutura de dados para uma atividade.</td>
  </tr>
  <tr>
    <td><strong>Dados Armazenados no Nó</strong></td>
    <td>Não há nó em uma atividade.</td>
  </tr>
  <tr>
    <td><strong>Dados Armazenados na Struct da Estrutura</strong></td>
    <td> Código, título e capacidade da atividade, quantidade de inscritos na atividade, quantidade de alunos na fila de espera na atividade, ponteiro apontando para a lista de inscritos daquela atividade (*listaInscritos) e ponteiro apontando para a fila de espera daquela atividade (*filaEspera).</td>
  </tr>
  <tr>
    <td><strong>Responsabilidade de Armazenamento</strong></td>
    <td>Responsável por armazenar os dados das atividades criadas.</td>
  </tr>
  <tr>
    <td><strong>Funcionalidades</strong></td>
    <td>Apresenta funções para criar atividades, liberar atividade, inscrever um aluno em uma atividade, cancelar um aluno em uma atividade, aumentar a capacidade de uma atividade, imprimir os inscritos na atividade, imprimir os alunos que estão na fila de espera da atividade e imprimir os dados da atividade.</td>
  </tr>
</table>

Abaixo segue uma explicação sobre cada função desse TAD.

| Função | Explicação |
| :--- | :--- |
| `Atividade *criarAtividade(int codigo, int capacidade, const char *titulo)` | Cria uma atividade nova, por meio da alocação dinâmica sobre o ponteiro `*novo`, da inicialização da lista de inscritos, da inicialização da fila de espera, da atribuição das informações fornecidas e das seguintes atribuições: `novo->qtdInscritos = 0` e `novo->qtdEspera = 0`. Há verificação para analisar se `titulo == NULL`, se `capacidade <= 0`, se a alocação sobre `*novo` foi sucedida, se a inicialização da lista foi sucedida e se a inicialização da fila foi sucedida. |
| `int liberarAtividade(Atividade *atividade)` | Há liberação da atividade, por meio da liberação da lista de inscritos, da liberação da fila de espera e de `free(atividade)`. Há verificação para analisar se `atividade == NULL`. |
| `int inscreverNaAtividade(Atividade *atividade, int matricula, const char *nome, Historico *historico)` | **É responsável por executar o comando INSCREVER *codigo_da_atividade matricula_do_aluno nome_do_aluno***, por meio da seguinte verificação: `atividade->qtdInscritos < atividade->capacidade`. Se a expressão for verdadeira, o aluno é inserido no fim da lista de inscritos, a quantidade de inscritos é incrementada em 1 e o evento é inserido no fim do histórico (tipo: INSCRICAO). Se a expressão for falsa, o aluno é inserido no fim da fila de espera (por meio da função `enqueue`), a quantidade de alunos na fila de espera é incrementada em 1 e o evento é inserido no fim do histórico (tipo: ENTRADA_ESPERA). Há verificação para analisar se `atividade == NULL`, se `nome == NULL`, se o aluno é duplicado (*disparo de ERRO ALUNO_DUPLICADO*), se a inserção na lista foi sucedida e se a inserção na fila foi sucedida. |
| `int cancelarNaAtividade(Atividade *atividade, int matricula, Historico *historico)` | **É responsável por executar o comando CANCELAR *codigo_da_atividade matricula_do_aluno***, por meio, inicialmente, da verificação da presença do aluno na lista de inscritos. Se estiver, ele é removido da lista, a quantidade de inscritos é decrementada em 1 e o evento é inserido no fim do histórico (tipo: CANCEL_INSCRICAO). Além disso, se houver algum aluno na fila de espera, o aluno do início da fila é removido (por meio da função `dequeue`), a quantidade de alunos na fila de espera é decrementada em 1, o aluno é inserido no fim da lista, a quantidade de inscritos é incrementada em 1 e o evento é inserido no fim do histórico (tipo: PROMOCAO). Se não estiver na lista de inscritos, é feita uma verificação da presença do aluno na fila de espera. Se estiver presente, o aluno é removido da fila, a quantidade de alunos na fila de espera é decrementada em 1 e o evento é inserido no histórico (tipo: CANCEL_ESPERA). Se o aluno não estiver na fila de espera, é disparado **ERRO ALUNO_NAO_ENCONTRADO**. Há verificação para analisar se `atividade == NULL` e se a função `dequeue` foi bem sucedida. |
| `int aumentarCapacidadeDaAtividade(Atividade *atividade, int incremento, Historico *historico)` | **É responsável por executar o comando AUMENTAR *codigo_da_atividade incremento***, por meio do aumento da capacidade da atividade com base no incremento e da inserção do evento no histórico (tipo: AUMENTO_CAPACIDADE). Logo depois disso, para calcular a quantidade de promoções, faz-se `int k = (incremento >= atividade->qtdEspera) ? atividade->qtdEspera : incremento`. Para cada promoção o aluno do início da fila é removido (por meio da função `dequeue`), a quantidade de alunos da fila de espera é decrementada em 1, o aluno é inserido no fim da lista, a quantidade de inscritos é incrementada em 1 e o evento é inserido no histórico (tipo: PROMOCAO). Há verificação para analisar se `atividade == NULL`, se `incremento <= 0` (se verdadeiro, dispara **ERRO PARAMETROS**) e se a função `dequeue` foi bem sucedida. |
| `void imprimirInscritos(const Atividade *atividade)` | **É responsável por executar o comando INSCRITOS *codigo_da_atividade***, por meio da impressão de INSCRITOS *codigo_da_atividade quantidade_de_inscritos* e, em seguida, da chamada da função `imprimirLista`. Há verificação para analisar se `atividade == NULL`. |
| `void imprimirEsperaAtividade(const Atividade *atividade)` | **É responsável por executar o comando ESPERA *codigo_da_atividade***, por meio da impressão de ESPERA *codigo_da_atividade quantidade_de_alunos_na_fila_de_espera* e, em seguida, da chamada da função `imprimirFila`. Há verificação para analisar se `atividade == NULL`. |
| `void imprimirAtividade(const Atividade *atividade)` | Imprime a seguinte linha ATIVIDADE *codigo_da_atividade titulo capacidade quantidade_de_alunos_na_lista_de_inscritos quantidade_de_alunos_na_fila_de_espera*. Há verificação para analisar se `atividade == NULL`. |

<div align="right">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

### Árvore de Atividades

O TAD da árvore de atividades foi implementado a partir de abb.h e abb.c. Segue descrição básica desse TAD.

<table>
  <tr>
    <th colspan="2"><div align="center">ÁRVORE DE ATIVIDADES</div></th>
  </tr>
  <tr>
    <td><strong>Estrutura de Dados</strong></td>
    <td>AVL.</td>
  </tr>
  <tr>
    <td><strong>Dados Armazenados no Nó</strong></td>
    <td>Ponteiro apontando para uma atividade (*atividade), altura do nó, ponteiro apontando para o nó da esquerda (*esq) e ponteiro apontando para o nó da direita (*dir).</td>
  </tr>
  <tr>
    <td><strong>Dados Armazenados na Struct da Estrutura</strong></td>
    <td> Não há struct para a AVL.</td>
  </tr>
  <tr>
    <td><strong>Responsabilidade de Armazenamento</strong></td>
    <td>Responsável por armazenar as atividades criadas.</td>
  </tr>
  <tr>
    <td><strong>Funcionalidades</strong></td>
    <td>Apresenta funções para liberar a árvore, inserir uma atividade na AVL, buscar uma atividade na AVL, listar as atividades presentes na AVL, imprimir relatório da AVL, contar os nós da AVL, calcular a altura da AVL e imprimir o número de nós e a altura da AVL.</td>
  </tr>
</table>

Abaixo segue uma explicação sobre cada função desse TAD.

| Função | Explicação |
| :--- | :--- |
| `void liberarABB(NoABB *raiz)` | Ocorre a liberação da AVL, por meio da recursividade. Dessa forma, são chamadas (nessa ordem): `liberarABB(raiz->esq)`, `liberarABB(raiz->dir)`, `liberarAtividade(raiz->atividade)` e `free(raiz)`. |
| `NoABB *inserirElementoABB(NoABB *raiz, Atividade *atividade)` | Inicialmente, é localizada, por meio de sucessivas comparações, a posição da criação do novo nó. Depois disso, o nó é criado (por meio da função `criarNoABB`) e a árvore sofre o balanceamento. Há verificação para analisar se `atividade == NULL`. |
| `NoABB *buscarElementoABB(const NoABB *raiz, int codigo)` | Há a procura do nó, por meio de sucessivas comparações, até chegar no caso-base: raiz é nula ou o código da atividade da raiz é igual ao código procurado. |
| `void listarABB(const NoABB *raiz)` | **É responsável por executar o comando LISTAR**, por meio da impressão da linha LISTAR *quantidade_de_atividades_na_AVL*, seguida da chamada da função `emOrdem` (que imprime a linha ATIVIDADE *codigo_da_atividade titulo capacidade quantidade_de_alunos_na_lista_de_inscritos quantidade_de_alunos_na_fila_de_espera* para cada atividade, por meio do percurso em ordem e da chamada da função `imprimirAtividade`). |
| `void imprimirRelatorioABB(const NoABB *raiz)` | **É responsável por executar o comando RELATORIO**, por meio da impressão da linha RELATORIO *quantidade_de_atividades*, seguida da chamada da função `percorrerResumo` (que imprime a linha RESUMO *codigo_da_atividade capacidade quantidade_de_alunos_na_lista_de_inscritos quantidade_de_alunos_na_fila_de_espera* para cada atividade, por meio do percurso em ordem e do comando `printf("RESUMO %d %d %d %d\n", raiz->atividade->codigo, raiz->atividade->capacidade, raiz->atividade->qtdInscritos, raiz->atividade->qtdEspera)`). |
| `int contarNosABB(const NoABB *raiz)` | Conta os nós da AVL, por meio da conta  `1 + contarNosABB(raiz->esq) + contarNosABB(raiz->dir)` e do caso-base: `if(raiz == NULL) return 0`. |
| `int alturaABB(const NoABB *raiz)` | Retorna a altura da árvore por meio de `return altura(raiz)` (a função altura retorna a altura do nó passado). |
| `void imprimirArvoreInformacoes(const NoABB *raiz)` | **É responsável por executar o comando ARVORE**, por meio do comando `printf("ARVORE %d %d\n", contarNosABB(raiz), alturaABB(raiz))`. |

**Observação 1:** as funções estão com nome se referindo a uma ABB, uma vez que, no início do projeto, foi planejada a implementação de uma ABB, mas, com o desenvolvimento do sistema, escolheu-se uma AVL no lugar, a fim de evitar a degeneração da árvore.

**Observação 2:** A AVL é indexada por código da atividade.

<div align="right">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

## Fluxos do Sistema

### Fluxo Geral

```mermaid
flowchart LR
    A[Escrita do comando]
    A --> B[Leitura pela main.c]
    B --> C[TADs]
    C --> D[Arquivo de saída]
```

### Criação de Atividades

```mermaid
flowchart TD
    A[Comando CRIAR]
    A --> B[Validar Erros]
    B --> C[Criar Atividade]
    C --> D[Inserir na AVL]
    D --> E[Registro no Histórico]
    E --> F[Mensagem de Confirmação]
```

### Inscrição de Alunos

```mermaid
flowchart TD
    A[Comando INSCREVER]
    A --> B[Validar Erros]
    B --> C{Há Vaga Disponível?}
    C --> |" Sim "| D[Inserir na Lista]
    C --> |" Não "| E[Inserir na Fila]
    D --> F[Registro no Histórico]
    F --> G[Mensagem de Confirmação]
    E --> H[Registro no Histórico]
    H --> I[Mensagem de Confirmação]
```

### Cancelamento de Alunos

```mermaid
flowchart TD
    A[Comando CANCELAR]
    A --> B[Validar Erros]
    B --> C{Aluno na Lista?}
    C --> |" Sim "| D[Remover da Lista]
    D --> E[Registrar no Histórico]
    E --> F[Mensagem de Confirmação]
    F --> G{Há aluno na fila?}
    G --> |Sim| H[Promoção]
    H --> I[Registrar Histórico]
    I --> J[Mensagem de Confirmação]
    G --> |" Não "| K[Fim]
    C --> |" Não "| L{Aluno na Fila?}
    L --> |" Sim "| M[Remover da Fila]
    M --> N[Registrar Histórico]
    N --> O[Mensagem de Confirmação]
    L --> |" Não "| P[Mensagem de Erro]
```

### Aumento da Capacidade de Atividades

```mermaid
flowchart TD
    A[Comando AUMENTAR]
    A --> B[Validar Erros]
    B --> C[Aumentar Capacidade]
    C --> D[Registrar Histórico]
    D --> E[Mensagem de Confirmação]
    E --> F{Há Vaga Disponível <br>E Há Pessoa na Fila?}
    F --> |" Sim "| G[Promoção]
    G --> H[Registrar Histórico]
    H --> I[Mensagem de Confirmação]
    I --> F
    F --> |" Não "| J[Fim]
```

### Buscar Atividade

```mermaid
flowchart TD
    A[Comando BUSCAR]
    A --> B[Validar Erros]
    B --> C[Imprimir as Informações da Atividade<sup>1</sup>]
```
<sup><sup>1</sup> As informações são as seguintes: código da atividade, título da atividade, capacidade da atividade, quantidade de inscritos naquela atividade e quantidade de esperantes naquela atividade.</sup>

### Inscritos em uma Atividade

```mermaid
flowchart TD
    A[Comando INSCRITOS]
    A --> B[Validar Erros]
    B --> C[Imprimir Inscritos<sup>1</sup>]
```

<sup><sup>1</sup> A mensagem é a seguinte: INSCRITOS *codigo_da_atividade quantidade_de_inscritos matriculas_dos_inscritos*.</sup>

### Esperantes em uma Atividade

```mermaid
flowchart TD
    A[Comando ESPERA]
    A --> B[Validar Erros]
    B --> C[Imprimir Esperantes<sup>1</sup>]
```

<sup><sup>1</sup> A mensagem é a seguinte: ESPERA *codigo_da_atividade quantidade_de_esperantes matriculas_dos_esperantes*.</sup>

### Listar as Atividades

```mermaid
flowchart TD
    A[Comando LISTAR]
    A --> B[Validar Erros]
    B --> C[Listar Atividades<sup>1</sup>]
```
<sup><sup>1</sup> A mensagem é a seguinte: LISTAR *quantidade_de_atividades_na_AVL* informações_de_cada_atividade.</sup>

### Mostrar Informações da Árvore

```mermaid
flowchart TD
    A[Comando ARVORE]
    A --> B[Validar Erros]
    B --> C[Imprimir Informações da Árvore<sup>1</sup>]
```

<sup><sup>1</sup> A mensagem é a seguinte: ARVORE *quantidade_de_nos_da_arvore altura_da_arvore*.</sup>

### Mostrar Histórico

```mermaid
flowchart TD
    A[Comando HISTORICO]
    A --> B[Validar Erros]
    B --> C[Imprimir Histórico<sup>1</sup>]
```

<sup><sup>1</sup> A mensagem é a seguinte: HISTORICO *quantidade_de_eventos* e, para cada evento, EVENTO *sequencia tipo codigo_da_atividade matricula_do_aluno*.</sup>

### Mostrar Relatório

```mermaid
flowchart TD
    A[Comando RELATORIO]
    A --> B[Validar Erros]
    B --> C[Imprimir Relatório<sup>1</sup>]
```

<sup><sup>1</sup> A mensagem é a seguinte: RELATORIO *quantidade_de_nos_da_arvore* e, para cada atividade, RESUMO *codigo_da_atividade capacidade_da_atividade quantidade_de_inscritos quantidade_de_esperantes*.</sup>

### Fim

```mermaid
flowchart TD
    A[Comando FIM]
    A --> B[Validar Erros]
    B --> C[Terminar a Leitura do Arquivo]
```

<div align="right">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

### Invariantes

A seguir há uma tabela com as invariantes do sistema.

| Invariante | Como foi mantida |
| :---: | :--- |
| 0 ≤ qtdInscritos ≤ capacidade	| Em criarAtividade, qtdInscritos recebe 0 e é feita uma verificação se capacidade > 0. Ao inscrever na atividade, o aluno só vai para a lista de inscritos, caso qtdInscritos < capacidade (se não, vai para a fila de espera). Já as promoções só são feitas se houver vagas disponíveis. |
| Os contadores correspondem aos números reais de nós das estruturas | Os contadores, como qtdInscritos e qtdEspera, só são incrementados ou decrementados ao chamar funções de inserção e remoção. Assim, eles acompanham o número de nós das estruturas. |
| Uma matrícula não aparece simultaneamente nas duas estruturas da mesma atividade | Antes de uma inserção, é feita uma verificação se a matrícula já está na lista ou na fila. Se já estiver, a operação é abortada. Na promoção, a matrícula é tirada da fila e só depois colocada na lista. |
|A ordem de espera é FIFO, inclusive após cancelamentos intermediários | A inserção sempre ocorre no fim, a promoção sempre tira o primeiro elemento e o cancelamento (no início, meio ou fim) sempre mantém a ordem de espera FIFO, pois os ponteiros são religados preservando a ordem relativa dos elementos após a remoção. |
| Se há alguém aguardando, não há vaga ociosa na atividade | Um aluno só entra na fila se não há vagas disponíveis na lista de inscritos. Além disso, sempre que há um cancelamento de um inscrito e há alunos na fila de espera, ocorre uma promoção. Por fim, ao ampliar o número de vagas, caso haja alunos na fila de espera, eles são promovidos para a lista de inscritos até ocuparem todas as vagas disponíveis. |
| Eventos do histórico permanecem íntegros após a liberação de nós | Como o histórico armazena seus dados de forma independente das outras estruturas, ao liberar os nós de outras estruturas, o histórico não é afetado. |
| Operação inválida não modifica árvore, listas, filas nem histórico | Caso haja algum tipo de operação inválida, como operações com erros nos parâmetros ou alunos duplicados, o erro é identificado, é tratado e não são chamadas funções que modificam árvores, listas, filas e históricos. |

<div align="right">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

## Complexidades

Seja A o número de atividades, I o número de alunos na lista de inscritos e E o número de estudantes na fila de espera de uma atividade. Segue tabela de complexidades.

| Operação | Custo e Justificativa | 
| :---: | :--- |
| Busca e inserção na AVL |	$O(h)$, já que é uma árvore. Como foi implementada uma AVL no lugar de uma ABB, a complexidade, no pior caso, é $O(log A)$. |
| Percurso em ordem na AVL | $O(A)$, pois são visitadas todas as atividades. |
| Inserção no fim da lista ou fila | $O(1)$, pois há um ponteiro no fim da lista ou da fila. |
| Verificação de aluno duplicado na atividade | $O(I + E)$, pois antes de inscrever um aluno, toda a lista e toda a fila são verificadas para saber se aquele aluno já está em uma dessas estruturas. |
| Cancelamento por matrícula de um aluno | $O(I + E)$, pois, no pior caso, é preciso percorrer toda a lista e a fila para procurar a matrícula. |
| Promoção de um aluno do início da fila | $O(1)$, pois há um ponteiro para remover um aluno do início da fila e também há um ponteiro para colocar ele no fim da lista. |
| Promoção de k alunos após aumento da capacidade de uma atividade | $O(k)$, pois são feitas k remoções no início da fila e k inserções no fim da lista (ambas operações sendo $O(1)$). |
| Inserção de um evento no histórico | $O(1)$, pois há um ponteiro que aponta para o fim do histórico e consegue fazer o registro do evento. |

<div align="right">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

## Tabela de Testes

Para demonstrar a execução de comandos pelo sistema, foram feitos 5 testes (t01, t02, t03, t04 e t05). A descrição deles está documentada abaixo. O arquivo de entrada de t01 é t01.in e o arquivo de saída é t01.out. Esse padrão também se repete para todos os outros testes. Também foram expostos todos os 5 arquivos de entrada (t01.in, t02.in, t03.in, t04.in e t05.in) e os 5 arquivos de saída (t01.out, t02.out, t03.out, t04.out e t05.out). 

| Teste | Descrição |
| :---: | :--- |
| t01	| Foram cadastradas quatro atividades, mostrando a mensagem de erro ao tentar cadastrar uma atividade que já existe. Foram inscritos 4 alunos, mostrando a mensagem de erro ao tentar cadastrar uma matrícula já cadastrada. Por fim, foram mostradas a busca, o percurso em ordem e a contagem e a altura da árvore. |
| t02	| Foi cadastrada uma atividade com capacidade 4 e foram inscritos 5 alunos. Por fim, foram listados os alunos da lista de inscrição e os alunos da fila de espera. |
| t03	| Foi cadastrada uma atividade e 10 alunos foram inscritos (4 na lista de inscritos e 6 na fila de espera). Depois disso, foi mostrado o cancelamento da inscrição de um aluno e promoção de um outro e o cancelamento no início, meio e fim da fila de espera. |
| t04	| Foi cadastrada uma atividade com capacidade 3 e 7 alunos foram inscritos (3 na lista de inscritos e 4 na fila de espera). Depois disso, foi dado um incremento de valor 3 na atividade e ocorreram 3 promoções. |
| t05	| Foram cadastradas 2 atividades, também foram mostradas mensagens de erro ao tentar cadastrar atividades com erros nos parâmetros. Foram mostradas mensagens de erro ao tentar inscrever alunos com erros nos parâmetros e em uma atividade inexistente. Foi mostrado que o comando inválido INSCREVER 40 -50 FELIPE não afetou as estruturas. Por fim, foram mostrados o relatório e o histórico. |

**Arquivo de entrada de t01 (t01.in)**

![](./assets/GH-t01.in.png)

**Arquivo de saída de t01 (t01.out)**

![](./assets/GH-t01.out.png)

**Arquivo de entrada de t02 (t02.in)**

![](./assets/GH-t02.in.png)

**Arquivo de saída de t02 (t02.out)**

![](./assets/GH-t02.out.png)

**Arquivo de entrada de t03 (t03.in)**

![](./assets/GH-t03.in.png)

**Arquivo de saída de t03 (t03.out)**

![](./assets/GH-t03.out.png)

**Arquivo de entrada de t04 (t04.in)**

![](./assets/GH-t04.in.png)

**Arquivo de saída de t04 (t04.out)**

![](./assets/GH-t04.out.png)

**Arquivo de entrada de t05 (t05.in)**

![](./assets/GH-t05.in.png)

**Arquivo de saída de t05 (t05.out)**

![](./assets/GH-t05.out.png)

<div align="right">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

## Instruções de Execução

Para compilar o código e executar um arquivo deve-se fazer:

### No ambiente Linux:

Insira no terminal:
```bash
make clean
make
./bin/eventos < testes/t01.in > resultado.out
```

### No ambiente Windows (PowerShell):

Insira no terminal:
```powershell
mkdir -Force bin
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src/main.c src/atividade.c src/abb.c src/lista.c src/fila.c src/historico.c -o bin/eventos.exe
cmd /c ".\bin\eventos.exe < testes\t01.in > resultado.out"
```

<div align="right">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

## Vídeo de Execução

https://github.com/user-attachments/assets/16bebac9-dcd5-4735-9711-c3b6cdd7cc8a

## Voltar ao Início

<div align="center">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>

