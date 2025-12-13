#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:

typedef struct
{
    int i1;
    int i2;
    long long int d;
} connection;

void _merge(connection *arr, int l, int m, int r)
{
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;
    connection *L, *R;

    L = malloc(n1 * sizeof(connection));
    R = malloc(n2 * sizeof(connection));

    for (i = 0; i < n1; i++)
    {
        L[i] = arr[l + i];
    }
    for (j = 0; j < n2; j++)
    {
        R[j] = arr[m + 1 + j];
    }

    i = 0;
    j = 0;
    k = l;
    while (i < n1 && j < n2)
    {
        if (L[i].d <= R[j].d)
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

void _merge_sort(connection *arr, int l, int r)
{
    if (l < r)
    {
        int m = l + (r - l) / 2;

        _merge_sort(arr, l, m);
        _merge_sort(arr, m + 1, r);

        _merge(arr, l, m, r);
    }
}

long long int get_dist(long long int *p1, long long int *p2)
{
    long long int d1, d2, d3, sq1, sq2, sq3;

    d1 = p1[0] - p2[0];
    d1 = ABS(d1);
    sq1 = (d1 * d1);

    d2 = p1[1] - p2[1];
    d2 = ABS(d2);
    sq2 = (d2 * d2);

    d3 = p1[2] - p2[2];
    d3 = ABS(d3);
    sq3 = (d3 * d3);

    return sq1 + sq2 + sq3;
}

bool all_connected(int *cons, int sz)
{
    int i;

    if (cons[0] == -1)
    {
        return false;
    }

    for ( i = 0; i < sz; i++)
    {
        if (cons[i] != cons[0])
        {
            return false;
        }
    }

    return true;
}

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    int sz, i, j, k, m, c;
    connection *cons, *cur;
    long long int res;
    int *commas, *unique_cons;
    long long int **pos;

    #ifdef TEST
    fp = fopen("input/day_8_example_input.txt", "r");
    sz = 20;
    #endif
    #ifdef REAL
    fp = fopen("input/day_8_input.txt", "r");
    sz = 1000;
    #endif
    if (fp == NULL)
    {
        printf("Input file not found.");
        return 0;
    }

    pos = init_2d_ll(3, sz);
    i = 0;
    cons = _malloc((sz * (sz - 1) / 2) * sizeof(connection));
    c = 0;
    unique_cons = _malloc(sz * sizeof(int));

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

    for (i = 0; i < sz - 1; i++)
    {
        for (j = i + 1; j < sz; j++)
        {
            cons[c].d = get_dist(pos[i], pos[j]);
            cons[c].i1 = i;
            cons[c].i2 = j;

            c++;
        }
    }

    _merge_sort(cons, 0, c - 1);

    for (i = 0; i < sz; i++)
    {
        unique_cons[i] = -1;
    }

    for (i = 0, c = 0; c != 1 || !all_connected(unique_cons, sz); i++)
    {
        cur = &cons[i];

        if (unique_cons[cur->i1] == -1 && unique_cons[cur->i2] == -1)
        {
            unique_cons[cur->i1] = c;
            unique_cons[cur->i2] = c;

            c++;
        }
        else if (unique_cons[cur->i1] == unique_cons[cur->i2])
        {
            //no-op
        }
        else if (unique_cons[cur->i1] != -1 && unique_cons[cur->i2] != -1)
        {
            j = unique_cons[cur->i1];
            k = unique_cons[cur->i2];

            if (k < j)
            {
                j = k;
                k = unique_cons[cur->i1];
            }

            for (m = 0; m < sz; m++)
            {
                if (unique_cons[m] != -1)
                {
                    if (unique_cons[m] == k)
                    {
                        unique_cons[m] = j;
                    }
                    else if (unique_cons[m] > k)
                    {
                        unique_cons[m]--;
                    }
                }
            }

            c--;
        }
        else if (unique_cons[cur->i1] != -1)
        {
            unique_cons[cur->i2] = unique_cons[cur->i1];
        }
        else
        {
            unique_cons[cur->i1] = unique_cons[cur->i2];
        }
    }

    i--;
    res = pos[cons[i].i1][0] * pos[cons[i].i2][0];

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll("FInal distance from wall", res);
}
