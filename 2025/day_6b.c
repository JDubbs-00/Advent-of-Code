#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:

typedef long long int (* symbol_func_type)(int *arr, int cnt);

long long int add(int *arr, int cnt)
{
    return sum(arr, cnt);
}

long long int mult(int *arr, int cnt)
{
    long long int res = 1;
    for (int i = 0; i < cnt; i++)
    {
        res *= (long long int)arr[i];
    }

    return res;
}

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char **line;
    char *t;
    int line_sz, i, j, k, n;
    int problem_cnt; //# of columns
    int nums_per_problem; //# of rows
    long long int **problems;
    int *arr;
    long long int res;
    symbol_func_type *ops;

    #ifdef TEST
    fp = fopen("input/day_6_example_input.txt", "r");
    line_sz = 20;
    problem_cnt = 4;
    nums_per_problem = 3;
    #endif
    #ifdef REAL
    fp = fopen("input/day_6_input.txt", "r");
    line_sz = 3800;
    problem_cnt = 1000;
    nums_per_problem = 4;
    #endif
    if (fp == NULL)
    {
        printf("Input file not found.");
        return 0;
    }

    line = init_2d_char(line_sz, nums_per_problem + 1);
    problems = init_2d_ll(problem_cnt, nums_per_problem);
    ops = _malloc(problem_cnt * sizeof(symbol_func_type *));
    arr = _malloc(MAX_DIGITS_LL * sizeof(int));
    t = _malloc(nums_per_problem + 2);
    i = 0;

    while ((fgets(line[i], line_sz, fp)) != NULL)
    {
        clean_input(line[i]);
        //printf("%s", line);

        if(is_op(line[i][0]))
        {
            j = 0; //full line iterator
            k = 0; //symbols seen
            while (line[i][j] != '\0')
            {
                while (line[i][j] == ' ')
                {
                    j++;
                }
                if (line[i][j] == '+')
                {
                    ops[k] = add;
                    j++;
                    k++;
                }
                else if (line[i][j] == '*')
                {
                    ops[k] = mult;
                    j++;
                    k++;
                }
                else if (line[i][j] != '\0' || k != problem_cnt)
                {
                    printf("Error getting symbol %d\n", k);
                    return -1;
                }
            }

            break;
        }

        i++;
    }

    for (i = 0, k = 0, res = 0, n = 0; line[0][i] != '\0'; i++)
    {
        for (j = 0; j < nums_per_problem; j++)
        {
            t[j] = line[j][i];
        }

        if (count_occurences(t, ' ') == nums_per_problem)
        {
            res += ops[k](arr, n);

            k++; //symbol iterator
            n = 0;

            continue;
        }
        j = 0;
        while (t[j] == ' ')
        {
            j++;
        }
        arr[n] = str_to_int(&t[j], ' ');

        n++; //nums in current problem
    }

    res += ops[k](arr, n);

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll("Problem answers sum", res);
}
