#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define VERSION "v1.0.0"
#define DEFAULT_URL "https://gemini.google.com/app"
#define MAX_PATH_LEN 4096
#define MAX_URL_LEN 2048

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

static int ensure_dir(const char *path) {
    /* Create any directory if it does not already exist */

    if (mkdir(path, 0755) == 0 || errno == EEXIST) {
        return 0;
    }
    perror(path);
    return 1;
}

static int get_config_base(char *buf, size_t size){
    /* Resolve XDG_CONFIG_HOME or fall back to $HOME/.config */

    const char *xdg = getenv("XDG_CONFIG_HOME");
    if (xdg && xdg[0] != '\0') {
        int n = snprintf(buf, size, "%s", xdg);
        return (n > 0 && (size_t)n < size) ? 0 : 1;
    }

    const char *home = getenv("HOME");
    if (!home || home[0] == '\0') {
        fprintf(stderr, "error: neither XDG_CONFIG_HOME nor HOME is set\n");
        return 1;
    }

    int n = snprintf(buf, size, "%s/.config", home);
    return (n > 0 && (size_t)n < size) ? 0 : 1;
}

static int get_config_paths(char *dir_buf, size_t dir_size, char *file_buf, size_t file_size) {
    /* Ensure base config dir exists and build lasso-vision dir and url file paths */
    
    char base[MAX_PATH_LEN];
    if (get_config_base(base, sizeof(base)) != 0) {
        return 1;
    }
    if (ensure_dir(base) != 0) {
        return 1;
    }

    int dn = snprintf(dir_buf, dir_size, "%s/lasso-vision", base);
    if (dn < 0 || (size_t)dn >= dir_size) {
        return 1;
    }

    int fn = snprintf(file_buf, file_size, "%s/url", dir_buf);
    return (fn > 0 && (size_t)fn < file_size) ? 0 : 1;
}

static void read_configured_url(char *buf, size_t size) {
    /* Parse URL */

    char base[MAX_PATH_LEN];
    char path[MAX_PATH_LEN + 32];

    if (get_config_base(base, sizeof(base)) == 0){
        int n = snprintf(path, sizeof(path), "%s/lasso-vision/url", base);
        if (n > 0 && (size_t)n < sizeof(path)) {
            FILE *f = fopen(path, "r");
            if (f) {
                if (fgets(buf, (int)size, f) != NULL) {
                    size_t len = strlen(buf);
                    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r' || buf[len - 1] == ' ')) {
                        buf[--len] = '\0';
                    }
                    if (len > 0) {
                        fclose(f);
                        return;
                    }
                }
                fclose(f);
            }
        }
    }

    snprintf(buf, size, "%s", DEFAULT_URL);
}

static int is_valid_url(const char *arg){
    /* True if valid URL*/

    return strncmp(arg, "https://", 8) == 0 || strncmp(arg, "http://", 7) == 0;
}

static int write_configured_url(const char *url){
    /* Write url to config */

    char dir[MAX_PATH_LEN + 16];
    char file[MAX_PATH_LEN + 32];

    if (get_config_paths(dir, sizeof(dir), file, sizeof(file)) != 0) {
        return 1;
    }
    if (ensure_dir(dir) != 0){
        return 1;
    }

    FILE *f = fopen(file, "w");
    if (!f) {
        perror(file);
        return 1;
    }
    fprintf(f, "%s\n", url);
    fclose(f);
    return 0;
}

static void print_usage(FILE *out){
    fprintf(out,
            "Usage: lasso-vision [OPTION]\n"
            "  (no args)    Capture region screenshot and open configured AI URL\n"
            "  --use <url>  Set active URL (must start with http:// or https://)\n"
            "  --show       Print the currently configured URL\n"
            "  --version    Print version\n"
            "  --help, -h   Show this help\n");
}

int main(int argc, char **argv){

    // lasso-vision --version
    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        printf("lasso-vision %s\n", VERSION);
        return 0;
    }

    // --help / -h
    if (argc == 2 && (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0)) {
        print_usage(stdout);
        return 0;
    }

    // --show
    if (argc == 2 && strcmp(argv[1], "--show") == 0) {
        char url[MAX_URL_LEN];
        read_configured_url(url, sizeof(url));
        printf("%s\n", url);
        return 0;
    }

    // --use [PRESET]
    if (argc >= 2 && strcmp(argv[1], "--use") == 0) {
        if (argc != 3) {
            fprintf(stderr, "error: --use requires a URL\n");
            print_usage(stderr);
            return 1;
        }
        if (!is_valid_url(argv[2])) {
            fprintf(stderr, "error: invalid URL '%s' (must start with http:// or https://)\n", argv[2]);
            print_usage(stderr);
            return 1;
        }
        if (write_configured_url(argv[2]) != 0) {
            return 1;
        }
        printf("Active URL set to: %s\n", argv[2]);
        return 0;
    }

    // Error
    if (argc > 1) {
        fprintf(stderr, "error: unknown option '%s'\n", argv[1]);
        print_usage(stderr);
        return 1;
    }

    // Capture screenshot
    char tmpdir[] = "/tmp/lasso-vision-XXXXXX";
    if (!mkdtemp(tmpdir)) {
        perror("mkdtemp");
        return 1;
    }

    char shot_path[MAX_PATH_LEN];
    snprintf(shot_path, sizeof(shot_path), "%s/shot.png", tmpdir);

    char *capture_argv[] = {"spectacle", "-r", "-b", "-c", "-n", "-o", shot_path, NULL}; // -c automatically copies screenshot
    int rc = run_command(capture_argv);

    // Only open URL if non empty screenshot
    struct stat st;
    int captured = (rc == 0 && stat(shot_path, &st) == 0 && st.st_size > 0);
    unlink(shot_path);
    rmdir(tmpdir);

    if (!captured) {
        return 0;
    }

    // Open URL
    char url[MAX_URL_LEN];
    read_configured_url(url, sizeof(url));

    char *open_argv[] = {"xdg-open", url, NULL};
    return run_command(open_argv);
}
