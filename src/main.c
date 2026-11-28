#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define VERSION "v0.2.0"
#define DEFAULT_URL "https://gemini.google.com/app"

static int run_command(char *const argv[]){
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    // Execute commands through child process and exit
    if (pid == 0) {
        execvp(argv[0], argv);
        perror(argv[0]);
        _exit(127);
    }

    int status = 0;
    while (waitpid(pid, &status, 0) < 0) {
        if (errno != EINTR) { // Only return 1 if the interrupt is a real error
            perror("waitpid");
            return 1;
        }
    }

    // Return exit code only if command exited normally else return 1
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}

int main(int argc, char **argv){
    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        printf("lasso-vision %s\n", VERSION);
        return 0;
    }

    // Capture screenshot
    char *capture_argv[] = {"spectacle", "-r", "-b", "-c", NULL};
    if (run_command(capture_argv) != 0) {
        return 0;
    }

    // Open URL
    char *open_argv[] = {"xdg-open", DEFAULT_URL, NULL};
    return run_command(open_argv);
}
