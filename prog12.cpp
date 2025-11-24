#include <stdio.h>
#include <windows.h>

#define N 5   // number of philosophers

HANDLE chopstick[N];  // chopsticks represented as semaphores

DWORD WINAPI philosopher(void* id) {
    int ph = *(int*)id;

    while (1) {
        printf("Philosopher %d is thinking.\n", ph);
        Sleep(1000);

        // pick left chopstick
        WaitForSingleObject(chopstick[ph], INFINITE);
        printf("Philosopher %d picked left chopstick.\n", ph);

        // pick right chopstick
        WaitForSingleObject(chopstick[(ph + 1) % N], INFINITE);
        printf("Philosopher %d picked right chopstick.\n", ph);

        printf("Philosopher %d is eating.\n", ph);
        Sleep(1000);

        // release both chopsticks
        ReleaseSemaphore(chopstick[ph], 1, NULL);
        ReleaseSemaphore(chopstick[(ph + 1) % N], 1, NULL);

        printf("Philosopher %d finished eating.\n", ph);
        Sleep(1000);
    }
}

int main() {
    HANDLE threads[N];
    int id[N];
    int i;

    // initialize chopsticks
    for (i = 0; i < N; i++) {
        chopstick[i] = CreateSemaphore(NULL, 1, 1, NULL);
    }

    // create philosopher threads
    for (i = 0; i < N; i++) {
        id[i] = i;
        threads[i] = CreateThread(NULL, 0, philosopher, &id[i], 0, NULL);
    }

    // wait forever
    WaitForMultipleObjects(N, threads, TRUE, INFINITE);

    return 0;
}

