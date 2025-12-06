#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    int res, size, c, i, j;
    char **grid;
    bool change;

    #ifdef TEST
    fp = fopen("input/day_4_example_input.txt", "r");
    size = 10;
    #endif
    #ifdef REAL
    fp = fopen("input/day_4_input.txt", "r");
    size = 135;
    #endif
    if (fp == NULL)
    {
        printf("Input file not found.");
        return 0;
    }

    c = 0;
    grid = init_2d_char(size, size);

    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s", line);

        copy_str(line, grid[c], size);

        c++;
    }

    change = true;
    res = 0;
    while (change)
    {
        change = false;
        for (i = 0; i < size; i++)
        {
            for (j = 0; j < size; j++)
            {
                if (grid[i][j] == '@')
                {
                    c = 0;
                    if (i > 0 && grid[i - 1][j] == '@')
                    {
                        c++;
                    }
                    if (j > 0 && grid[i][j - 1] == '@')
                    {
                        c++;
                    }
                    if (i < size - 1 && grid[i + 1][j] == '@')
                    {
                        c++;
                    }
                    if (j < size - 1 && grid[i][j + 1] == '@')
                    {
                        c++;
                    }
                    if (i > 0 && j > 0 && grid[i - 1][j - 1] == '@')
                    {
                        c++;
                    }
                    if (i > 0 && j < size - 1 && grid[i - 1][j + 1] == '@')
                    {
                        c++;
                    }
                    if (i < size - 1 && j > 0 && grid[i + 1][j - 1] == '@')
                    {
                        c++;
                    }
                    if (i < size - 1 && j < size - 1 && grid[i + 1][j + 1] == '@')
                    {
                        c++;
                    }

                    if (c < 4)
                    {
                        change = true;
                        grid[i][j] = 'X';
                        res++;
                    }
                }
            }
        }
    }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results("Accessible rolls of paper", res);
}
