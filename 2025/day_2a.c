#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN * 3);
    int c, len, mid;
    long long int s, e, i, res;
    char ns[20];

    #ifdef TEST
    fp = fopen("input/day_2_example_input.txt", "r");
    #endif
    #ifdef REAL
    fp = fopen("input/day_2_input.txt", "r");
    #endif
    if (fp == NULL)
    {
        printf("Input file not found.");
        return 0;
    }

    res = 0;
    c = 0;
    while ((fgets(line, MAX_LINE_LEN * 3, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s", line);
        
        len = str_length(line);
        line[len] = ',';
        line[len + 1] = '\0';
        
        while (line[c] != '\0')
        {
            s = str_to_ll(&line[c], '-');
            c += get_x_occurence(&line[c], '-', 1) + 1;
            e = str_to_ll(&line[c], ',');
            c += get_x_occurence(&line[c], ',', 1) + 1;

            for (i = s; i <= e; i++)
            {
                ll_to_str(i, ns);
                len = str_length(ns);
                if (len % 2 == 1)
                {
                    continue;
                }

                mid = len / 2;
                if( str_equals_length(&ns[0], &ns[mid], mid))
                {
                    res += i;
                }
            }
        }
    }    

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll("Invalid ID sum", res);
}
