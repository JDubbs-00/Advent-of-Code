#define MAX_LINE_LEN (4096 * 7) // Uncomment for long input lines (default 256); must stay above the include
#include "../utl.h"

#define DAY 4

// GUESSES:

// Can s (with '?' wildcards) be made by repeating some pattern of length p?
// Every letter at positions k, k+p, k+2p, ... must agree; a conflict rules out p immediately.
// On success, pattern holds the pattern ('?' where any letter works). pattern must hold p + 1 chars.
bool fits_period(const char *s, int len, int p, char *pattern)
{
    int i;
    for (i = 0; i < p; i++)
    {
        pattern[i] = '?';
    }
    pattern[p] = '\0';

    for (i = 0; i < len; i++)
    {
        if (s[i] == '?')
        {
            continue;
        }

        if (pattern[i % p] == '?')
        {
            pattern[i % p] = s[i];      // first letter seen at this position
        }
        else if (pattern[i % p] != s[i])
        {
            return false;               // two different letters: impossible
        }
    }
    return true;
}

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    char *pattern = _malloc(MAX_LINE_LEN);
    long long int res = 0;
    int i, len;

    fp = open_input(INPUT_FILE(DAY));
    len = 0;

    while ((fgets(&line[len], MAX_LINE_LEN - len, fp)) != NULL)
    {
        clean_input(line);
        len = str_length(line);
    }

    // printf("Smushed barcode: %s\n", line);
    // printf("Length: %d\n", len);
    // printf("Missing colors: %d\n", count_occurences(line, '?'));

    // Shortest pattern length that fits; i == len always fits, so this always ends
    i = 1;
    while (!fits_period(line, len, i, pattern))
    {
        i++;
    }

    // printf("Match found using %s. Length: %d\n", pattern, i);
    res = i;

    if (ferror(fp))
    {
        printf("Error reading file.");
    }
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll(__FILE__ " (" INPUT_MODE ")", res);
}
