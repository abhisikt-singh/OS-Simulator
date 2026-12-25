#ifndef OS_SIM_H
#define OS_SIM_H

#include <stdbool.h>
#include <stdio.h>

/* Read a list of space-separated integers. Enter accepts a displayed example. */
int numbers(const char *prompt, int *out, int min_count, int max_count,
            int low, int high, const char *example);
int number(const char *prompt, int low, int high, const char *example);

void cpu(void);
void memory(void);
void deadlock(void);
void buffer(void);
void pages(void);

#endif
