#include <stdio.h>
#include <pthread.h>

int contador = 0;
pthread_mutex_t cadeado;

void* tarefa(void* arg)
{
    int i;
    i = 0;
    while (i < 10000)
    {
        pthread_mutex_lock(&cadeado);
        contador++;
        pthread_mutex_unlock(&cadeado);
        i++;
    }
    printf("finish\n");
    return NULL;
}

int main()
{
    pthread_t t1, t2;

    pthread_mutex_init(&cadeado, NULL);

    pthread_create(&t1, NULL, tarefa, NULL);
    pthread_create(&t2, NULL, tarefa, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("Final Result: %d\n", contador);

    pthread_mutex_destroy(&cadeado);
    return 0;
}