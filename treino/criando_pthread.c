#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

int soma(int a, int b)
{
    return a + b;
}

void avisar_ini()
{
    printf(">> INICIANDO <<< \n");
}

void* minha_func(void* arg)
{
    avisar_ini();
    int resul = soma(14, 3);

    printf("A soma foi de %d \n", resul);
    
    return NULL;
}

int main()
{
    pthread_t t1;
    
    pthread_create(&t1, NULL, minha_func, NULL);
    
    
    pthread_join(t1, NULL);

    
    printf("Fim do programa! \n");
    return 0;
}