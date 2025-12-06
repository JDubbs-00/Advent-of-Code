#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:

typedef struct
{
    long long int min;
    long long int max;
} range;

long long int get_range_max_ll(range *ranges, int size)
{
    long long int max = ranges[0].max;
    for (int i = 1; i < size; i++)
    {
        max = MAX(max, ranges[i].max);
    }
    return max;
}

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    int res, range_cnt, ing_cnt, c, i;
    long long int *ings;
    range *ranges;

    #ifdef TEST
    fp = fopen("input/day_5_example_input.txt", "r");
    range_cnt = 4;
    ing_cnt = 6;
    #endif
    #ifdef REAL
    fp = fopen("input/day_5_input.txt", "r");
    range_cnt = 177;
    ing_cnt = 1000;
    #endif
    if (fp == NULL)
    {
        printf("Input file not found.");
        return 0;
    }

    ings = _malloc(ing_cnt * sizeof(long long int));
    ranges = _malloc(ing_cnt * sizeof(range));
    c = 0;

    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s", line);

        if (line[0] == '\0')
        {
            break;
        }  
        
        ranges[c].min = str_to_ll(line, '-');
        ranges[c].max = str_to_ll(&line[find_in_str(line, '-') + 1], '\0');
        c++;
    }

    c = 0;
    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        ings[c] = str_to_ll(line, '\0');
        c++;
    }

    for (c = 0, res = 0; c < ing_cnt; c++)
    {
        for (i = 0; i < range_cnt; i++)
        {
            if (ings[c] >= ranges[i].min && ings[c] <= ranges[i].max)
            {
                res++;
                break;
            }
        }
    }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results("Available fresh ingredients", res);
}
