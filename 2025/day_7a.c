#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:

static int grid_sz;

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    int res, i, j;
    char **grid;

    #ifdef TEST
    fp = fopen("input/day_7_example_input.txt", "r");
    grid_sz = 16;
    #endif
    #ifdef REAL
    fp = fopen("input/day_7_input.txt", "r");
    grid_sz = 142;
    #endif
    if (fp == NULL)
    {
        printf("Input file not found.");
        return 0;
    }

    grid = init_2d_char(grid_sz, grid_sz);

    i = 0;
    while ((fgets(grid[i], MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(grid[i]);
        //printf("%s", line);

        i++;
    }

    str_replace(grid[0], 'S', '|');
    for (i = 0, res = 0; i < grid_sz - 1; i++)
    {
        for (j = 0; j < grid_sz; j++)
        {
            if (grid[i][j] == '|')
            {
                if (grid[i + 1][j] == '^')
                {
                    if (j != 0)
                    {
                        grid[i + 1][j - 1] = '|';
                    }
                    if (j < grid_sz - 1)
                    {
                        grid[i + 1][j + 1] = '|';
                    }

                    res++;
                }
                else
                {
                    grid[i + 1][j] = '|';
                }
            }
        }
    }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results("Tachyons split", res);
}
