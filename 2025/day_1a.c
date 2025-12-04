#include "../utl.h"

// #define TEST
#define REAL

// GUESSES:

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    int res, x, m;

    #ifdef TEST
    fp = fopen("input/day_1_example_input.txt", "r");
    #endif
    #ifdef REAL
    fp = fopen("input/day_1_input.txt", "r");
    #endif
    if (fp == NULL)
    {
        printf("Input file not found.");
        return 0;
    }

    x = 50;
    res = 0;

    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        // printf("%s\n", line);

        m = -1;
        if (line[0] == 'R')
        {
            m = 1;
        }

        x += (m * str_to_int(&line[1], '\0'));
        x %= 100;
        if (x < 0)
        {
            x += 100;
        }
        // printf("Dial at %d\n", x);

        if (x == 0)
        {
            res++;
        }
    }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results("Actual password", res);
}
