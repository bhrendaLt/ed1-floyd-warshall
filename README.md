# Projeto Final - Estrutura de Dados I (2026.2)

- Aluna: Brenda Letícia do Nascimento Dias
- Matrícula: 20250105008
- Algoritmo Escolhido: Algoritmo 2 — Floyd-Warshall (Caminhos Mínimos entre Todos os Pares)
- Link do Vídeo: [Cole aqui o link do YouTube (não listado) ou Google Drive]


## Como Compilar
Utilize o compilador `gcc` no terminal dentro da pasta do projeto:

```bash
gcc -Wall -Wextra -std=c99 main.c floyd_warshall.c -o floyd_warshall
```


## Como Executar

```bash
./floyd_warshall < entrada.txt
```


## Formato da Entrada

Para rodar o programa, informe os dados do grafo pelo teclado (ou via arquivo de texto) seguindo esta ordem:

- **Configuração inicial (1ª linha):** digite três números inteiros (`V E D`) informando, respectivamente, o total de vértices (numerados de `0` a `V - 1`), a quantidade de arestas e se o grafo é direcionado (`1`) ou não-direcionado (`0`).
- **Lista de arestas (`E` linhas seguintes):** para cada ligação do grafo, informe três números inteiros (`u v w`) representando o vértice de origem, o vértice de destino e o peso da aresta.
- **Consulta de caminho (última linha):** digite dois números inteiros (`origem destino`) indicando os vértices entre os quais você quer descobrir a menor distância e visualizar a rota.

---

## Exemplo de Entrada e Saída Esperada

Entrada (`entrada.txt`):**
```text
4 5 1
0 1 3
0 3 7
1 2 2
2 3 1
3 0 2
0 3

Saída
=== Matriz de Menores Distancias ===
          0      1      2      3 
  0 |     0      3      5      6 
  1 |     5      0      2      3 
  2 |     3      6      0      1 
  3 |     2      5      7      0 

=== Consulta de Rota ===
Menor distancia de 0 para 3: 6
Caminho: 0 -> 1 -> 2 -> 3