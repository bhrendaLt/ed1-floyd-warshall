#ifndef FLOYD_WARSHALL_H
#define FLOYD_WARSHALL_H

#define INF 1000000000 // Valor seguro para evitar overflow na soma INF + INF

typedef struct {
    int num_vertices;
    int **dist; 
    int **next; 
} GrafoFW;

GrafoFW* criar_grafo(int num_vertices);

void adicionar_aresta(GrafoFW *g, int u, int v, int peso);

int executar_floyd_warshall(GrafoFW *g);

void imprimir_matriz_distancias(const GrafoFW *g);

void imprimir_caminho(const GrafoFW *g, int origem, int destino);

void liberar_grafo(GrafoFW *g);

#endif
