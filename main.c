#include <stdio.h>
#include "floyd_warshall.h"

int main() {
    int V, E, direcionado;

    // 1. Leitura das dimensões e tipo do grafo
    // Formato: <num_vertices> <num_arestas> <direcionado (1=sim, 0=nao)>
    if (scanf("%d %d %d", &V, &E, &direcionado) != 3) {
        printf("Erro na leitura do cabecalho do grafo.\n");
        return 1;
    }

    GrafoFW *g = criar_grafo(V);
    if (!g) {
        printf("Erro ao alocar memoria.\n");
        return 1;
    }

    // 2. Leitura das E arestas: <origem> <destino> <peso>
    for (int i = 0; i < E; i++) {
        int u, v, peso;
        if (scanf("%d %d %d", &u, &v, &peso) == 3) {
            adicionar_aresta(g, u, v, peso);
            if (!direcionado) {
                adicionar_aresta(g, v, u, peso);
            }
        }
    }

    // 3. Execução do algoritmo
    if (executar_floyd_warshall(g) == -1) {
        printf("\nAviso: O grafo contem um ciclo de peso negativo!\n");
        liberar_grafo(g);
        return 1;
    }

    // 4. Exibição da matriz completa
    imprimir_matriz_distancias(g);

    // 5. Leitura da consulta de caminho: <origem> <destino>
    int origem, destino;
    if (scanf("%d %d", &origem, &destino) == 2) {
        printf("\n=== Consulta de Rota ===\n");
        imprimir_caminho(g, origem, destino);
    }

    liberar_grafo(g);
    return 0;
}