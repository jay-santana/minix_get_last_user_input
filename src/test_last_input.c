#define _NETBSD_SOURCE 1
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void show(int value)
{
    if (value < 0) {
        perror("get_last_user_input");
        return;
    }
    printf("Ultimo byte: %d (0x%02x)", value, value);
    if (isprint((unsigned char)value))
        printf(" caractere: '%c'", value);
    else if (value == '\r')
        printf(" ENTER (CR)");
    else if (value == '\n')
        printf(" ENTER (LF)");
    putchar('\n');
    fflush(stdout);
}

int main(int argc, char **argv)
{
    int value, previous = -2, i;

    if (argc == 3 && strcmp(argv[1], "--expect") == 0) {
        char *end;
        long expected = strtol(argv[2], &end, 10);
        if (*argv[2] == '\0' || *end != '\0' || expected < 0 || expected > 255)
            return 2;
        value = get_last_user_input();
        show(value);
        return value == expected ? 0 : 1;
    }
    if (argc == 2 && strcmp(argv[1], "--watch") == 0) {
        puts("Observe por 30 segundos; digite na janela da VM, sem precisar de Enter.");
        fflush(stdout);
        for (i = 0; i < 150; ++i) {
            value = get_last_user_input();
            if (value < 0 && errno != EAGAIN) {
                perror("get_last_user_input");
                return 1;
            }
            if (value != previous) {
                show(value);
                previous = value;
            }
            usleep(200000);
        }
        return 0;
    }
    if (argc != 1) {
        fprintf(stderr, "Uso: %s [--watch | --expect byte]\n", argv[0]);
        return 2;
    }
    value = get_last_user_input();
    show(value);
    return value < 0 ? 1 : 0;
}
