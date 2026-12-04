//#define MAX_LINE_LEN 4096 // Uncomment for long input lines (default 256); must stay above the include
#include "../utl.h"

#define DAY 3

// GUESSES:

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    long long int res = 0;
    int i, j, sz, len;
    char **grid;

    fp = open_input(INPUT_FILE(DAY));

    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s\n", line);

        if (i == 0)
        {
            sz = str_length(line);
            grid = init_2d_char(sz, sz); //Can assume input is square
        }

        copy_str(line, grid[i], sz);
        i++;
    }

    for (i = 0; i < sz - 1; i++)
    {
        for (j = 0; j < sz - 1; j++)
        {
            if (grid[i][j] == '#')
            {
                len = 1;
                while (i + len < sz && j + len < sz)
                {
                    if (grid[i + len][j] == '#' && grid[i][j + len] == '#' && grid[i + len][j + len] == '#')
                    {
                        res++;
                    }
                    len++;
                }
            }
        }
    }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll(__FILE__ " (" INPUT_MODE ")", res);
}
