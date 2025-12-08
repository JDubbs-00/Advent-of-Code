#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:
// 2515897 - low
// 20303244765 - low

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
    char *line;
    int line_sz, i, j, k;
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

    line = _malloc(line_sz);
    problems = init_2d_ll(problem_cnt, nums_per_problem);
    ops = _malloc(problem_cnt * sizeof(symbol_func_type *));
    arr = _malloc(nums_per_problem * sizeof(int));
    i = 0;

    while ((fgets(line, line_sz, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s", line);

        if(is_op(line[0]))
        {
            j = 0; //full line iterator
            k = 0; //symbols seen
            while (line[j] != '\0')
            {
                while (line[j] == ' ')
                {
                    j++;
                }
                if (line[j] == '+')
                {
                    ops[k] = add;
                    j++;
                    k++;
                }
                else if (line[j] == '*')
                {
                    ops[k] = mult;
                    j++;
                    k++;
                }
                else if (line[j] != '\0' || k != problem_cnt)
                {
                    printf("Error getting symbol %d\n", k);
                    return -1;
                }
            }

            break;
        }

        j = 0; //full line iterator
        k = 0; //numbers seen
        while (line[j] != '\0')
        {
            while (line[j] == ' ')
            {
                j++;
            }
            if (is_num(line[j]))
            {
                problems[i][k] = str_to_int(&line[j], ' ');
                k++;
                while (is_num(line[j]))
                {
                    j++;
                }
            }
        }

        i++;
    }

    for (i = 0, res = 0; i < problem_cnt; i++)
    {
        for (j = 0; j < nums_per_problem; j++)
        {
            arr[j] = problems[j][i];
        }
        res += (long long int)ops[i](arr, nums_per_problem);
    }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll("Problem answers sum", res);
}
