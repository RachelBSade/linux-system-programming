
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int shmid = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | 0666);
    if (shmid < 0) exit(1);

    int* sum = (int*)shmat(shmid, NULL, 0);
    if (sum == (void*)-1) exit(1);
    *sum = 0;

    int semid = semget(IPC_PRIVATE, 1, IPC_CREAT | 0666);
    if (semid < 0) exit(1);
    semctl(semid, 0, SETVAL, 1);

    struct sembuf lock = {0, -1, 0}, unlock = {0, 1, 0};

    for (int i = 1; i <= 100; i++) {
        if (fork() == 0) {
            semop(semid, &lock, 1);
            *sum += i;
            semop(semid, &unlock, 1);
            printf("PID %d added %d\n", getpid(), i);
            shmdt(sum);
            exit(0);
        }
    }

    for (int i = 0; i < 100; i++) wait(NULL);

    printf("Total: %d\n", *sum);
    shmdt(sum);
    shmctl(shmid, IPC_RMID, 0);
    semctl(semid, 0, IPC_RMID);
}
