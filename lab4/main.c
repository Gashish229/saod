#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include "graph.h"
#include "dijkstra.h"

static double wtime() {
    struct timeval t;
    gettimeofday(&t, NULL);
    return (double)t.tv_sec + (double)t.tv_usec * 1E-6;
}

int main() {
    srand(12345);
    int V_final = 900;
    int src = 0;

    printf("=== Лабораторная работа 4: Алгоритм Дейкстры ===\n\n");
    printf("Параметры эксперимента: V = %d, Стартовая вершина: %d\n\n", V_final, src + 1);

    int *dist = malloc(sizeof(int) * V_final);
    int *prev = malloc(sizeof(int) * V_final);

    // 1. Полный граф (900 вершин)
    AdjMatrix *fm = NULL;
    AdjList *fa = NULL;
    make_full_graphs(V_final, 20, 100, &fm, &fa);

    dijkstra_matrix(fm, src, dist, prev);
    printf("--- Путь на полном графе (900 вершин) ---\n");
    print_path(dist, prev, src, V_final - 1);
    matrix_free(fm);
    list_free(fa);

    // 2. Граф-решетка 30х30 (единичные веса = 1)
    AdjMatrix *gm = NULL;
    AdjList *ga = NULL;
    make_grid_graphs(30, 30, 1, 1, 1, &gm, &ga);

    dijkstra_list(ga, src, dist, prev);
    printf("\n--- Путь на графе-решетке 30х30 (единичные веса = 1) ---\n");
    print_path(dist, prev, src, V_final - 1);
    matrix_free(gm);
    list_free(ga);

    // 3. Граф-решетка 30х30 (случайные веса [20; 100])
    AdjMatrix *gmr = NULL;
    AdjList *gar = NULL;
    make_grid_graphs(30, 30, 1, 20, 100, &gmr, &gar);

    dijkstra_list(gar, src, dist, prev);
    printf("\n--- Путь на графе-решетке 30х30 (случайные веса [20; 100]) ---\n");
    print_path(dist, prev, src, V_final - 1);
    matrix_free(gmr);
    list_free(gar);

    free(dist);
    free(prev);

    // 4. Серия измерений для построения графиков масштабируемости (V от 100 до 900)
    int grid_dims[] = {10, 15, 20, 25, 30};
    int num_pts = sizeof(grid_dims) / sizeof(grid_dims[0]);

    printf("\n=== РЕЗУЛЬТАТЫ СЕРИИ ЭКСПЕРИМЕНТОВ (МАСШТАБИРУЕМОСТЬ) ===\n");
    printf("Таблица 1. Время работы алгоритма Дейкстры (мс)\n");
    printf("#\tV\tFull_Matrix(ms)\tFull_Adj(ms)\tGrid_Matrix(ms)\tGrid_Adj(ms)\n");

    double t_full_mat[5], t_full_adj[5], t_grid_mat[5], t_grid_adj[5];
    double m_full_mat[5], m_full_adj[5], m_grid_mat[5], m_grid_adj[5];
    int v_sizes[5];

    for (int p = 0; p < num_pts; p++) {
        int dim = grid_dims[p];
        int v = dim * dim;
        v_sizes[p] = v;

        int *d = malloc(sizeof(int) * v);
        int *pr = malloc(sizeof(int) * v);

        // Полный граф
        AdjMatrix *mat_full = NULL;
        AdjList *lst_full = NULL;
        make_full_graphs(v, 20, 100, &mat_full, &lst_full);

        m_full_mat[p] = matrix_memory(mat_full) / 1024.0;
        m_full_adj[p] = list_memory(lst_full) / 1024.0;

        double t0 = wtime();
        int iters_full = (v <= 400) ? 5 : 1;
        for (int i = 0; i < iters_full; i++) dijkstra_matrix(mat_full, src, d, pr);
        t_full_mat[p] = ((wtime() - t0) / iters_full) * 1000.0;

        t0 = wtime();
        for (int i = 0; i < iters_full; i++) dijkstra_list(lst_full, src, d, pr);
        t_full_adj[p] = ((wtime() - t0) / iters_full) * 1000.0;

        matrix_free(mat_full);
        list_free(lst_full);

        // Решетка
        AdjMatrix *mat_grid = NULL;
        AdjList *lst_grid = NULL;
        make_grid_graphs(dim, dim, 1, 1, 1, &mat_grid, &lst_grid);

        m_grid_mat[p] = matrix_memory(mat_grid) / 1024.0;
        m_grid_adj[p] = list_memory(lst_grid) / 1024.0;

        int iters_grid = 20;
        t0 = wtime();
        for (int i = 0; i < iters_grid; i++) dijkstra_matrix(mat_grid, src, d, pr);
        t_grid_mat[p] = ((wtime() - t0) / iters_grid) * 1000.0;

        t0 = wtime();
        for (int i = 0; i < iters_grid; i++) dijkstra_list(lst_grid, src, d, pr);
        t_grid_adj[p] = ((wtime() - t0) / iters_grid) * 1000.0;

        matrix_free(mat_grid);
        list_free(lst_grid);
        free(d);
        free(pr);

        printf("%d\t%d\t%.4f\t\t%.4f\t\t%.4f\t\t%.4f\n",
               p + 1, v, t_full_mat[p], t_full_adj[p], t_grid_mat[p], t_grid_adj[p]);
    }

    printf("\nТаблица 2. Потребление памяти графом (КБ)\n");
    printf("#\tV\tFull_Matrix(KB)\tFull_Adj(KB)\tGrid_Matrix(KB)\tGrid_Adj(KB)\n");
    for (int p = 0; p < num_pts; p++) {
        printf("%d\t%d\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n",
               p + 1, v_sizes[p], m_full_mat[p], m_full_adj[p], m_grid_mat[p], m_grid_adj[p]);
    }

    return 0;
}
