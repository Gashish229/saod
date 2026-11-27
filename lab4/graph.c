#include "graph.h"
#include <stdlib.h>

AdjMatrix *matrix_create(int v) {
    AdjMatrix *mat = malloc(sizeof(AdjMatrix));
    mat->v = v;
    mat->data = calloc(v * v, sizeof(int));
    return mat;
}

void matrix_free(AdjMatrix *mat) {
    if (!mat) return;
    free(mat->data);
    free(mat);
}

size_t matrix_memory(const AdjMatrix *mat) {
    if (!mat) return 0;
    return sizeof(AdjMatrix) + sizeof(int) * mat->v * mat->v;
}

AdjList *list_create(int v) {
    AdjList *lst = malloc(sizeof(AdjList));
    lst->v = v;
    lst->heads = calloc(v, sizeof(AdjNode *));
    return lst;
}

void list_add_edge(AdjList *lst, int src, int dest, int weight) {
    AdjNode *node = malloc(sizeof(AdjNode));
    node->dest = dest;
    node->weight = weight;
    node->next = lst->heads[src];
    lst->heads[src] = node;
}

void list_free(AdjList *lst) {
    if (!lst) return;
    for (int i = 0; i < lst->v; i++) {
        AdjNode *curr = lst->heads[i];
        while (curr) {
            AdjNode *next = curr->next;
            free(curr);
            curr = next;
        }
    }
    free(lst->heads);
    free(lst);
}

size_t list_memory(const AdjList *lst) {
    if (!lst) return 0;
    size_t mem = sizeof(AdjList) + sizeof(AdjNode *) * lst->v;
    for (int i = 0; i < lst->v; i++) {
        AdjNode *curr = lst->heads[i];
        while (curr) {
            mem += sizeof(AdjNode);
            curr = curr->next;
        }
    }
    return mem;
}

void make_grid_graphs(int rows, int cols, int undirected, int min_w, int max_w, AdjMatrix **mat, AdjList **lst) {
    int V = rows * cols;
    if (mat) *mat = matrix_create(V);
    if (lst) *lst = list_create(V);

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int u = r * cols + c;

            // Сосед справа
            if (c + 1 < cols) {
                int to = r * cols + (c + 1);
                int w = (min_w == max_w) ? min_w : (rand() % (max_w - min_w + 1) + min_w);
                if (mat && *mat) {
                    (*mat)->data[u * V + to] = w;
                    if (undirected) (*mat)->data[to * V + u] = w;
                }
                if (lst && *lst) {
                    list_add_edge(*lst, u, to, w);
                    if (undirected) list_add_edge(*lst, to, u, w);
                }
            }

            // Сосед снизу
            if (r + 1 < rows) {
                int to = (r + 1) * cols + c;
                int w = (min_w == max_w) ? min_w : (rand() % (max_w - min_w + 1) + min_w);
                if (mat && *mat) {
                    (*mat)->data[u * V + to] = w;
                    if (undirected) (*mat)->data[to * V + u] = w;
                }
                if (lst && *lst) {
                    list_add_edge(*lst, u, to, w);
                    if (undirected) list_add_edge(*lst, to, u, w);
                }
            }
        }
    }
}

void make_full_graphs(int v, int min_w, int max_w, AdjMatrix **mat, AdjList **lst) {
    if (mat) *mat = matrix_create(v);
    if (lst) *lst = list_create(v);

    for (int i = 0; i < v; i++) {
        for (int j = i + 1; j < v; j++) {
            int w = (min_w == max_w) ? min_w : (rand() % (max_w - min_w + 1) + min_w);
            if (mat && *mat) {
                (*mat)->data[i * v + j] = w;
                (*mat)->data[j * v + i] = w;
            }
            if (lst && *lst) {
                list_add_edge(*lst, i, j, w);
                list_add_edge(*lst, j, i, w);
            }
        }
    }
}
