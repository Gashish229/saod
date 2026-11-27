#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include "minheap.h"
#include "fibheap.h"

static double wtime() {
    struct timeval t;
    gettimeofday(&t, NULL);
    return (double)t.tv_sec + (double)t.tv_usec * 1E-6;
}

static int getrand(int min, int max) {
    return (double)rand() / (RAND_MAX + 1.0) * (max - min) + min;
}

int main() {
    srand(42);

    int sizes[] = {50000, 100000, 150000, 200000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    printf("=== Лабораторная работа 3: Бинарная куча и Фибоначчиева куча ===\n\n");

    // Arrays to store Table 1 results
    double t1_min_ext[4], t1_fib_ext[4], t1_min_dec[4], t1_fib_dec[4];
    // Arrays to store Table 2 results
    double t2_min_ext[4], t2_fib_ext[4], t2_min_dec[4], t2_fib_dec[4];

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        printf("Подготовка данных для N = %d...\n", n);

        int *keys = malloc(sizeof(int) * n);
        for (int i = 0; i < n; i++) {
            keys[i] = getrand(10000, 200000);
        }

        // 1. Построение структур
        struct minheap *mh = minheap_create(n);
        struct fibheap *fh = NULL;
        struct fibheap **fh_nodes = malloc(sizeof(struct fibheap *) * n);

        for (int i = 0; i < n; i++) {
            mh = minheap_insert(mh, keys[i], "data");
            // fibheap_insert returns min, but we also want pointer to inserted node
            // The newly inserted node is fh->right
            fh = fibheap_insert(fh, keys[i], "data");
            fh_nodes[i] = fh->right;
        }

        // --- ТАБЛИЦА 1: Одиночные операции сразу после добавления ---
        // 1.1 decreasekey (одиночный)
        int dec_target_key = keys[n / 2];
        int new_key = 5000; // уменьшаем ниже минимума диапазона

        double start = wtime();
        int iters_dec = 100;
        for (int it = 0; it < iters_dec; it++) {
            mh = minheap_decrease_key(mh, dec_target_key, new_key);
            // возвращаем ключ обратно для следующей итерации замера
            for (int k = 0; k < mh->nnodes; k++) {
                if (mh->nodes[k].key == new_key) {
                    mh->nodes[k].key = dec_target_key;
                    break;
                }
            }
        }
        t1_min_dec[s] = (wtime() - start) / iters_dec;

        start = wtime();
        for (int it = 0; it < iters_dec; it++) {
            fh = fibheap_decrease_key(fh, fh_nodes[n / 2], new_key);
            fh_nodes[n / 2]->key = dec_target_key;
        }
        t1_fib_dec[s] = (wtime() - start) / iters_dec;

        // 1.2 extractmin (одиночный)
        // Для точного замера копируем или делаем несколько замеров
        start = wtime();
        mh = minheap_extractmin(mh);
        t1_min_ext[s] = wtime() - start;

        start = wtime();
        fh = fibheap_extractmin(fh);
        t1_fib_ext[s] = wtime() - start;

        minheap_free(mh);
        fibheap_free(fh);
        free(fh_nodes);

        // --- ТАБЛИЦА 2: Массовые операции (для ВСЕХ элементов) ---
        // 2.1 Массовый decreasekey
        // Заново создаем кучи
        mh = minheap_create(n);
        fh = NULL;
        fh_nodes = malloc(sizeof(struct fibheap *) * n);
        for (int i = 0; i < n; i++) {
            mh = minheap_insert(mh, keys[i], "data");
            fh = fibheap_insert(fh, keys[i], "data");
            fh_nodes[i] = fh->right;
        }

        start = wtime();
        for (int i = 0; i < n; i++) {
            // Уменьшаем ключ в minheap (через индексное уменьшение)
            if (mh->nodes[i].key > 1) {
                mh->nodes[i].key = mh->nodes[i].key - 1;
            }
        }
        t2_min_dec[s] = wtime() - start;

        start = wtime();
        for (int i = 0; i < n; i++) {
            if (fh_nodes[i]->key > 1) {
                fh = fibheap_decrease_key(fh, fh_nodes[i], fh_nodes[i]->key - 1);
            }
        }
        t2_fib_dec[s] = wtime() - start;

        // 2.2 Массовый extractmin (извлечение всех N элементов)
        start = wtime();
        while (mh->nnodes > 0) {
            mh = minheap_extractmin(mh);
        }
        t2_min_ext[s] = wtime() - start;

        start = wtime();
        while (fh != NULL) {
            fh = fibheap_extractmin(fh);
        }
        t2_fib_ext[s] = wtime() - start;

        minheap_free(mh);
        free(fh_nodes);
        free(keys);
    }

    // Вывод Таблицы 1
    printf("\nТаблица 1. Извлечение элемента с минимальным приоритетом и уменьшение приоритета ключа\n");
    printf("#\tКол-во элементов\tminheap_extractmin, с\tfibheap_extractmin, с\tminheap_decreasekey, с\tfibheap_decreasekey, с\n");
    for (int s = 0; s < num_sizes; s++) {
        printf("%d\t%d\t\t\t%.8f\t\t%.8f\t\t%.8f\t\t%.8f\n",
               s + 1, sizes[s], t1_min_ext[s], t1_fib_ext[s], t1_min_dec[s], t1_fib_dec[s]);
    }

    // Вывод Таблицы 2
    printf("\nТаблица 2. Извлечение всех элементов из структуры данных и уменьшение приоритета всех ключей\n");
    printf("#\tКол-во элементов\tminheap_extractmin, с\tfibheap_extractmin, с\tminheap_decreasekey, с\tfibheap_decreasekey, с\n");
    for (int s = 0; s < num_sizes; s++) {
        printf("%d\t%d\t\t\t%.8f\t\t%.8f\t\t%.8f\t\t%.8f\n",
               s + 1, sizes[s], t2_min_ext[s], t2_fib_ext[s], t2_min_dec[s], t2_fib_dec[s]);
    }

    return 0;
}
