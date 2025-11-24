#include <stdio.h>
#include <windows.h>

DWORD WINAPI threadFunction(LPVOID param) {
    int id = *(int*)param;
    printf("Thread %d is running...\n", id);
    return 0;
}

int main() {
    HANDLE t1, t2;
    int id1 = 1, id2 = 2;

    // Create two threads
    t1 = CreateThread(NULL, 0, threadFunction, &id1, 0, NULL);
    t2 = CreateThread(NULL, 0, threadFunction, &id2, 0, NULL);

    // Wait for both threads to finish
    WaitForSingleObject(t1, INFINITE);
    WaitForSingleObject(t2, INFINITE);

    printf("Both threads finished execution.\n");

    return 0;
}

