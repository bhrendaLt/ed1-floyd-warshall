#include <stdio.h>
#include <stdlib.h>
#include "floyd_warshall.h"

GrafoFW* criar_grafo(int num_vertices) {
    GrafoFW *g = (GrafoFW*) malloc(sizeof(GrafoFW));
    if (!g) return NULL;

    g->num_vertices = num_vertices;
    g->dist = (int**) malloc(num_vertices * sizeof(int*));
    g->next = (int**) malloc(num_vertices * sizeof(int*));

    for (int i = 0; i < num_vertices; i++) {
        g->dist[i] = (int*) malloc(num_vertices * sizeof(int));
        g->next[i] = (int*) malloc(num_vertices * sizeof(int));
        for (int j = 0; j < num_vertices; j++) {
            if (i == j) {
                g->dist[i][j] = 0;
                g->next[i][j] = i;
            } else {
                g->dist[i][j] = INF;
                g->next[i][j] = -1;
            }
        }
    }
    return g;
}

void adicionar_aresta(GrafoFW *g, int u, int v, int peso) {
    if (!g || u < 0 || u >= g->num_vertices || v < 0 || v >= g->num_vertices) return;
    
    // Caso existam múltiplas arestas entre u e v, mantém a de menor peso
    if (peso < g->dist[u][v]) {
        g->dist[u][v] = peso;
        g->next[u][v] = v;
    }
}

int executar_floyd_warshall(GrafoFW *g) {
    if (!g) return -1;
    int V = g->num_vertices;

    // Programação Dinâmica: testa cada vértice k como intermediário
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                // Evita soma com infinito para não ocorrer overflow
                if (g->dist[i][k] != INF && g->dist[k][j] != INF) {
                    if (g->dist[i][k] + g->dist[k][j] < g->dist[i][j]) {
                        g->dist[i][j] = g->dist[i][k] + g->dist[k][j];
                        g->next[i][j] = g->next[i][k];
                    }
                }
            }
        }
    }

    // Verifica existência de ciclo negativo (diagonal principal < 0)
    for (int i = 0; i < V; i++) {
        if (g->dist[i][i] < 0) {
            return -1;
        }
    }

    return 0;
}

void imprimir_matriz_distancias(const GrafoFW *g) {
    if (!g) return;
    int V = g->num_vertices;

    printf("\n=== Matriz de Menores Distancias ===\n     ");
    for (int j = 0; j < V; j++) {
        printf("%6d ", j);
    }
    printf("\n");

    for (int i = 0; i < V; i++) {
        printf("%3d |", i);
        for (int j = 0; j < V; j++) {
            if (g->dist[i][j] == INF) {
                printf("   INF ");
            } else {
                printf("%6d ", g->dist[i][j]);
            }
        }
        printf("\n");
    }
}

void imprimir_caminho(const GrafoFW *g, int origem, int destino) {
    if (!g || origem < 0 || origem >= g->num_vertices || destino < 0 || destino >= g->num_vertices) {
        printf("Vertices invalidos.\n");
        return;
    }

    if (g->next[origem][destino] == -1) {
        printf("Nao existe caminho entre %d e %d.\n", origem, destino);
        return;
    }

    printf("Menor distancia de %d para %d: %d\n", origem, destino, g->dist[origem][destino]);
    printf("Caminho: %d", origem);

    int atual = origem;
    while (atual != destino) {
        atual = g->next[atual][destino];
        printf(" -> %d", atual);
    }
    printf("\n");
}

void liberar_grafo(GrafoFW *g) {
    if (!g) return;
    for (int i = 0; i < g->num_vertices; i++) {
        free(g->dist[i]);
        free(g->next[i]);
    }
    free(g->dist);
    free(g->next);
    free(g);
}