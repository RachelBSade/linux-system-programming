#include <sys/types.h>
#include <sys/sem.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int sem_id;

union semun {
    int val;
};

void notify_others(int current_proc);

void main() 
{
    int status;
    union semun sem_arg;

    // Create a set of 5 semaphores
    sem_id = semget(IPC_PRIVATE, 5, 0666);

    // Initialize semaphores with values: 4, 3, 2, 1, 0
    for (int i = 0; i < 5; i++) 
    {
        sem_arg.val = 4 - i;
        semctl(sem_id, i, SETVAL, sem_arg);
    }

    // Fork 5 child processes
    for (int i = 0; i < 5; i++) 
    {
        if (fork() == 0) 
        {
            struct sembuf op;
            op.sem_num = i;   
            op.sem_op = -4;  
            op.sem_flg = 0;

            for (int num = i + 1; num <= 100; num += 5) 
            {
                semop(sem_id, &op, 1);  // Wait for permission

                printf(">> Process %d printed: %d\n", i + 1, num);
                fflush(stdout);

                notify_others(i);
            }
            exit(0);
        }
    }

    while (wait(&status) > 0);
    semctl(sem_id, 0, IPC_RMID, sem_arg);
}

// Signals all semaphores except for the one belonging to the current process
void notify_others(int current_proc) 
{
    for (int i = 0; i < 5; i++) 
    {
        if (i != current_proc) 
        {
            struct sembuf op;
            op.sem_num = i;
            op.sem_op = 1; 
            op.sem_flg = 0;
            semop(sem_id, &op, 1);
        }
    }
}
