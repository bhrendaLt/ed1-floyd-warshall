#include <stdio.h>
#include "floyd_warshall.h"

int main() {
    int V, E, direcionado;

    if (scanf("%d %d %d", &V, &E, &direcionado) != 3) {
        printf("Erro na leitura do cabecalho do grafo.\n");
        return 1;
    }

    GrafoFW *g = criar_grafo(V);
    if (!g) {
        printf("Erro ao alocar memoria.\n");
        return 1;
    }

    for (int i = 0; i < E; i++) {
        int u, v, peso;
        if (scanf("%d %d %d", &u, &v, &peso) == 3) {
            adicionar_aresta(g, u, v, peso);
            if (!direcionado) {
                adicionar_aresta(g, v, u, peso);
            }
        }
    }

    if (executar_floyd_warshall(g) == -1) {
        printf("\nAviso: O grafo contem um ciclo de peso negativo!\n");
        liberar_grafo(g);
        return 1;
    }

    imprimir_matriz_distancias(g);

    int origem, destino;
    if (scanf("%d %d", &origem, &destino) == 2) {
        printf("\n=== Consulta de Rota ===\n");
        imprimir_caminho(g, origem, destino);
    }

    liberar_grafo(g);
    return 0;
}
