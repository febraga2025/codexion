#include <stdio.h>
#include <pthread.h>

int counter = 0;
pthread_mutex_t lock;

void *task(void *arg)
{
    (void)arg;
    int i;
    i = 0;
    while (i < 10000)
    {
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
        i++;
    }
    printf("finished\n");
    return NULL;
}

int main(void)
{
    pthread_t t1, t2;

    pthread_mutex_init(&lock, NULL);

    pthread_create(&t1, NULL, task, NULL);
    pthread_create(&t2, NULL, task, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("Final result: %d\n", counter);

    pthread_mutex_destroy(&lock);
    return 0;
}