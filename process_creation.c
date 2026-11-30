#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    pid_t child_pid = fork();

    if (child_pid < 0) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (child_pid == 0) {
        printf("Child process: PID=%ld, parent PID=%ld\n",
               (long)getpid(), (long)getppid());
        return EXIT_SUCCESS;
    }

    printf("Parent process: PID=%ld, child PID=%ld\n",
           (long)getpid(), (long)child_pid);

    int status;
    if (waitpid(child_pid, &status, 0) < 0) {
        perror("waitpid");
        return EXIT_FAILURE;
    }

    if (!WIFEXITED(status) || WEXITSTATUS(status) != EXIT_SUCCESS) {
        fprintf(stderr, "Child process did not exit successfully\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
