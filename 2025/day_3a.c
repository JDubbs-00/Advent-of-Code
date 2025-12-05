#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:

int get_max_index2(char *s, int len)
{
    int i, max;

    for (i = 1, max = 0; i < len; i++)
    {
        if (s[i] > s[max])
        {
            max = i;
        }
    }

    return max;
}

int get_max_index1(char *s, int len)
{
    int i, max;

    if (len == 1)
    {
        return 0;
    }

    for (i = 1, max = 0; i < len; i++)
    {
        if (s[i] > s[max])
        {
            max = i;
        }
    }

    if (max == (len - 1))
    {
        return get_max_index2(s, len - 1);
    }

    return max;
}

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    int res, m1, m2, i, len;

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

    res = 0;
    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s", line);

        len = str_length(line);
        m1 = get_max_index1(line, len);
        m2 = m1 + get_max_index2(&line[m1 + 1], len) + 1;

        res += (CHAR_TO_NUM(line[m1]) * 10) + CHAR_TO_NUM(line[m2]);
        // printf("%c%c\n", line[m1], line[m2]);
    }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results("Total output joltage", res);
}
