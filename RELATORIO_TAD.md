# Documentação da Implementação da TAD Sequence e Testes

## Visão Geral
O objetivo desse trabalho foi **criar uma TAD chamada `Sequence`**, que guarda **strings** em uma **lista simplesmente encadeada**.  
Ela permite **inserir, acessar e remover elementos** em diferentes posições.

---

## Estrutura e Regras da TAD
- O ponteiro **`first`** guarda o endereço do **primeiro nó da lista**, ou `NULL` se estiver vazia.  
- A variável **`quantity`** mostra **quantos elementos existem** na lista.  
- As posições começam em **1** (não em 0).  
- Se o índice passado for inválido (menor que 1 ou maior que o tamanho), algumas funções retornam uma **string vazia (`""`)**.

---

## Principais Funções

### `get(int i)`
Retorna o elemento que está na posição `i`.  
Se a posição for inválida, retorna `""`.  
Percorre os nós um a um até chegar na posição desejada.

### `insertBegin(std::string element)`
Adiciona um novo elemento **no começo** da sequência.  
O novo nó vira o primeiro e o antigo primeiro é empurrado pra frente.

### `insertEnd(std::string element)`
Adiciona um elemento **no final** da lista.  
Se estiver vazia, o novo nó vira o primeiro.  
Caso contrário, percorre até o último e encadeia o novo nó.

### `insert(int i, std::string element)`
Insere o elemento na **posição `i`**:
- Se `i <= 1`, insere no início.  
- Se `i > quantity`, insere no fim.  
- Caso contrário, insere entre dois nós existentes.

### `removeBegin()`
Remove e retorna o **primeiro elemento** da lista.  
Se estiver vazia, retorna `""`.

### `removeEnd()`
Remove o **último elemento**.  
Se só existir um nó, chama `removeBegin()`.

### `remove(int i)`
Remove o elemento na **posição `i`**:
- Se `i == 1`, chama `removeBegin()`.  
- Se `i` for maior que a quantidade, retorna `""`.  
- Caso contrário, percorre até o elemento anterior e “pula” o nó que será removido.

### `isEmpty()`
Retorna `true` se a lista estiver vazia.

### `getQuantity()`
Retorna a quantidade de elementos na sequência.

### `print()`
Mostra todos os elementos na tela (usado pra depuração e teste).

---

## Desempenho (Complexidade)
| Operação | Complexidade |
|-----------|---------------|
| `get` | O(n) |
| `insertBegin` / `removeBegin` | O(1) |
| `insertEnd` / `removeEnd` / `insert` / `remove` | O(n) |

---

## Plano de Testes
O arquivo `TestSequence.cpp` foi feito pra testar todas as funções da TAD.

### `testInsertBegin()`
Testa inserções no começo.  
Verifica se os elementos ficam na ordem inversa e se o tamanho aumenta certo.

### `testInsertEnd()`
Testa inserções no final.  
Confere se a ordem dos elementos é mantida.

### `testRemoveBegin()`
Testa remoções no começo.  
Verifica se o primeiro elemento é removido corretamente e se o tamanho é atualizado.

### `testRemoveEnd()`
Testa remoções no fim.  
put.png`.Garante que o último elemento é removido e o encadeamento continua certo.

### `testInsert()`
Testa inserções em posições específicas (1 a 10).  
Confere se a posição está correta e se o contador de elementos foi incrementado.

### `testRemove()`
Testa remoções por posição.  
Verifica se os elementos são removidos na ordem certa e se o tamanho diminui.

### `testAll()`
Junta vários testes em sequência (inserção, remoção, etc.)  
Serve pra garantir que o código funciona mesmo com várias operações seguidas.

---

## Resultados dos Testes
A figura abaixo mostra a execução dos testes com todas as asserções passando (OK):
![Saída dos testes (runTests.exe)](./runTests_output.png)


---

## Como Compilar e Rodar

### No Windows (g++)
```bash
g++ ListSequence.cpp TestSequence.cpp -o runTests.exe
runTests.exe
```
