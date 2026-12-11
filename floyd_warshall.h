#ifndef FLOYD_WARSHALL_H
#define FLOYD_WARSHALL_H

#define INF 1000000000 // Valor seguro para evitar overflow na soma INF + INF

typedef struct {
    int num_vertices;
    int **dist; // Matriz de menores distâncias
    int **next; // Matriz para reconstrução do caminho
} GrafoFW;

// Cria e inicializa o TAD do grafo com V vértices
GrafoFW* criar_grafo(int num_vertices);

// Adiciona uma aresta direcionada de u para v com determinado peso
void adicionar_aresta(GrafoFW *g, int u, int v, int peso);

// Executa o algoritmo de Floyd-Warshall
// Retorna 0 se concluído com sucesso, ou -1 se houver ciclo negativo
int executar_floyd_warshall(GrafoFW *g);

// Imprime a matriz de menores distâncias
void imprimir_matriz_distancias(const GrafoFW *g);

// Imprime o menor caminho entre origem e destino
void imprimir_caminho(const GrafoFW *g, int origem, int destino);

// Libera toda a memória alocada pelo TAD
void liberar_grafo(GrafoFW *g);

#endif