//#define MAX_LINE_LEN 4096 // Uncomment for long input lines (default 256); must stay above the include
#include "../utl.h"

#define DAY 5

// GUESSES:
// 14408 - low

typedef uint8 button_type;
enum {
    APPEND,
    MULT,
    DIV,
    REPLACE,
    OCT,
    BKSP
};

typedef struct
{
    int n1;
    int n2;
    button_type type;
} button;

button *buttons;
int cnt;
long long int *seen;
int seen_cnt;

long long int to_octal(long long int n)
{
    long long int res = 0;
    long long int place = 1;

    while (n > 0)
    {
        res += (n % 8) * place;
        n /= 8;
        place *= 10;
    }
    return res;
}

long long int replace_digit(long long int value, int from, int to)
{
    long long int res = 0;
    long long int place = 1;

    // A screen showing 0 has one digit, 0, which the loop below would never see
    if (value == 0)
    {
        return (from == 0) ? to : 0;
    }

    while (value > 0)
    {
        int digit = value % 10;
        if (digit == from)
        {
            digit = to;
        }
        res += digit * place;
        value /= 10;
        place *= 10;
    }
    return res;
}

// Applies one press to value, writing the result to out. Returns false if the press isn't allowed.
bool apply_button(button *b, long long int screen, long long int *out)
{
    switch (b->type)
    {
        case APPEND:
            *out = screen * 10 + b->n1;
            break;
        case MULT:
            *out = screen * b->n1;
            break;
        case DIV:
            if (b->n1 == 0)
            {
                return false;
            }
            *out = screen / b->n1;
            break;
        case REPLACE:
            *out = replace_digit(screen, b->n1, b->n2);
            break;
        case OCT:
            *out = to_octal(screen);
            break;
        case BKSP:
            *out = screen / 10;
            break;
        default:
            return false;
    }
    return true;
}

void press_all(long long int value, int depth)
{
    int i;
    long long int next;

    if (depth == 3)
    {
        add_sorted_unique_ll(seen, &seen_cnt, value);
        return;
    }

    for (i = 0; i < cnt; i++)
    {
        if (!apply_button(&buttons[i], value, &next))
        {
            continue;
        }

        press_all(next, depth + 1);  // recurse; value is a copy, so nothing to undo
    }
}


int main(int argc, char *argv[])
{
    clock_t start = clock();
    FILE *fp;
    char *line = _malloc(MAX_LINE_LEN);
    long long int res = 0;
    int *lb, *rb, i;
    char temp[16];

    fp = open_input(INPUT_FILE(DAY));

    while ((fgets(line, MAX_LINE_LEN, fp)) != NULL)
    {
        clean_input(line);
        //printf("%s\n", line);

        cnt = get_occurences(line, '[', &lb, 16);
        if (get_occurences(line, ']', &rb, 16) != cnt) {
            printf("Error: inconsistent number of occurrences of brackets.\n");
            exit(-1);
        }

        buttons = _malloc(sizeof(button) * cnt);
        seen = _malloc(sizeof(long long int) * cnt * cnt * cnt);
        seen_cnt = 0;

        for (i = 0; i < cnt; i++)
        {
            copy_str(&line[lb[i] + 1], temp, rb[i] - lb[i] - 1);
            // printf("%s\n", temp);
            if(temp[0] == '*')
            {
                buttons[i].type = MULT;
                buttons[i].n1 = str_to_int(&temp[1], ']');
            }
            else if(temp[0] == '/')
            {
                buttons[i].type = DIV;
                buttons[i].n1 = str_to_int(&temp[1], ']');
            }
            else if(temp[0] == 'o')
            {
                buttons[i].type = OCT;
            }
            else if(temp[0] == 'b')
            {
                buttons[i].type = BKSP;
            }
            else if(is_in_str(temp, '>'))
            {
                buttons[i].type = REPLACE;
                buttons[i].n1 = str_to_int(&temp[0], '-');
                buttons[i].n2 = str_to_int(&temp[get_x_occurence(temp, '>', 1) + 1], ']');
            }
            else
            {
                buttons[i].type = APPEND;
                buttons[i].n1 = str_to_int(&temp[0], ']');
            }
        }
    }

    press_all(0, 0);
    res = sum_ll(seen, seen_cnt);

    if (ferror(fp)) printf("Error reading file.");
    fclose(fp);
    emancipation_proclamation();
    print_time(start, clock());
    print_malloced_mem();
    print_results_ll(__FILE__ " (" INPUT_MODE ")", res);
}
