#include <unistd.h>
#include <sys/wait.h>

int same(char *a, char *b)
{
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

int parse(char *s, char **args)
{
    int n = 0;
    while (*s) {
        while (*s == ' ' || *s == '\t') *s++ = 0;
        if (*s) args[n++] = s;
        while (*s && *s != ' ' && *s != '\t') s++;
    }
    args[n] = 0;
    return n;
}

void run(char **a, char **b)
{
    int fd[2];
    if (b) pipe(fd);

    if (fork() == 0) {
        if (b) { dup2(fd[1], 1); close(fd[0]); close(fd[1]); }
        execvp(a[0], a);
        write(2, "Buyruq topilmadi\n", 17);
        _exit(1);
    }
    if (b && fork() == 0) {
        dup2(fd[0], 0); close(fd[0]); close(fd[1]);
        execvp(b[0], b);
        write(2, "Buyruq topilmadi\n", 17);
        _exit(1);
    }
    if (b) { close(fd[0]); close(fd[1]); wait(0); }
    wait(0);
}

int main(void)
{
    char line[1024], c = 0;
    char *args[64];

    while (1) {
        write(1, "minishell$ ", 11);

        int i = 0;
        while (read(0, &c, 1) == 1 && c != '\n' && i < 1023)
            line[i++] = c;
        if (i == 0 && c != '\n') break;
        line[i] = 0;
        c = 0;

        int n = parse(line, args);
        if (n == 0) continue;
        if (same(args[0], "exit")) break;
        if (same(args[0], "cd")) {
            if (!args[1] || chdir(args[1]) != 0)
                write(2, "cd: xato\n", 9);
            continue;
        }

        char **b = 0;
        for (int k = 0; k < n; k++)
            if (same(args[k], "|")) { args[k] = 0; b = &args[k + 1]; }

        run(args, b);
    }
    return 0;
}
