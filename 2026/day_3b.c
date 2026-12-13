//#define MAX_LINE_LEN 4096 // Uncomment for long input lines (default 256); must stay above the include
#include "../utl.h"

#define DAY 3

// GUESSES:

// Prints an sz x sz grid showing only the rectangle corners (r1, c1) and (r2, c2) as '#'
static void print_match(int sz, int r1, int c1, int r2, int c2)
{
    int r, c;
    for (r = 0; r < sz; r++)
    {
        for (c = 0; c < sz; c++)
        {
            putchar((r == r1 || r == r2) && (c == c1 || c == c2) ? '#' : '.');
        }
        putchar('\n');
    }
    putchar('\n');
}

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    long long int res = 0;
    int i, j, sz, x, y;
    char **grid;

    fp = open_input(INPUT_FILE(DAY));
    i = 0;

    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s\n", line);

        if (i == 0)
        {
            sz = str_length(line);
            grid = init_2d_char(sz + 1, sz + 1); //Can assume input is square
        }

        copy_str(line, grid[i], sz);
        i++;
    }

    for (i = 0; i < sz; i++)
    {
        for (j = 0; j < sz; j++)
        {
            if (grid[i][j] != '#')
                {
                    continue;
                }
            
            for (x = 1; x < sz; x++)
            {
                for (y = 0; y < sz; y++)
                {
                    int r1 = i + x,     c1 = j + y;
                    int r2 = i + x - y, c2 = j + y + x;
                    int r3 = i - y,     c3 = j + x;
                    if (is_inbounds(sz, sz, r1, c1) && is_inbounds(sz, sz, r2, c2) && is_inbounds(sz, sz, r3, c3) &&
                        grid[r1][c1] == '#' && grid[r2][c2] == '#' && grid[r3][c3] == '#')
                    {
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
    print_results_ll(__FILE__ " (" INPUT_MODE ")", res);
}
