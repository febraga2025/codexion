#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

int sum(int a, int b)
{
    return a + b;
}

void show_start_message(void)
{
    printf(">> STARTING <<< \n");
}

void *worker(void *arg)
{
    int result;

    (void)arg;
    show_start_message();
    result = sum(14, 3);

    printf("The sum is %d \n", result);
    
    return NULL;
}

int main(void)
{
    pthread_t t1;
    
    pthread_create(&t1, NULL, worker, NULL);
    
    
    pthread_join(t1, NULL);

    
    printf("Program finished! \n");
    return 0;
}