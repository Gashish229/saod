#ifndef FIBHEAP_H
#define FIBHEAP_H

struct fibheap {
    int key;
    char *value;
    int degree;
    int mark;
    struct fibheap *parent;
    struct fibheap *child;
    struct fibheap *left;
    struct fibheap *right;
};

struct fibheap *fibheap_insert(struct fibheap *heap, int key, char *value);
struct fibheap *fibheap_min(struct fibheap *heap);
struct fibheap *fibheap_union(struct fibheap *heap1, struct fibheap *heap2);
struct fibheap *fibheap_extractmin(struct fibheap *heap);
struct fibheap *fibheap_decrease_key(struct fibheap *heap, struct fibheap *node, int newkey);
struct fibheap *fibheap_delete(struct fibheap *heap, int key);
struct fibheap *fibheap_find(struct fibheap *heap, int key);
void fibheap_free(struct fibheap *heap);

#endif
