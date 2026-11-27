#include "heap.h"
#include <stdlib.h>

struct min_heap *heap_create(int capacity) {
    struct min_heap *h = malloc(sizeof(struct min_heap));
    h->capacity = capacity;
    h->size = 0;
    h->pos = malloc(sizeof(int) * capacity);
    for (int i = 0; i < capacity; i++) {
        h->pos[i] = -1;
    }
    h->array = malloc(sizeof(struct heap_item) * capacity);
    return h;
}

void heap_free(struct min_heap *h) {
    if (!h) return;
    free(h->pos);
    free(h->array);
    free(h);
}

static void swap_nodes(struct min_heap *h, int i, int j) {
    struct heap_item tmp = h->array[i];
    h->array[i] = h->array[j];
    h->array[j] = tmp;

    h->pos[h->array[i].v] = i;
    h->pos[h->array[j].v] = j;
}

static void sift_up(struct min_heap *h, int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (h->array[idx].dist < h->array[parent].dist) {
            swap_nodes(h, idx, parent);
            idx = parent;
        } else {
            break;
        }
    }
}

static void sift_down(struct min_heap *h, int idx) {
    while (2 * idx + 1 < h->size) {
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        int smallest = idx;

        if (h->array[left].dist < h->array[smallest].dist) {
            smallest = left;
        }
        if (right < h->size && h->array[right].dist < h->array[smallest].dist) {
            smallest = right;
        }

        if (smallest != idx) {
            swap_nodes(h, idx, smallest);
            idx = smallest;
        } else {
            break;
        }
    }
}

void heap_insert(struct min_heap *h, int v, int dist) {
    int idx = h->size++;
    h->array[idx].v = v;
    h->array[idx].dist = dist;
    h->pos[v] = idx;
    sift_up(h, idx);
}

int heap_extract_min(struct min_heap *h, int *v, int *dist) {
    if (h->size == 0) return 0;

    struct heap_item root = h->array[0];
    *v = root.v;
    *dist = root.dist;

    h->pos[root.v] = -1;

    h->size--;
    if (h->size > 0) {
        h->array[0] = h->array[h->size];
        h->pos[h->array[0].v] = 0;
        sift_down(h, 0);
    }
    return 1;
}

void heap_decrease_key(struct min_heap *h, int v, int new_dist) {
    int idx = h->pos[v];
    if (idx != -1 && new_dist < h->array[idx].dist) {
        h->array[idx].dist = new_dist;
        sift_up(h, idx);
    }
}

int heap_is_empty(struct min_heap *h) {
    return h->size == 0;
}

int heap_contains(struct min_heap *h, int v) {
    return (h->pos[v] != -1);
}
