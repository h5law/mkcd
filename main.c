/* $mkcd: make directory and enter it */

#include <sys/stat.h>

#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <getopt.h>

#ifndef PROGNAME
#define PROGNAME "mkcd"
#endif

extern char **environ;
static int verbose = 0;

#define LOG(...)                                  \
    do {                                          \
        if (verbose == 1)                         \
            fprintf(stdout, __VA_ARGS__);         \
    } while (0);

static void print_usage(FILE* f)
{
    fprintf(f, "Usage: %s [-v] <directory>\n", PROGNAME);
}

static void _mkdir(const char *path)
{
    char tmp[PATH_MAX] = {0};
    char dir[PATH_MAX] = {0};
    char *cursor = NULL;
    char *p = NULL;
    size_t len = 0;

    snprintf(tmp, sizeof(tmp), "%s", path);
    cursor = tmp;
    while((p = strsep(&cursor, "/")) != NULL) {
        if (*p == '\0') continue;

        LOG("%s: building parent directory path %s\n", PROGNAME, dir)
        if (len > 0) {
            if (len + 1 >= sizeof(dir)) {
                fprintf(stderr, "%s: path overflow while adding separator\n", PROGNAME);
            }
            dir[len++] = '/';
        }

        size_t tok_len = strnlen(p, NAME_MAX);
        if (len + tok_len >= sizeof(dir)) {
            fprintf(stderr, "%s: component \"%s\" would overflow path buffer\n", PROGNAME, p);
            exit(5);
        }

        memcpy(dir + len, p, tok_len);
        len += tok_len;
        dir[len] = '\0';

        LOG("%s: creating parent directory %s\n", PROGNAME, dir);
        if (mkdir(dir, S_IRWXU) && errno != EEXIST) {
            perror(PROGNAME);
            exit(6);
        }
    }
}

int main(int argc, char **argv)
{
    int opt = 0;
    char path[PATH_MAX]= {0};
    struct stat sd;
    char *shell = NULL;

    if (argc < 2) {
        print_usage(stderr);
        exit(1);
    }

    while ((opt = getopt(argc, argv, "v")) != -1) {
        switch (opt) {
        case 'v':
            verbose = 1;
            break;
        default:
            verbose = 0;
            break;
        }
    }

    if (optind >= argc) {
        print_usage(stderr);
        exit(1);
    }

    if (strnlen(argv[optind], PATH_MAX) == PATH_MAX &&
        argv[optind][PATH_MAX] != '\0') {
        fprintf(stderr, "%s: directory path too long\n", PROGNAME);
        exit(2);
    }

    memmove(path, argv[optind], PATH_MAX);
    LOG("%s: making and moving to %s\n", PROGNAME, path)

    if (stat(path, &sd) == 0) {
        if (S_ISDIR(sd.st_mode))
            LOG("%s: directory %s already exists\n", PROGNAME, path)
            goto change;
    } else {
        if (errno != ENOENT) {
            perror(PROGNAME);
            exit(3);
        }
    }

    LOG("%s: creating %s\n", PROGNAME, path)
    _mkdir(path);
    if (mkdir(path, S_IRWXU) && errno != EEXIST) {
        perror(PROGNAME);
        exit(6);
    }

change:
    LOG("%s: changing directory to %s \n", PROGNAME, path)
    if (chdir(path) != 0) {
        perror(PROGNAME);
        exit(7);
    }

    shell = getenv("SHELL");
    if (shell == NULL)
        shell = "/bin/sh";

    execve(shell, (char * const[]){shell, "-i", NULL}, environ);
    perror(PROGNAME);
    exit(8);
}

// vim: ft=c ts=4 sts=4 sw=4 et ai cin
