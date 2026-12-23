# Sistema de Gerenciamento de Atividades da Semana Universitária

<div align="center">

**[Resumo]** | [ \[Documentação Técnica\] ](./DOCUMENTACAO.md)

</div>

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
└── README.md
```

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

## Vídeo de Execução

https://github.com/user-attachments/assets/16bebac9-dcd5-4735-9711-c3b6cdd7cc8a

## Voltar ao Início

<div align="center">

[Voltar ao Início](#sistema-de-gerenciamento-de-atividades-da-semana-universitária)

</div>
