#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

/* Struct passed TO thread */
typedef struct {
    int number;
} thread_arg_t;

/* Struct returned FROM thread */
typedef struct {
    int count;
    int factors[10];
} thread_result_t;

/* Thread function */
void *factor_thread(void *arg) {
    thread_arg_t *input = (thread_arg_t *)arg;
    int n = input->number;

    thread_result_t *result = malloc(sizeof(thread_result_t));
    result->count = 0;

    int divisor = 2;
    while (n > 1) {
        while (n % divisor == 0) {
            result->factors[result->count++] = divisor;
            n /= divisor;
        }
        divisor++;
    }

    pthread_exit(result);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage:./p3 <number to factor>...\n");
        return 1;
    }

    int num_threads = argc - 1;

    pthread_t threads[25];
    thread_arg_t args[25];
    thread_result_t *results[25];

    /* Create ALL threads first */
    for (int i = 0; i < num_threads; i++) {
        args[i].number = atoi(argv[i + 1]);
        pthread_create(&threads[i], NULL, factor_thread, &args[i]);
    }

    /* Join AFTER all threads are created */
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], (void **)&results[i]);
    }

    /* Print results in original order */
    for (int i = 0; i < num_threads; i++) {
        printf("%d:", args[i].number);
        for (int j = 0; j < results[i]->count; j++) {
            printf(" %d", results[i]->factors[j]);
        }
        printf("\n");
        free(results[i]);
    }

    return 0;
}
