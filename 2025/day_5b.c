#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:
// 359503696681494 - high

typedef struct
{
    long long int min;
    long long int max;
    bool removed;
} range;

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    int range_cnt, c, i, j;
    long long int res, t;
    range *ranges;
    bool change;

    #ifdef TEST
    fp = fopen("input/day_5_example_input.txt", "r");
    range_cnt = 27;
    #endif
    #ifdef REAL
    fp = fopen("input/day_5_input.txt", "r");
    range_cnt = 177;
    #endif
    if (fp == NULL)
    {
        printf("Input file not found.");
        return 0;
    }

    ranges = _malloc(range_cnt * sizeof(range));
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
        if (ranges[c].min > ranges[c].max)
        {
            t = ranges[c].min;
            ranges[c].min = ranges[c].max;
            ranges[c].max = t;
        }
        c++;
    }

    change = true;
    while (change)
    {
        change = false;
        for (i = 0; i < range_cnt; i++)
        {
            if(ranges[i].removed)
            {
                continue;
            }

            for (j = 0; j < range_cnt && !ranges[i].removed; j++)
            {
                if (ranges[j].removed || i == j)
                {
                    continue;
                }
                if (is_between_ll(ranges[j].min, ranges[j].max, ranges[i].min) || is_between_ll(ranges[j].min, ranges[j].max, ranges[i].max))
                {
                    ranges[j].min = MIN(ranges[j].min, ranges[i].min);
                    ranges[j].max = MAX(ranges[j].max, ranges[i].max);
                    ranges[i].removed = true;
                }
            }

            change |= ranges[i].removed;
        }
    }

    for (i = 0, res = 0; i < range_cnt; i++)
    {
        if (ranges[i].removed)
        {
            continue;
        }

        res += (ranges[i].max - ranges[i].min + 1);
    }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll("Total fresh ingredient IDs", res);
}
