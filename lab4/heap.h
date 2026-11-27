#ifndef HEAP_H
#define HEAP_H

struct heap_item {
    int v;
    int dist;
};

struct min_heap {
    int capacity;
    int size;
    int *pos;
    struct heap_item *array;
};

struct min_heap *heap_create(int capacity);
void heap_free(struct min_heap *h);
void heap_insert(struct min_heap *h, int v, int dist);
int heap_extract_min(struct min_heap *h, int *v, int *dist);
void heap_decrease_key(struct min_heap *h, int v, int new_dist);
int heap_is_empty(struct min_heap *h);
int heap_contains(struct min_heap *h, int v);

#endif
