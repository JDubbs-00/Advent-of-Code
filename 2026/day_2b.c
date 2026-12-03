#define MAX_LINE_LEN 1080 // Must be above the include; increase for long input lines
#include "../utl.h"

#define DAY 2

// GUESSES:

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    long long int res = 0;
    int *map = _malloc(ASCII_LOWER_Z * sizeof(int));
    int *hash = _malloc(ASCII_LOWER_Z * sizeof(int));
    int i, n, j;
    char prev = 'r';
    const char *roygbv = "roygbv";
    int indexes[6] = {0, 5, 4, 3, 2, 1};

    fp = open_input(INPUT_FILE(DAY));

    for (i = 0; i < 6; i++)
    {
        map[roygbv[i]] = i;
    }

    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s\n", line);

        for (i = 0; line[i] != '\0'; i++)
        {
            hash[line[i]]++;
        }
    }

    for (i = 0; i < 6; i++)
    {
        j = indexes[i];
        if (hash[roygbv[j]] > 0)
        {
            n = map[roygbv[j]] - map[prev];
            if (n <= 0) n += 6;
            res += n + ((hash[roygbv[j]] - 1) * 6);
            prev = roygbv[j];
        }
    } 

    // for (i = 0; line[i] != '\0'; i++)
    //     {
    //         n = map[line[i]] - map[prev];
    //         if (n <= 0) n += 6;
    //         //printf("Distance: %d\n", n);
    //         res+= n;
    //         prev = line[i];
    //     }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll(__FILE__ " (" INPUT_MODE ")", res);
}
