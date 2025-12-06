#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:

#define DIGITS 12

int get_max_index(char *s, int len, int start, int digit)
{
    int i, max;

    for (max = start, i = max + 1; i < len - (DIGITS - digit); i++)
    {
        if (s[i] > s[max])
        {
            max = i;
        }
    }

    return max;
}

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    int i, len, prev;
    long long int res, t, n, pow[DIGITS];

    #ifdef TEST
    fp = fopen("input/day_3_example_input.txt", "r");
    #endif
    #ifdef REAL
    fp = fopen("input/day_3_input.txt", "r");
    #endif
    if (fp == NULL)
    {
        printf("Input file not found.");
        return 0;
    }

    pow[DIGITS - 1] = 1;
    for (i = DIGITS - 2; i >= 0; i--)
    {
        pow[i] = pow[i + 1] * 10;
    }

    res = 0;
    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s", line);

        len = str_length(line);
        for (i = 0, t = 0, prev = -1, n = 0; i < DIGITS; i++)
        {
            prev = get_max_index(line, len, prev + 1, i + 1);
            n += CHAR_TO_NUM(line[prev]) * pow[i];
        }

        res += n;
        // printf("%l\n", n);
    }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll("Total output joltage", res);
}
