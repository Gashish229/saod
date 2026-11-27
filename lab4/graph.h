#ifndef GRAPH_H
#define GRAPH_H

#include <stddef.h>

typedef struct AdjNode {
    int dest;
    int weight;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    int v;
    AdjNode **heads;
} AdjList;

typedef struct {
    int v;
    int *data;
} AdjMatrix;

AdjMatrix *matrix_create(int v);
void matrix_free(AdjMatrix *mat);
size_t matrix_memory(const AdjMatrix *mat);

AdjList *list_create(int v);
void list_add_edge(AdjList *lst, int src, int dest, int weight);
void list_free(AdjList *lst);
size_t list_memory(const AdjList *lst);

void make_grid_graphs(int rows, int cols, int undirected, int min_w, int max_w, AdjMatrix **mat, AdjList **lst);
void make_full_graphs(int v, int min_w, int max_w, AdjMatrix **mat, AdjList **lst);

#endif
