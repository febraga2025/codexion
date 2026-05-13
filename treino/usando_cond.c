#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int count = 0;
pthread_mutex_t mutex;
pthread_cond_t cond_var;

void *crew_member(void *arg)
{
    int id = *(int*)arg;

    pthread_mutex_lock(&mutex);

    printf("crew member %d: I arrived and am waiting for a signal..\n", id);

    while (count < 20)
    {
        pthread_cond_wait(&cond_var, &mutex);
    }
    printf("Crew member %d: I got the signal! counter is %d. launch time\n", id, count);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void *mission_control(void *arg)
{
    (void)arg;
    while(1)
    {
        usleep(500000);

        pthread_mutex_lock(&mutex);
        count++;
        printf("control: incrementing... counter = %d\n", count);
        if(count == 20)
        {    
            printf("Control: target reached! wake everyone up.. \n");
            pthread_cond_broadcast(&cond_var);
            pthread_mutex_unlock(&mutex);
            break;
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}
int main(void)
{
    pthread_t t_controle, t_trip[3];
    int ids[3] = {1, 2, 3};

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond_var, NULL);

    int i = 0;
    while(i < 3)
    {
        pthread_create(&t_trip[i], NULL, crew_member, &ids[i]);
        i++;
    }
    pthread_create(&t_controle, NULL, mission_control, NULL);
    pthread_join(t_controle, NULL);
    int j = 0;
    while(j < 3)
    {
        pthread_join(t_trip[j], NULL);
        j++;
    }
    printf("Main: mission launched successfully!\n");
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond_var);
    return 0;

}