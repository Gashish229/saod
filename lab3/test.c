#include "minheap.h"
#include "fibheap.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static void print_fib_roots(const struct fibheap *heap) {
    if (!heap) {
        printf("(пустая куча)\n");
        return;
    }
    const struct fibheap *curr = heap;
    printf("Список корней Фибоначчиевой кучи (min = %d):\n  ", heap->key);
    do {
        if (curr == heap) {
            printf("[%2d* deg=%d]", curr->key, curr->degree);
        } else {
            printf("[%2d  deg=%d]", curr->key, curr->degree);
        }
        if (curr->right != heap) {
            printf(" <--> ");
        }
        curr = curr->right;
    } while (curr != heap);
    printf("\n");
}

static void print_fib_tree(const struct fibheap *node, int depth) {
    if (!node) return;
    const struct fibheap *curr = node;
    do {
        for (int i = 0; i < depth; i++) {
            printf("       ");
        }
        printf("+-- (%2d) [deg=%d]\n", curr->key, curr->degree);
        if (curr->child) {
            print_fib_tree(curr->child, depth + 1);
        }
        curr = curr->right;
    } while (curr != node);
}

static void print_minheap(const struct minheap *heap) {
    if (!heap || heap->nnodes == 0) {
        printf("(пустая куча)\n");
        return;
    }
    printf("Массив бинарной кучи (N = %d, min = %d):\n  [ ", heap->nnodes, heap->nodes[0].key);
    for (int i = 0; i < heap->nnodes; i++) {
        printf("%d%s", heap->nodes[i].key, (i + 1 < heap->nnodes) ? ", " : " ]\n");
    }
}

int main(void) {
    // 15 ключей из лекционного примера (Кормен / слайды СибГУТИ 24-25)
    int keys[] = {22, 8, 21, 4, 17, 31, 7, 11, 9, 42, 15, 29, 34, 46, 37};
    int n = sizeof(keys) / sizeof(keys[0]);

    struct minheap *bin = minheap_create(n);
    struct fibheap *fib = NULL;

    printf("1. Вставка 15 ключей из лекции:\n   ");
    for (int i = 0; i < n; i++) {
        printf("%d ", keys[i]);
        bin = minheap_insert(bin, keys[i], NULL);
        fib = fibheap_insert(fib, keys[i], NULL);
    }
    printf("\n\n");

    print_minheap(bin);
    printf("\n");
    print_fib_roots(fib);
    printf("\n");

    // 1. Проверка минимума (должен быть 4)
    assert(bin->key == fib->key);
    assert(bin->key == 4);
    printf("--> Минимум до удаления: minheap = %d, fibheap = %d [assert OK]\n\n",
           bin->key, fib->key);

    // 2. Удаление минимума (DeleteMin / ExtractMin)
    printf("2. Удаление минимального элемента 4 (ExtractMin + Consolidate):\n");
    bin = minheap_extractmin(bin);
    fib = fibheap_extractmin(fib);

    assert(bin->key == fib->key);
    assert(bin->key == 7);
    printf("--> Новый минимум: minheap = %d, fibheap = %d [assert OK]\n\n",
           bin->key, fib->key);

    printf("Дерево Фибоначчиевой кучи после Consolidate:\n");
    print_fib_tree(fib, 0);
    printf("\n");
    print_fib_roots(fib);
    printf("\n");

    // 3. Уменьшение ключа (DecreaseKey)
    printf("3. Уменьшение ключа 46 -> 2 (DecreaseKey):\n");
    bin = minheap_decrease_key(bin, 46, 2);
    struct fibheap *node46 = fibheap_find(fib, 46);
    assert(node46 != NULL);
    fib = fibheap_decrease_key(fib, node46, 2);

    assert(bin->key == fib->key);
    assert(bin->key == 2);
    printf("--> Новый минимум после decrease_key: minheap = %d, fibheap = %d [assert OK]\n\n",
           bin->key, fib->key);

    // 4. Последовательное извлечение всех оставшихся элементов
    printf("4. Извлечение оставшихся %d элементов в порядке возрастания:\n", bin->nnodes);
    int step = 1;
    while (bin->nnodes > 0 && fib != NULL) {
        int m_bin = bin->key;
        int m_fib = fib->key;
        assert(m_bin == m_fib);

        printf("   Шаг %2d: извлечен min = %2d (minheap = %2d, fibheap = %2d)\n",
               step++, m_bin, m_bin, m_fib);

        bin = minheap_extractmin(bin);
        fib = fibheap_extractmin(fib);
    }
    assert(bin->nnodes == 0);
    assert(fib == NULL);

    minheap_free(bin);
    fibheap_free(fib);

    return 0;
}
