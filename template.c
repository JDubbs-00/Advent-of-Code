//#define MAX_LINE_LEN 4096 // Uncomment for long input lines (default 256); must stay above the include
#include "../utl.h"

#define DAY {{DAY}}

// GUESSES:

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    long long int res = 0;

    fp = open_input(INPUT_FILE(DAY));



    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s\n", line);
    }



    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll(__FILE__ " (" INPUT_MODE ")", res);
}
