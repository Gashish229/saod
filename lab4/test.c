#include "dijkstra.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static void show_grid_5x5(const AdjMatrix *matrix) {
    const int rows = 5, cols = 5, total = 25;
    printf("\n");
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int u = r * cols + c;
            printf("[%2d]", u + 1);
            if (c + 1 < cols) {
                int w = matrix->data[u * total + (u + 1)];
                printf("--%d--", w);
            }
        }
        printf("\n");

        if (r + 1 < rows) {
            for (int c = 0; c < cols; c++) {
                printf("  |  ");
                if (c + 1 < cols) printf("    ");
            }
            printf("\n");

            for (int c = 0; c < cols; c++) {
                int u = r * cols + c;
                int w = matrix->data[u * total + (u + cols)];
                printf(" %2d  ", w);
                if (c + 1 < cols) printf("    ");
            }
            printf("\n");

            for (int c = 0; c < cols; c++) {
                printf("  |  ");
                if (c + 1 < cols) printf("    ");
            }
            printf("\n");
        }
    }
    printf("\n");
}

int main(void) {
    srand(77);

    const int N = 25;
    int d_matrix[N], p_matrix[N];
    int d_list[N], p_list[N];

    AdjMatrix *mat = NULL;
    AdjList *lst = NULL;

    // Построение графа-решетки 5х5 со случайными весами ребер от 1 до 9
    make_grid_graphs(5, 5, 1, 1, 9, &mat, &lst);
    show_grid_5x5(mat);

    // Поиск кратчайших путей алгоритмом Дейкстры от вершины 0 (в терминах пользователя - вершина 1)
    dijkstra_matrix(mat, 0, d_matrix, p_matrix);
    dijkstra_list(lst, 0, d_list, p_list);

    // Проверка совпадения результатов Дейкстры для матрицы и списка
    for (int v = 0; v < N; v++) {
        assert(d_matrix[v] == d_list[v]);
    }

    printf("Кратчайшие пути от вершины 1 ко всем остальным вершинам (1..25):\n");
    for (int v = 0; v < N; v++) {
        print_path(d_list, p_list, 0, v);

    }
    printf("---------------------------------------------------Матрица\n");

    for (int v = 0; v < N; v++) {
        print_path(d_matrix, p_matrix, 0, v);
    }
    matrix_free(mat);
    list_free(lst);
    return 0;
}
