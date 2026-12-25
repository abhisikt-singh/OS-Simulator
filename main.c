#include "sim.h"
#include <ctype.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

static bool demo;

static const struct {
    const char *command, *title;
    void (*run)(void);
} topics[] = {
    {"cpu",      "CPU scheduling",        cpu},
    {"memory",   "Memory allocation",     memory},
    {"deadlock", "Deadlock prevention",   deadlock},
    {"buffer",   "Producer and consumer", buffer},
    {"pages",    "Page replacement",      pages}
};

enum { TOPICS = sizeof topics / sizeof topics[0] };

static int parse(const char *s, int *out, int limit, int low, int high)
{
    int n = 0;
    while (*s) {
        if (isspace((unsigned char)*s)) {
            ++s;
            continue;
        }
        char *end;
        errno = 0;
        long value = strtol(s, &end, 10);
        if (s == end || errno || value < low || value > high || n == limit ||
            (*end && !isspace((unsigned char)*end)))
            return -1;
        out[n++] = (int)value;
        s = end;
    }
    return n;
}

int numbers(const char *prompt, int *out, int min_count, int max_count,
            int low, int high, const char *example)
{
    char line[1024];
    if (demo) {
        printf("%s  %s\n", prompt, example);
        return parse(example, out, max_count, low, high);
    }
    for (;;) {
        printf("%s", prompt);
        if (example)
            printf(" [%s]", example);
        printf("> ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) {
            fputs("\nInput ended.\n", stderr);
            exit(EXIT_FAILURE);
        }
        if (!strchr(line, '\n') && !feof(stdin)) {
            int c;
            do { c = getchar(); } while (c != '\n' && c != EOF);
            puts("Input too long. Try a shorter line.");
            continue;
        }
        const char *s = line;
        if (example && strspn(line, " \t\r\n") == strlen(line))
            s = example;
        int count = parse(s, out, max_count, low, high);
        if (count >= min_count)
            return count;
        if (min_count == max_count)
            printf("Enter exactly %d integer(s)", max_count);
        else
            printf("Enter %d to %d integers", min_count, max_count);
        printf(" in the range %d to %d, separated by spaces.\n", low, high);
    }
}

int number(const char *prompt, int low, int high, const char *example)
{
    int value;
    numbers(prompt, &value, 1, 1, low, high, example);
    return value;
}

static void run(int i)
{
    printf("\n=== %s ===\n", topics[i].title);
    topics[i].run();
}

static void examples(void)
{
    demo = true;
    for (int i = 0; i < TOPICS; ++i)
        run(i);
    demo = false;
}

int main(int argc, char **argv)
{
    if (argc == 2) {
        if (!strcmp(argv[1], "demo")) {
            examples();
            return 0;
        }
        for (int i = 0; i < TOPICS; ++i) {
            if (!strcmp(argv[1], topics[i].command)) {
                run(i);
                return 0;
            }
        }
    }
    if (argc != 1) {
        puts("Usage: ./os-sim [demo|cpu|memory|deadlock|buffer|pages]");
        return argc == 2 && !strcmp(argv[1], "--help") ? 0 : 1;
    }

    puts("OS-Simulator   |   Press Enter to use any example in brackets.");
    for (;;) {
        puts("\nChoose a simulation");
        for (int i = 0; i < TOPICS; ++i)
            printf("  %d  %s\n", i + 1, topics[i].title);
        printf("  %d  Run all examples\n  0  Exit\n", TOPICS + 1);
        int choice = number("Choice", 0, TOPICS + 1, "0");
        if (choice == 0)
            return 0;
        if (choice == TOPICS + 1)
            examples();
        else
            run(choice - 1);
    }
}
