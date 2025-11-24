#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t mutex, rw_mutex;
int read_count = 0;

void* reader(void* arg)
{
    int id = *(int*)arg;

    sem_wait(&mutex);
    read_count++;
    if (read_count == 1)
        sem_wait(&rw_mutex);
    sem_post(&mutex);

    printf("Reader %d is reading...\n", id);
    sleep(1);

    sem_wait(&mutex);
    read_count--;
    if (read_count == 0)
        sem_post(&rw_mutex);
    sem_post(&mutex);

    return NULL;
}

void* writer(void* arg)
{
    int id = *(int*)arg;

    sem_wait(&rw_mutex);
    printf("Writer %d is writing...\n", id);
    sleep(2);
    sem_post(&rw_mutex);

    return NULL;
}

int main()
{
    pthread_t r[3], w[2];
    int r_id[3] = {1, 2, 3};
    int w_id[2] = {1, 2};

    sem_init(&mutex, 0, 1);
    sem_init(&rw_mutex, 0, 1);

    pthread_create(&r[0], NULL, reader, &r_id[0]);
    pthread_create(&w[0], NULL, writer, &w_id[0]);
    pthread_create(&r[1], NULL, reader, &r_id[1]);
    pthread_create(&r[2], NULL, reader, &r_id[2]);
    pthread_create(&w[1], NULL, writer, &w_id[1]);

    for (int i = 0; i < 3; i++)
        pthread_join(r[i], NULL);

    for (int i = 0; i < 2; i++)
        pthread_join(w[i], NULL);

    sem_destroy(&mutex);
    sem_destroy(&rw_mutex);

    return 0;
}

