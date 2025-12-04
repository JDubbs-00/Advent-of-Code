#include "../utl.h"

//#define TEST
#define REAL

// GUESSES:

typedef struct
{
    int score;
    direction in_to_next;
    direction out_from_self;
    bool valid;
    int x;
    int y;
} connection;

coordinates s, e;
bool **explored;
int min_score, size, int_cnt, s_index, e_index;
char **map;
coordinates *intersections;
connection **connections;

// void explore(int x, int y, int score, direction dir)
// {
//     if (score > min_score)
//     {
//         return;
//     }

//     if (x == e.x && y == e.y)
//     {
//         min_score = MIN(score, min_score);
//         printf("Min score: %d\n", min_score);
//         return;
//     }

//     explored[x][y] = true;

//     if (x > 0 && map[x - 1][y] != '#' && !explored[x - 1][y])
//     {
//         explore(x - 1, y, score + (dir != UP ? 1001 : 1), UP);
//     }
//     if (y > 0 && map[x][y - 1] != '#' && !explored[x][y - 1])
//     {
//         explore(x, y - 1, score + (dir != LEFT ? 1001 : 1), LEFT);
//     }
//     if (x < size - 1 && map[x + 1][y] != '#' && !explored[x + 1][y])
//     {
//         explore(x + 1, y, score + (dir != DOWN ? 1001 : 1), DOWN);
//     }
//     if (y < size - 1 && map[x][y + 1] != '#' && !explored[x][y + 1])
//     {
//         explore(x, y + 1, score + (dir != RIGHT ? 1001 : 1), RIGHT);
//     }

//     explored[x][y] = false;
// }

bool is_intersection(int x, int y)
{
    int cnt;

    if (map[x][y] == '.')
    {
        cnt = 0;
        if (map[x - 1][y] == '.')
        {
            cnt++;
        }
        if (map[x][y - 1] == '.')
        {
            cnt++;
        }
        if (map[x + 1][y] == '.')
        {
            cnt++;
        }
        if (map[x][y + 1] == '.')
        {
            cnt++;
        }
        if (cnt > 2)
        {
            return true;
        }
    }

    return false;
}

int search(int x, int y)
{
    for (int i = 0; i < int_cnt; i++)
    {
        if (intersections[i].x == x && intersections[i].y == y)
        {
            return i;
        }
    }

    printf("An intersection should have been found!\n");
    exit(-1);
}

void link(int x, int y, int score, connection *c, direction out, direction in)
{
    if (is_intersection(x, y)
    || (intersections[s_index].x == x && intersections[s_index].y == y)
    || (intersections[e_index].x == x && intersections[e_index].y == y))
    {
        int index = search(x, y);
        c[index].in_to_next = in;
        c[index].out_from_self = out;
        c[index].score = score;
        c[index].valid = true;
        c[index].x = x;
        c[index].y = y;
        return;
    }

    if (x > 0 && map[x - 1][y] != '#' && in != DOWN)
    {
        link(x - 1, y, score + (in != UP ? 1001 : 1), c, out, UP);
    }
    else if (y > 0 && map[x][y - 1] != '#' && in != RIGHT)
    {
        link(x, y - 1, score + (in != LEFT ? 1001 : 1), c, out, LEFT);
    }
    else if (x < size - 1 && map[x + 1][y] != '#' && in != UP)
    {
        link(x + 1, y, score + (in != DOWN ? 1001 : 1), c, out, DOWN);
    }
    else if (y < size - 1 && map[x][y + 1] != '#' && in != LEFT)
    {
        link(x, y + 1, score + (in != RIGHT ? 1001 : 1), c, out, RIGHT);
    }
}

void get_connections()
{
    coordinates *intersection;

    for (int i = 0; i < int_cnt; i++)
    {
        intersection = &intersections[i];

        if (intersection->x > 0 && map[intersection->x - 1][intersection->y] != '#')
        {
            link(intersection->x - 1, intersection->y, i == s_index ? 1001 : 1, connections[i], UP, UP);
        }
        if (intersection->y > 0 && map[intersection->x][intersection->y - 1] != '#')
        {
            link(intersection->x, intersection->y - 1, i == s_index ? 1001 : 1, connections[i], LEFT, LEFT);
        }
        if (intersection->x < size - 1 && map[intersection->x + 1][intersection->y] != '#')
        {
            link(intersection->x + 1, intersection->y, i == s_index ? 1001 : 1, connections[i], DOWN, DOWN);
        }
        if (intersection->y < size - 1 && map[intersection->x][intersection->y + 1] != '#')
        {
            link(intersection->x, intersection->y + 1, 1, connections[i], RIGHT, RIGHT);
        }
    }
}

void traverse(int c_index, int score, direction from)
{
    int i;

    if (score > min_score)
    {
        return;
    }

    if (c_index == e_index)
    {
        min_score = MIN(score, min_score);
        printf("New best score: %d\n", min_score);
        return;
    }

    for (i = int_cnt - 1; i >= 0; i--)
    {
        connection *c = &connections[c_index][i];
        if (c->valid && !explored[c->x][c->y])
        {
            explored[c->x][c->y] = true;
            traverse(i, score + c->score + (from != c->out_from_self ? 1000 : 0), c->in_to_next);
            explored[c->x][c->y] = false;
        }
    }
}

int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    int res, i, j, size2;

    #ifdef TEST
    fp = fopen("input/day_16_example_input.txt", "r");
    size = 17;
    #endif
    #ifdef REAL
    fp = fopen("input/day_16_input.txt", "r");
    size = 141;
    #endif
    if (fp == NULL)
    {
        printf("Input file not found.");
        return 0;
    }

    size2 = size * size / 2;
    map = init_2d_char(size + 1, size);
    explored = init_2d_bool(size, size);
    intersections = _malloc(size2 * sizeof(coordinates));
    connections = _malloc(size2 * sizeof(connection *));
    for (i = 0; i < size2; i++)
    {
        connections[i] = _malloc(size2 * sizeof(connections));
    }
    i = 0;
    int_cnt = 0;
    min_score = INT32_MAX;

    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s", line);

        copy_str(line, map[i], size);
        j = find_in_str(map[i], 'S');
        if (j != -1)
        {
            map[i][j] = '.';
            s.x = i;
            s.y = j;
        }
        j = find_in_str(map[i], 'E');
        if (j != -1)
        {
            map[i][j] = '.';
            e.x = i;
            e.y = j;
        }

        i++;
    }

    for (i = 1; i < size - 1; i++)
    {
        for (j = 1; j < size - 1; j++)
        {
            if (is_intersection(i, j))
            {
                intersections[int_cnt].x = i;
                intersections[int_cnt++].y = j;
            }
        }
    }

    intersections[int_cnt].x = s.x;
    intersections[int_cnt].y = s.y;
    s_index = int_cnt;
    int_cnt++;

    intersections[int_cnt].x = e.x;
    intersections[int_cnt].y = e.y;
    e_index = int_cnt;
    int_cnt++;

    get_connections();

    traverse(s_index, 0, UP);
    // explore(s.x, s.y, 0, RIGHT);

    res = min_score;

    // for (i = 0; i < int_cnt; i++)
    // {
    //     for (j = 0; j < int_cnt; j++)
    //     {
    //         if (connections[i][j].score != 0)
    //         {
    //             printf("(%d, %d) to (%d, %d) - score: %d\n", intersections[i].x, intersections[i].y, connections[i][j].x, connections[i][j].y, connections[i][j].score);
    //         }
    //     }
    // }

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results("Minimum score", res);
}
