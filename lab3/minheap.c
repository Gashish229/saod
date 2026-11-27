#include "minheap.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>

struct minheap *minheap_create(int maxsize) {
    struct minheap *heap = malloc(sizeof(struct minheap));
    if (!heap) return NULL;
    if (maxsize <= 0) maxsize = 64;
    heap->maxsize = maxsize;
    heap->nnodes = 0;
    heap->key = 0;
    heap->value = NULL;
    heap->nodes = malloc(sizeof(struct minheap_node) * maxsize);
    return heap;
}

static void update_min_fields(struct minheap *heap) {
    if (heap && heap->nnodes > 0) {
        heap->key = heap->nodes[0].key;
        heap->value = heap->nodes[0].value;
    } else if (heap) {
        heap->key = 0;
        heap->value = NULL;
    }
}

static void sift_up(struct minheap *heap, int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap->nodes[parent].key > heap->nodes[i].key) {
            struct minheap_node tmp = heap->nodes[parent];
            heap->nodes[parent] = heap->nodes[i];
            heap->nodes[i] = tmp;
            i = parent;
        } else {
            break;
        }
    }
}

static void sift_down(struct minheap *heap, int i) {
    while (2 * i + 1 < heap->nnodes) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (heap->nodes[left].key < heap->nodes[smallest].key) {
            smallest = left;
        }
        if (right < heap->nnodes && heap->nodes[right].key < heap->nodes[smallest].key) {
            smallest = right;
        }

        if (smallest != i) {
            struct minheap_node tmp = heap->nodes[i];
            heap->nodes[i] = heap->nodes[smallest];
            heap->nodes[smallest] = tmp;
            i = smallest;
        } else {
            break;
        }
    }
}

struct minheap *minheap_insert(struct minheap *heap, int key, char *value) {
    if (!heap) {
        heap = minheap_create(64);
    }
    if (heap->nnodes >= heap->maxsize) {
        heap->maxsize *= 2;
        heap->nodes = realloc(heap->nodes, sizeof(struct minheap_node) * heap->maxsize);
    }

    int i = heap->nnodes++;
    heap->nodes[i].key = key;
    heap->nodes[i].value = value ? strdup(value) : NULL;

    sift_up(heap, i);
    update_min_fields(heap);
    return heap;
}

struct minheap *minheap_min(struct minheap *heap) {
    if (!heap || heap->nnodes == 0) return NULL;
    update_min_fields(heap);
    return heap;
}

struct minheap *minheap_extractmin(struct minheap *heap) {
    if (!heap || heap->nnodes == 0) return heap;

    if (heap->nodes[0].value) {
        free(heap->nodes[0].value);
    }

    heap->nnodes--;
    if (heap->nnodes > 0) {
        heap->nodes[0] = heap->nodes[heap->nnodes];
        sift_down(heap, 0);
    }

    update_min_fields(heap);
    return heap;
}

struct minheap *minheap_decrease_key(struct minheap *heap, int key, int newkey) {
    if (!heap || heap->nnodes == 0 || newkey > key) return heap;

    for (int i = 0; i < heap->nnodes; i++) {
        if (heap->nodes[i].key == key) {
            heap->nodes[i].key = newkey;
            sift_up(heap, i);
            break;
        }
    }

    update_min_fields(heap);
    return heap;
}

struct minheap *minheap_delete(struct minheap *heap, int key) {
    if (!heap || heap->nnodes == 0) return heap;
    // Механизм удаления как в фибоначчиевой куче: уменьшение ключа до INT_MIN и extractmin
    heap = minheap_decrease_key(heap, key, INT_MIN);
    heap = minheap_extractmin(heap);
    return heap;
}

void minheap_free(struct minheap *heap) {
    if (!heap) return;
    for (int i = 0; i < heap->nnodes; i++) {
        if (heap->nodes[i].value) {
            free(heap->nodes[i].value);
        }
    }
    free(heap->nodes);
    free(heap);
}
