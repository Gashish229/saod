#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graph.h"
#include "heap.h"

#define INF 1000000000

void dijkstra_matrix(const AdjMatrix *mat, int src, int *dist, int *prev);
void dijkstra_list(const AdjList *lst, int src, int *dist, int *prev);
void print_path(const int *dist, const int *prev, int src, int target);

#endif
