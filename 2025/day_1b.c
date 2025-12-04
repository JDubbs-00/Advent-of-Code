#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:
// 6772 - low
// 6642 - low
// 6911 - high

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    int res, x, n;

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

        n = str_to_int(&line[1], '\0');
        while (n > 100)
        {
            res++;
            n -= 100;
        }
        if (line[0] == 'L')
        {
            if (x == 0)
            {
                res--;
            }
            for(; n > 0; n--, x--)
            {
                if (x == 0)
                {
                    res++;
                    x = 100;
                }
            }
            if (x == 100)
            {
                x = 0;
            }
        }
        else
        {
            for(; n > 0; n--, x++)
            {
                if (x == 100)
                {
                    res++;
                    x = 0;
                }
            }
            if (x == 100)
            {
                x = 0;
            }
        }
        if (x == 0)
        {
            res++;
        }
        // printf("Dial at: %d\n", x);
    }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results("Actual password", res);
}
