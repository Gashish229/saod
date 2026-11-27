#ifndef MINHEAP_H
#define MINHEAP_H

struct minheap_node {
    int key;
    char *value;
};

struct minheap {
    int maxsize;
    int nnodes;
    int key;
    char *value;
    struct minheap_node *nodes;
};

struct minheap *minheap_create(int maxsize);
struct minheap *minheap_insert(struct minheap *heap, int key, char *value);
struct minheap *minheap_min(struct minheap *heap);
struct minheap *minheap_extractmin(struct minheap *heap);
struct minheap *minheap_decrease_key(struct minheap *heap, int key, int newkey);
struct minheap *minheap_delete(struct minheap *heap, int key);
void minheap_free(struct minheap *heap);

#endif
