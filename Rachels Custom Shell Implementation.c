#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX 100

char* isValidCommand(char* cmd);
int isFileExists(char* filePath);

int main(int argc, const char* argv[])
{
    char input[MAX];
    char* command;
    char* filePath;
    char* token;
    char tempInput[MAX];
    char* args[MAX];
    int stat, pid, i;


    while (1)
    {
        i = 0;
        printf("$ ");
        fgets(input, MAX, stdin);
        input[strlen(input) - 1] = '\0';

        if (strcmp(input, "leave") == 0)
        {
            exit(1);
        }

        strcpy(tempInput, input);
        token = strtok(tempInput, " \t");

        while (token != NULL && i < 100)
        {
            args[i++] = token;
            token = strtok(NULL, " \t");
        }

        args[i] = NULL;
        command = args[0];
        filePath = isValidCommand(command);

        if (filePath != NULL)
        {
            pid = fork();

            if (pid == 0)
                execve(filePath, args, NULL);
            else
            {
                wait(&stat);
                if (WIFEXITED(stat))
                {
                    int exitStatus = WEXITSTATUS(stat);
                    if (exitStatus != 0)
                        printf("Command exited with status %d\n", exitStatus);
                }
                else
                {
                    printf("Command did not exit normally\n");
                }
            }
        }
        else {
            printf("Command not found\n");
        }
    }
}

char* isValidCommand(char* cmd)
{
    char* pathVar = getenv("PATH");
    char* pathCopy = strdup(pathVar);
    char* tempDir = strtok(pathCopy, ":");
    char filePath[MAX];
    char* returnedFilePath;
    int fileExist = 0;

    while (tempDir != NULL && fileExist == 0)
    {
        strcpy(filePath, tempDir);
        strcat(filePath, "/");
        strcat(filePath, cmd);

        if (isFileExists(filePath) == 1)
        {
            fileExist = 1;
            returnedFilePath = calloc(strlen(filePath) + 1, sizeof(char));
            strcpy(returnedFilePath, filePath);
            free(pathCopy);
            return returnedFilePath;
        }

        tempDir = strtok(NULL, ":");
    }

    free(pathCopy);
    printf("Path does not found\n");
    return NULL;
}

int isFileExists(char* filePath)
{
    return access(filePath, X_OK) == 0;
}
