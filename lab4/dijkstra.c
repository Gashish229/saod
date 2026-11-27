#include "dijkstra.h"
#include <stdio.h>
#include <stdlib.h>

void dijkstra_matrix(const AdjMatrix *mat, int src, int *dist, int *prev) {
    int v = mat->v;
    struct min_heap *h = heap_create(v);

    for (int i = 0; i < v; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[src] = 0;

    for (int i = 0; i < v; i++) {
        heap_insert(h, i, dist[i]);
    }
    //Сложность для матрицы vlogv + v^2 * logv = vlogv(1 + v) = logv(v + v^2)
    while (!heap_is_empty(h)) { //v
        int u, d;
        heap_extract_min(h, &u, &d); //logv

        if (dist[u] == INF) break;

        for (int i = 0; i < v; i++) { //v^2
            int w = mat->data[u * v + i];
            if (w > 0 && heap_contains(h, i)) {
                if (dist[u] + w < dist[i]) { 
                    dist[i] = dist[u] + w;
                    prev[i] = u;
                    heap_decrease_key(h, i, dist[i]); //logv
                }
            }
        }
    }                    

    heap_free(h);
}

void dijkstra_list(const AdjList *lst, int src, int *dist, int *prev) {
    int v = lst->v;
    struct min_heap *h = heap_create(v);

    for (int i = 0; i < v; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[src] = 0;

    for (int i = 0; i < v; i++) {
        heap_insert(h, i, dist[i]);
    }
    //Сложность для списка VlogV + ElogV
    while (!heap_is_empty(h)) { // v
        int u, d;
        heap_extract_min(h, &u, &d); //log v -> v * log v

        if (dist[u] == INF) break;

        AdjNode *edge = lst->heads[u];
        while (edge) { // e
            int to = edge->dest;
            int w = edge->weight;

            if (heap_contains(h, to)) {
                if (dist[u] + w < dist[to]) {
                    dist[to] = dist[u] + w;
                    prev[to] = u;
                    heap_decrease_key(h, to, dist[to]); //log v
                }
            }
            edge = edge->next; 
        }
    }

    heap_free(h);
}

void print_path(const int *dist, const int *prev, int src, int target) {
    if (dist[target] == INF) {
        printf("Кратчайший путь от %2d до %2d: недостижима\n", src + 1, target + 1);
        return;
    }

    int path[1000];
    int count = 0;
    int curr = target;

    while (curr != -1) {
        path[count++] = curr;
        if (curr == src) break;
        curr = prev[curr];
    }

    printf("Кратчайший путь от %2d до %2d (длина = %2d): ", src + 1, target + 1, dist[target]);
    for (int i = count - 1; i >= 0; i--) {
        printf("%d", path[i] + 1);
        if (i > 0) printf(" -> ");
    }
    printf("\n");
}
