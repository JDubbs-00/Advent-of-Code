#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:

static int grid_sz;
static char **grid;

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    int i, j, x, y;
    long long int **vals;
    long long int res, l, r;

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

    grid = init_2d_char(grid_sz + 1, grid_sz);
    vals = init_2d_ll(grid_sz, grid_sz);

    i = 0;
    while ((fgets(grid[i], MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(grid[i]);
        //printf("%s", line);

        i++;
    }

    for (i = grid_sz - 2; i > 1; i -= 2)
    {
        for (j = 0; j < grid_sz; j++)
        {
            if (grid[i][j] == '^')
            {
                if (j != 0)
                {
                    for (x = i + 2, y = j - 1; x < grid_sz; x += 2)
                    {
                        if (grid[x][y] == '^')
                        {
                            l = vals[x][y];
                            break;
                        }
                    }
                    if (x >= grid_sz)
                    {
                        l = 1;
                    }
                }
                else
                {
                    l = 0;
                }

                if (j != grid_sz - 1)
                {
                    for (x = i + 2, y = j + 1; x < grid_sz; x += 2)
                    {
                        if (grid[x][y] == '^')
                        {
                            r = vals[x][y];
                            break;
                        }
                    }
                    if (x >= grid_sz)
                    {
                        r = 1;
                    }
                }
                else
                {
                    r = 0;
                }

                vals[i][j] = l + r;
            }
        }
    }

    res = vals[2][find_in_str(grid[2], '^')];

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll("Timelines", res);
}
