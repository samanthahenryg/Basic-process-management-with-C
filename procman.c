#include "procman.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>

process_info_t process_table[MAX_PROCESSES];
int process_count = 0;

// ---------------------- Funciones básicas ----------------------
int create_process(const char *command, char *args[]) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    } else if (pid == 0) {
        execvp(command, args);
        perror("execvp");  // solo se ejecuta si falla exec
        exit(EXIT_FAILURE);
    } else {
        // Padre
        if (process_count < MAX_PROCESSES) {
            process_table[process_count].pid = pid;
            strncpy(process_table[process_count].command, command, 255);
            process_table[process_count].start_time = time(NULL);
            process_table[process_count].status = 0;
            process_count++;
        } else {
            fprintf(stderr, "Max processes reached\n");
        }
        return pid;
    }
}

int check_process_status(pid_t pid) {
    int status;
    pid_t ret = waitpid(pid, &status, WNOHANG);
    if (ret == 0) return 1; // sigue corriendo
    if (ret == -1) return -1; // error
    return 0; // terminado
}

int terminate_process(pid_t pid, int force) {
    int sig = force ? SIGKILL : SIGTERM;
    if (kill(pid, sig) == -1) return -1;
    waitpid(pid, NULL, 0);
    return 0;
}

// ---------------------- Interfaz básica ----------------------
void list_processes(void) {
    printf("PID     COMMAND         STATUS\n");
    printf("-----   -------------   ------\n");
    for (int i = 0; i < process_count; i++) {
        printf("%d      %s       %s\n",
            process_table[i].pid,
            process_table[i].command,
            process_table[i].status == 0 ? "Running" : "Terminated");
    }
}

// Handlers
void sigint_handler(int signum) {
    printf("\nShutting down gracefully...\n");
    for (int i = 0; i < process_count; i++) {
        terminate_process(process_table[i].pid, 0);
    }
    exit(0);
}

void sigchld_handler(int signum) {
    pid_t pid;
    int status;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        for (int i = 0; i < process_count; i++) {
            if (process_table[i].pid == pid) {
                process_table[i].status = 1; // terminado
            }
        }
    }
}

// main() con shell básica
int main() {
    signal(SIGINT, sigint_handler);
    signal(SIGCHLD, sigchld_handler);

    char line[256];
    while (1) {
        printf("ProcMan> ");
        if (!fgets(line, sizeof(line), stdin)) break;
        char *cmd = strtok(line, " \n");
        if (!cmd) continue;

        if (strcmp(cmd, "quit") == 0) break;
        else if (strcmp(cmd, "list") == 0) list_processes();
        // Aquí puedes agregar más comandos: create, kill, tree, wait
    }

    return 0;
}
