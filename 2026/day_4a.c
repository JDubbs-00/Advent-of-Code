//#define MAX_LINE_LEN 4096 // Uncomment for long input lines (default 256); must stay above the include
#include "../utl.h"

#define DAY 4

// GUESSES:
// 5913 - low

bool check(char *s, int len, char *pattern, int pattern_len)
{
    int i, j;
    for (i = 0; i <= len; i += pattern_len)
    {
        for (j = 0; j < pattern_len; j++)
        {
            if (i + j == len)
            {
                return true;
            }
            if (s[i + j] != pattern[j] && s[i + j] != '?')
            {
                return false;
            }
        }
    }
    return false;
}

#define ROYGBV "roygbv"
#define ROYGBV_CNT 6

// Writes the next combination of ROYGBV letters of length len into out (null-terminated).
// Starts at "rrr...", ends at "vvv...", 6^len combinations in total.
// Returns false once every combination has been returned, and resets so the next call starts over.
// Calling with a different len also starts over. out must hold at least len + 1 chars.
// Calling with len 0 just resets the state (out is not touched, may be NULL) and returns false.
bool next_combo(int len, char *out)
{
    static int idx[MAX_LINE_LEN];
    static int cur_len = -1;
    static bool started = false;
    int i;

    if (len == 0)
    {
        started = false;
        return false;
    }

    if (!started || len != cur_len)
    {
        cur_len = len;
        started = true;
        for (i = 0; i < len; i++) idx[i] = 0;
    }
    else
    {
        // Odometer: bump the last letter, carrying leftwards when it wraps past 'v'
        for (i = len - 1; i >= 0; i--)
        {
            if (++idx[i] < ROYGBV_CNT) break;
            idx[i] = 0;
        }
        if (i < 0)
        {
            started = false;
            return false;
        }
    }

    for (i = 0; i < len; i++) out[i] = ROYGBV[idx[i]];
    out[len] = '\0';
    return true;
}

// Copies s to out, replacing each target character in turn with the next character of fill
// (e.g. "a?b?" + "xy" --> "axby"). Stops filling if fill runs out. out may be the same as s.
// Returns the number of characters replaced.
int fill_char(const char *s, char target, const char *fill, char *out)
{
    int i, f = 0;
    for (i = 0; s[i] != '\0'; i++)
    {
        out[i] = (s[i] == target && fill[f] != '\0') ? fill[f++] : s[i];
    }
    out[i] = '\0';
    return f;
}

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    char *copy = _malloc(MAX_LINE_LEN);
    long long int res = 0;
    bool match;
    int i, q, len;
    char *combo = _malloc(MAX_LINE_LEN);

    fp = open_input(INPUT_FILE(DAY));

    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s\n", line);

        match = false;
        i = 0;
        len = str_length(line);
        while(!match)
        {
            i++;
            if( line[i] == '\0')
            {
                match = true;
                // printf("Match of %s found using %s. Length: %d\n", line, line, i);
            }
            else
            {
                next_combo(0, NULL);
                copy_str(line, copy, i);
                q = count_occurences(copy, '?');
                if (q == 0)
                {
                    match = check(line, len, line, i);
                    // if (match) printf("Match of %s found using %.*s. Length: %d\n", line, i, line, i);
                }
                else
                {
                    while (next_combo(q, combo) && !match)
                    {
                        fill_char(line, '?', combo, copy);
                        match = check(line, len, copy, i);
                        // if (match) printf("Match of %s found using %.*s. Length: %d\n", line, i, copy, i);
                    }
                }
            }
        }
        res += i;
    }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll(__FILE__ " (" INPUT_MODE ")", res);
}
