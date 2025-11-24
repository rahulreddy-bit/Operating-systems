#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 5

int mutex = 1;
int full = 0;
int empty = BUFFER_SIZE;
int buffer[BUFFER_SIZE];
int in = 0, out = 0;

void wait(int *s) {
    while (*s <= 0);
    (*s)--;
}

void signal(int *s) {
    (*s)++;
}

void producer() {
    int item;

    wait(&empty);     // decrease empty slots
    wait(&mutex);     // lock the buffer

    item = rand() % 100;
    buffer[in] = item;
    printf("Producer produced: %d\n", item);
    in = (in + 1) % BUFFER_SIZE;

    signal(&mutex);   // unlock the buffer
    signal(&full);    // increase full slots
}

void consumer() {
    int item;

    wait(&full);      // wait for full slot
    wait(&mutex);     // lock the buffer

    item = buffer[out];
    printf("Consumer consumed: %d\n", item);
    out = (out + 1) % BUFFER_SIZE;

    signal(&mutex);   // unlock buffer
    signal(&empty);   // increase empty slots
}

int main() {
    int choice;

    while (1) {
        printf("\n--- PRODUCER-CONSUMER USING SEMAPHORES (Simulation) ---\n");
        printf("1. Producer\n2. Consumer\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            if (empty == 0)
                printf("Buffer is FULL! Producer must wait.\n");
            else
                producer();
            break;

        case 2:
            if (full == 0)
                printf("Buffer is EMPTY! Consumer must wait.\n");
            else
                consumer();
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}

