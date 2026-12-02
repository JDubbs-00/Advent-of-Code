#include "../utl.h"

#define DAY 1

// GUESSES:

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    long long int res = 0;
    int max, *hash, i;
    int max_ids[3] = {0, 0, 0};
    int max_cnts[3] = {0, 0, 0};

    #ifdef REAL
    max = 1000;
    #else
    max = 100;
    #endif

    hash = _malloc(max * sizeof(int));

    fp = open_input(INPUT_FILE(DAY));

    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s\n", line);

        hash[str_to_int(line, '\n')]++;
    }

    for (i = 1; i < max; i++)
    {
        if (hash[i] > 0)
        {
            //printf("%d: %d\n", i, hash[i]);
            if (hash[i] > max_cnts[0])
            {
                max_cnts[2] = max_cnts[1];
                max_cnts[1] = max_cnts[0];
                max_cnts[0] = hash[i];

                max_ids[2] = max_ids[1];
                max_ids[1] = max_ids[0];
                max_ids[0] = i;
            }
            else if (hash[i] > max_cnts[1])
            {
                max_cnts[2] = max_cnts[1];
                max_cnts[1] = hash[i];

                max_ids[2] = max_ids[1];
                max_ids[1] = i;
            }
            else if (hash[i] > max_cnts[2])
            {
                max_cnts[2] = hash[i];
                max_ids[2] = i;
            }
        }
    }

    res = max_ids[0] * max_ids[1] * max_ids[2];

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll(__FILE__ " (" INPUT_MODE ")", res);
}
