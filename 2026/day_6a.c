//#define MAX_LINE_LEN 4096 // Uncomment for long input lines (default 256); must stay above the include
#include "../utl.h"

#define DAY 6
#define MAX_NODES 4096  // Highest node id + 1 must fit (real input goes up to 2026)

// GUESSES:
// 2026 - high

typedef struct
{
    int connections[4];
    int cnt;
} connection;

// Adds b to a's connections, unless it's already there
void add_connection(connection *c, int a, int b)
{
    if (!is_in_int_arr(c[a].connections, c[a].cnt, b))
    {
        c[a].connections[c[a].cnt++] = b;
    }
}

// Removes b from a's connections (one direction only). Returns true if b was there.
// Order isn't kept: the last connection is moved into the gap.
bool remove_connection(connection *c, int a, int b)
{
    int idx = search_int(c[a].connections, c[a].cnt, b);
    if (idx == -1)
    {
        return false;
    }

    c[a].cnt--;
    c[a].connections[idx] = c[a].connections[c[a].cnt];
    return true;
}

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    long long int res = 0;
    int max = 0;
    int n, i, j, cnt, l;
    int* marked = _malloc(MAX_NODES * sizeof(int));
    int neighbours[4];
    connection *c = _malloc(MAX_NODES * sizeof(connection));

    fp = open_input(INPUT_FILE(DAY));

    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s\n", line);

        n = str_to_int(line, '-');
        max = MAX(max, n);
        // Split into a temporary list, then link both ways, so earlier links to n aren't overwritten
        cnt = split_to_int(neighbours, 4, &line[get_first_occurence(line, '-') + 1], ',');
        for (i = 0; i < cnt; i++)
        {
            j = neighbours[i];
            max = MAX(max, j);
            add_connection(c, n, j);
            add_connection(c, j, n);
        }
    }

    for (i = 0, l = 0; i <= max; i++)
    {
        if (c[i].cnt > 0)
        {
            l++;
        }
    }

    l = sqrt(l);
    // printf("Side length of square: %d\n", l);
    for( ; l > 1; l -= 2)
    {
        for (i = 0, cnt = 0; i <= max; i++)
        {
            if (c[i].cnt == 2 || c[i].cnt == 3)
            {
                marked[cnt++] = i;
            }
        }

        for (i = 0; i < cnt; i++)
        {
            n = marked[i];
            if (c[n].cnt == 3)
            {
                for (j = 0; j < c[n].cnt; j++)
                {
                    if (c[c[n].connections[j]].cnt == 4 && remove_connection(c, c[n].connections[j], n))
                    {
                        break;
                    }
                }
            }
            c[n].cnt = 0;
        }
    }

    if (l != 1)
    {
        printf("Onion is gone, reduced to atoms.\n");
        exit(-1);
    }

    for (i = 0; i <= max; i++)
    {
        if (c[i].cnt > 0)
        {
            res = i;
        }
    }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);

    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll(__FILE__ " (" INPUT_MODE ")", res);
}
