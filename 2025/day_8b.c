#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:

static int *circuits;
static int **prev;
static int prev_cnt;

typedef struct
{
    int i1;
    int i2;
    long long int d;
} min_state;

bool is_valid_connection(int *circuits, int n1, int n2)
{
    int i;

    if (circuits[n1] == -1 || circuits[n2] == -1)
    {
        return true;
    }

    for (i = 0; i < prev_cnt; i++)
    {
        if (prev[i][0] == n1 && prev[i][1] == n2)
        {
            return false;
        }
    }

    return true;
}

long long int get_dist(long long int *p1, long long int *p2)
{
    long long int d1, d2, d3;
    long long int sq1, sq2, sq3;

    d1 = p1[0] - p2[0];
    d1 = ABS(d1);
    sq1 = (long long int)(d1 * d1);

    d2 = p1[1] - p2[1];
    d2 = ABS(d2);
    sq2 = (long long int)(d2 * d2);

    d3 = p1[2] - p2[2];
    d3 = ABS(d3);
    sq3 = (long long int)(d3 * d3);

    return sq1 + sq2 + sq3;
}

bool get_min_dist(long long int **list, int c, int start, int sz, min_state *s)
{
    int i;
    long long int d;

    s->i1 = c;
    s->i2 = start;
    while (!is_valid_connection(circuits, s->i1, s->i2))
    {
        s->i2++;

        if (s->i2 == sz)
        {
            return false;
        }
    }

    s->d = get_dist(list[s->i1], list[s->i2]);
    for (i = s->i2 + 1; i < sz; i++)
    {
        if (!is_valid_connection(circuits, c, i))
        {
            continue;
        }

        d = get_dist(list[c], list[i]);
        if (d < s->d)
        {
            s->i2 = i;
            s->d = d;
        }
    }

    return true;
}

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    int sz, i, j, k, c, connections, m, n;
    min_state state, min;
    long long int res;
    int *commas, *counts;
    long long int **pos;

    #ifdef TEST
    fp = fopen("input/day_8_example_input.txt", "r");
    sz = 20;
    connections = 10;
    #endif
    #ifdef REAL
    fp = fopen("input/day_8_input.txt", "r");
    sz = 1000;
    connections = 1000;
    #endif
    if (fp == NULL)
    {
        printf("Input file not found.");
        return 0;
    }

    circuits = _malloc(sz * sizeof(int));
    pos = init_2d_ll(3, sz);
    prev = init_2d_int(2, connections);
    i = 0;
    prev_cnt = 0;

    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s", line);

        (void)get_occurences(line, ',', &commas, 2);

        pos[i][0] = str_to_ll(&line[0], ',');
        pos[i][1] = str_to_ll(&line[commas[0] + 1], ',');
        pos[i][2] = str_to_ll(&line[commas[1] + 1], '\0');

        i++;
    }

    for (i = 0; i < sz; i++)
    {
        circuits[i] = -1;
    }

    for (i = 0, c = 0; i < connections; i++)
    {
        state.i1 = 0;
        state.i2 = state.i1 + 1;
        while (!is_valid_connection(circuits, state.i1, state.i2))
        {
            state.i2++;
        }
        state.d = get_dist(pos[state.i1], pos[state.i2]);

        for (j = 0; j < sz - 1; j++)
        {
            if (!get_min_dist(pos, j, j + 1, sz, &min))
            {
                continue;
            }

            if (min.d < state.d)
            {
                state = min;
            }
        }

        if (circuits[state.i1] == -1 && circuits[state.i2] == -1)
        {
            circuits[state.i1] = c;
            circuits[state.i2] = c;
            c++;
        }
        else if (circuits[state.i1] == circuits[state.i2])
        {
            //no-op
        }
        else if (circuits[state.i1] != -1 && circuits[state.i2] != -1)
        {
            j = circuits[state.i1];
            k = circuits[state.i2];

            if (k < j)
            {
                j = k;
                k = circuits[state.i1];
            }

            for (m = 0; m < sz; m++)
            {
                if (circuits[m] != -1)
                {
                    if (circuits[m] == k)
                    {
                        circuits[m] = j;
                    }
                    else if (circuits[m] > k)
                    {
                        circuits[m]--;
                    }
                }
            }

            c--;
        }
        else if (circuits[state.i1] != -1)
        {
            circuits[state.i2] = circuits[state.i1];
        }
        else
        {
            circuits[state.i1] = circuits[state.i2];
        }

        prev[prev_cnt][0] = state.i1;
        prev[prev_cnt][1] = state.i2;
        prev_cnt++;

        printf("Connection %d formed\n", prev_cnt);
    }

    counts = _malloc(c * sizeof(int));
    for (i = 0; i < c; i++)
    {
        counts[i] = count_occurences_int(circuits, sz, i);
    }

    merge_sort(counts, 0, c - 1);
    res = (long long int)(counts[c - 1] * counts[c - 2] * counts[c - 3]);

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll("Largest circuits product", res);
}
