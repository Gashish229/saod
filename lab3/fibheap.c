#include "fibheap.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static struct fibheap *fibheap_create_node(int key, char *value) {
    struct fibheap *node = malloc(sizeof(struct fibheap));
    if (!node) return NULL;
    node->key = key;
    node->value = value ? strdup(value) : NULL;
    node->degree = 0;
    node->mark = 0;
    node->parent = NULL;
    node->child = NULL;
    node->left = node;
    node->right = node;
    return node;
}

struct fibheap *fibheap_insert(struct fibheap *heap, int key, char *value) {
    struct fibheap *node = fibheap_create_node(key, value);
    if (!heap) {
        return node;
    }

    node->right = heap->right;
    node->left = heap;
    heap->right->left = node;
    heap->right = node;

    if (node->key < heap->key) {
        heap = node;
    }
    return heap;
}

struct fibheap *fibheap_min(struct fibheap *heap) {
    return heap;
}

struct fibheap *fibheap_union(struct fibheap *heap1, struct fibheap *heap2) {
    if (!heap1) return heap2;
    if (!heap2) return heap1;

    struct fibheap *h1_right = heap1->right;
    struct fibheap *h2_left = heap2->left;

    heap1->right = heap2;
    heap2->left = heap1;
    h1_right->left = h2_left;
    h2_left->right = h1_right;

    return (heap1->key < heap2->key) ? heap1 : heap2;
}

static void fibheap_link(struct fibheap *y, struct fibheap *x) {
    y->left->right = y->right;
    y->right->left = y->left;

    y->parent = x;
    y->mark = 0;

    if (x->child == NULL) {
        x->child = y;
        y->left = y;
        y->right = y;
    } else {
        y->right = x->child->right;
        y->left = x->child;
        x->child->right->left = y;
        x->child->right = y;
    }
    x->degree++;
}

static struct fibheap *fibheap_consolidate(struct fibheap *heap) {
    if (!heap) return NULL;

    int num_roots = 0;
    struct fibheap *curr = heap;
    do {
        num_roots++;
        curr = curr->right;
    } while (curr != heap);

    struct fibheap **root_array = malloc(sizeof(struct fibheap *) * num_roots);
    curr = heap;
    for (int i = 0; i < num_roots; i++) {
        root_array[i] = curr;
        curr = curr->right;
    }

    struct fibheap *A[64] = {NULL};

    for (int i = 0; i < num_roots; i++) {
        struct fibheap *x = root_array[i];
        int d = x->degree;
        while (d < 64 && A[d] != NULL) {
            struct fibheap *y = A[d];
            if (x->key > y->key) {
                struct fibheap *tmp = x;
                x = y;
                y = tmp;
            }
            fibheap_link(y, x);
            A[d] = NULL;
            d++;
        }
        if (d < 64) {
            A[d] = x;
        }
    }
    free(root_array);

    heap = NULL;
    for (int i = 0; i < 64; i++) {
        if (A[i] != NULL) {
            A[i]->parent = NULL;
            A[i]->left = A[i];
            A[i]->right = A[i];
            if (heap == NULL) {
                heap = A[i];
            } else {
                A[i]->right = heap->right;
                A[i]->left = heap;
                heap->right->left = A[i];
                heap->right = A[i];
                if (A[i]->key < heap->key) {
                    heap = A[i];
                }
            }
        }
    }
    return heap;
}

struct fibheap *fibheap_extractmin(struct fibheap *heap) {
    if (!heap) return NULL;

    struct fibheap *z = heap;

    if (z->child != NULL) {
        struct fibheap *c = z->child;
        do {
            c->parent = NULL;
            c = c->right;
        } while (c != z->child);

        struct fibheap *z_right = z->right;
        struct fibheap *c_left = z->child->left;

        z->right = z->child;
        z->child->left = z;
        c_left->right = z_right;
        z_right->left = c_left;
    }

    if (z->right == z) {
        if (z->value) free(z->value);
        free(z);
        return NULL;
    }

    z->left->right = z->right;
    z->right->left = z->left;
    struct fibheap *new_min = z->right;

    if (z->value) free(z->value);
    free(z);

    return fibheap_consolidate(new_min);
}

static void fibheap_cut(struct fibheap **heap, struct fibheap *x, struct fibheap *y) {
    if (x->right == x) {
        y->child = NULL;
    } else {
        if (y->child == x) {
            y->child = x->right;
        }
        x->left->right = x->right;
        x->right->left = x->left;
    }
    y->degree--;

    x->parent = NULL;
    x->mark = 0;

    x->right = (*heap)->right;
    x->left = *heap;
    (*heap)->right->left = x;
    (*heap)->right = x;
}

static void fibheap_cascading_cut(struct fibheap **heap, struct fibheap *y) {
    struct fibheap *z = y->parent;
    if (z != NULL) {
        if (y->mark == 0) {
            y->mark = 1;
        } else {
            fibheap_cut(heap, y, z);
            fibheap_cascading_cut(heap, z);
        }
    }
}

struct fibheap *fibheap_decrease_key(struct fibheap *heap, struct fibheap *node, int newkey) {
    if (!node || !heap || newkey > node->key) return heap;

    node->key = newkey;
    struct fibheap *y = node->parent;

    if (y != NULL && node->key < y->key) {
        fibheap_cut(&heap, node, y);
        fibheap_cascading_cut(&heap, y);
    }

    if (node->key < heap->key) {
        heap = node;
    }
    return heap;
}

struct fibheap *fibheap_find(struct fibheap *heap, int key) {
    if (!heap) return NULL;
    struct fibheap *curr = heap;
    do {
        if (curr->key == key) return curr;
        if (curr->child != NULL) {
            struct fibheap *res = fibheap_find(curr->child, key);
            if (res != NULL) return res;
        }
        curr = curr->right;
    } while (curr != heap);
    return NULL;
}

struct fibheap *fibheap_delete(struct fibheap *heap, int key) {
    struct fibheap *node = fibheap_find(heap, key);
    if (!node) return heap;
    heap = fibheap_decrease_key(heap, node, INT_MIN);
    heap = fibheap_extractmin(heap);
    return heap;
}

void fibheap_free(struct fibheap *heap) {
    if (!heap) return;
    struct fibheap *curr = heap;
    do {
        struct fibheap *next = curr->right;
        if (curr->child) {
            fibheap_free(curr->child);
        }
        if (curr->value) {
            free(curr->value);
        }
        free(curr);
        curr = next;
    } while (curr != heap);
}
