#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

#include "mem.h"

// Input selection: compile with -DREAL (./comp.sh <day> <part> real) for the real input
#define STR_(x) #x
#define STR(x) STR_(x)
#ifdef REAL
#define INPUT_FILE(day) "input/day_" STR(day) "_input.txt"
#define INPUT_MODE "real"
#else
#define INPUT_FILE(day) "input/day_" STR(day) "_example_input.txt"
#define INPUT_MODE "example"
#endif

#define SEC_TO_MS CLOCKS_PER_SEC
// Default line length; to override, define MAX_LINE_LEN before including utl.h
#ifndef MAX_LINE_LEN
#define MAX_LINE_LEN 256
#endif

#define ABS(n) ((n < 0) ? -(n) : n)
#define MAX(n1, n2) ((n1 > n2) ? n1 : n2)
#define MIN(n1, n2) ((n1 < n2) ? n1 : n2)

#define ALPHABET_SIZE 26
#define ASCII_UPPER_A 'A'
#define ASCII_UPPER_Z 'Z'
#define ASCII_LOWER_A 'a'
#define ASCII_LOWER_Z 'z'
#define ASCII_0 '0'
#define ASCII_9 '9'
#define MAX_DIGITS 10
#define MAX_DIGITS_LL 20
#define CR 13
#define PI 3.14159265359

#define HASH_LOWER_CHAR(c) (c - ASCII_LOWER_A)
#define HASH_UPPER_CHAR(c) (c - ASCII_UPPER_A)
#define LOWER_CHAR_FROM_HASH(i) (i + ASCII_LOWER_A)
#define UPPER_CHAR_FROM_HASH(i) (i + ASCII_UPPER_A)
#define CHAR_TO_NUM(c) (c - ASCII_0)
#define NUM_TO_CHAR(n) (n + ASCII_0)
#define ITER_STR(i, str) for (i = 0; str[i] != '\0'; i++)

#define clear(p) memset((void *)(p), 0, sizeof *(p))

typedef unsigned char       uint8;
typedef unsigned short int  uint16;
typedef unsigned long int   uint32;

typedef uint8 direction;
enum {
    DIRECTION_NONE,
    UP,
    DOWN,
    LEFT,
    RIGHT,
    DIRECTION_ALL,
    DIRECTION_CNT = DIRECTION_ALL
};

typedef struct
{
    int x;
    int y;
} coordinates;

// A straight line between two coordinates
typedef struct
{
    coordinates a;
    coordinates b;
} segment;

// Is number?
bool is_num(char c)
{
    return c >= ASCII_0 && c <= ASCII_9;
}

bool is_num_str(const char *s)
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
    {
        if (!is_num(s[i]))
        {
            return false;
        }
    }
    return i != 0;
}

// Is uppercase character?
bool is_uppercase(char c)
{
    return c >= ASCII_UPPER_A && c <= ASCII_UPPER_Z;
}

// Is lowercase character?
bool is_lowercase(char c)
{
    return c >= ASCII_LOWER_A && c <= ASCII_LOWER_Z;
}

// Is math operator?
bool is_op(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// Is even?
bool is_even(int n)
{
    return n % 2 == 0;
}

// Is odd?
bool is_odd(int n)
{
    return n % 2 != 0;
}

// Is string empty?
bool is_empty_str(char *s)
{
    return s[0] == '\0';
}

// Is (x, y) pair within bounds of a grid?
bool is_inbounds(int rows, int cols, int r, int c)
{
    return r >= 0 && r < rows && c >= 0 && c < cols;
}

// Are two strings equal?
bool str_equals(const char *s1, const char *s2)
{
    return strcmp(s1, s2) == 0;
}

// Are two strings equal up to a given length?
bool str_equals_length(const char *s1, const char *s2, int length)
{
    for (int i = 0; i < length; i++)
    {
        if (s1[i] != s2[i])
        {
            return false;
        }
    }

    return true;
}

// Does a target character exist within a string? 
bool is_in_str(const char *s, char target)
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == target)
        {
            return true;
        }
    }
    return false;
}

// Does a target int exist within an array?
bool is_in_int_arr(int *arr, int size, int target)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == target) return true;
    }
    return false;
}

// Does a target large int exist within an array?
bool is_in_ll_arr(long long int *arr, int size, long long int target)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == target) return true;
    }
    return false;
}

// All arrays values are decreasing?
bool is_decreasing(int *arr, int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        if (arr[i] <= arr[i + 1])
        {
            return false;
        }
    }

    return true;
}

// All arrays values are increasing?
bool is_increasing(int *arr, int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        if (arr[i] >= arr[i + 1])
        {
            return false;
        }
    }

    return true;
}

// Number is between two values (inclusive)?
bool is_between(int min, int max, int n)
{
    return n >= min && n <= max;
}

// Large number is between two values (inclusive)?
bool is_between_ll(long int min, long int max, long int n)
{
    return n >= min && n <= max;
}

// Count the number of occurences in a hash
int count_hash(bool *arr, int size)
{
    int i, sum;
    for (i = 0, sum = 0; i < size; i++)
    {
        if (arr[i]) sum++;
    }
    return sum;
}

// Sum the indices of the true values in a hash
int sum_hash(bool *arr, int size)
{
    int i, sum;
    for (i = 0, sum = 0; i < size; i++)
    {
        if (arr[i]) sum += i;
    }
    return sum;
}

// Gets the index of the nth occurence of a character within a string
int get_x_occurence(const char *s, char target, int x)
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == target)
        {
            x--;
            if (x == 0) return i;
        }
    }
    return -1;
}

// Gets the index of the first occurence of a character within a string
int get_first_occurence(const char *s, char target)
{
    return get_x_occurence(s, target, 1);
}

// Gets the indices of occurences of a character within a string
int get_occurences(const char *s, char target, int **arr, int max)
{
    int i;
    int c = 0;
    *arr = _malloc(max * sizeof(int));
    for (i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == target)
        {
            //printf("%c found at index %d\n", target, i);
            (*arr)[c++] = i;
        }
    }
    return c;
}

// Gets the indices of occurences of a string within a string
int get_occurences_str(const char *s, const char *target, int **arr, int max)
{
    int i;
    char *substr;
    int c = 0;
    *arr = _malloc(max * sizeof(int));
    for (i = 0; s[i] != '\0'; i++)
    {
        substr = strstr(&s[i], target);
        if (substr)
        {
            i = i + (int)(substr - &s[i]);
            (*arr)[c++] = i;
        }
    }
    return c;
}

// Counts the occurences of a characer within a string
int count_occurences(char *s, char target)
{
    int i;
    int c = 0;

    for (i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == target)
        {
            c++;
        }
    }
    return c;
}

// Counts the occurences of an int within an array
int count_occurences_int(int *arr, int size, int target)
{
    int i;
    int c = 0;

    for (i = 0; i < size; i++)
    {
        if (arr[i] == target)
        {
            c++;
        }
    }
    return c;
}

// Gets the sum of all values in an array
int sum(int *arr, int size)
{
    int sum, i;
    for (i = 0, sum = 0; i < size; i++)
    {
        sum += arr[i];
    }
    return sum;
}

// Gets the sum of all values in an array
long long int sum_ll(long long int *arr, int size)
{
    long long int sum, i;
    for (i = 0, sum = 0; i < size; i++)
    {
        sum += arr[i];
    }
    return sum;
}

// Gets the minimum large int value in an array
long long int get_min_ll(long long int *arr, int size)
{
    long long int min = arr[0];
    for (int i = 1; i < size; i++)
    {
        if (arr[i] < min) min = arr[i];
    }
    return min;
}

// Gets the maximum large int value in an array
long long int get_max_ll(long long int *arr, int size)
{
    long long int max = arr[0];
    for (int i = 1; i < size; i++)
    {
        if (arr[i] > max) max = arr[i];
    }
    return max;
}

// Gets the minimum int value in an array
int get_min(int *arr, int size)
{
    int min = arr[0];
    for (int i = 1; i < size; i++)
    {
        if (arr[i] < min) min = arr[i];
    }
    return min;
}

// Gets the maximum int value in an array
int get_max(int *arr, int size)
{
    int max = arr[0];
    for (int i = 1; i < size; i++)
    {
        if (arr[i] > max) max = arr[i];
    }
    return max;
}

// Gets the differences between consecutive values in an array
int *get_diffs(int *arr, int size)
{
    int *diffs = _malloc((size - 1) * sizeof(int));
    for (int i = 0; i < size - 1; i++)
    {
        diffs[i] = arr[i] - arr[i + 1];
    }

    return diffs;
}

// Gets the index of the first occurence of a target int within an array
int search_int(int *arr, int size, int target)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == target)
        {
            return i;
        }
    }
    return -1;
}

// Gets the index of the last occurence of a target int within an array
int search_int_rev(int *arr, int size, int target)
{
    for (int i = size - 1; i >= 0; i--)
    {
        if (arr[i] == target)
        {
            return i;
        }
    }
    return -1;
}

// Gets the index of the first occurence of a target large int within an array
int search_ll(long long int *arr, int size, long long int target)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == target)
        {
            return i;
        }
    }
    return -1;
}

// Replaces a given character in a string
void str_replace(char *s, char target, char new)
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == target)
        {
            s[i] = new;
        }
    }
}

// Copies a string
void copy_str(char *from, char *to, int amount)
{
    memcpy(to, from, amount * sizeof(char));
    to[amount] = '\0';
}

// Copies a string, stops at a given terminator 
void copy_str_terminator(const char *from, char *to, char terminator)
{
    int i;
    for (i = 0; from[i] != terminator && from[i] != '\0'; i++)
    {
        to[i] = from[i];
    }
    to[i] = '\0';
}

// Copies a string, stops at given terminators
char copy_str_terminators(char *from, char *to, const char *terminators)
{
    int i;
    for (i = 0; from[i] != '\0' && !is_in_str(terminators, from[i]); i++)
    {
        to[i] = from[i];
    }
    to[i] = '\0';
    return from[i];
}

// Copies an int array
void copy_int_array(int *from, int *to, int size)
{
    memcpy(to, from, size * sizeof(int));
}

// Clears a boolean array
void clear_bool_arr(bool *arr, int size)
{
    memset(arr, 0, size * sizeof(bool));
}

// Clears an int array
void clear_int_arr(int *arr, int size)
{
    memset(arr, 0, size * sizeof(int));
}

// Clears a large int array
void clear_ll_arr(long long int *arr, int size)
{
    memset(arr, 0, size * sizeof(long long int));
}

// Initializes a 2D character array (or an array of strings)
char **init_2d_char(int cols, int rows)
{
    int i;
    char **arr = _malloc(rows * sizeof(char *));
    for (i = 0; i < rows; i++)
    {
        arr[i] = _malloc(cols * sizeof(char));
    }
    return arr;
}

// Initializes a 2D boolean array
bool **init_2d_bool(int cols, int rows)
{
    int i;
    bool **arr = _malloc(rows * sizeof(bool *));
    for (i = 0; i < rows; i++)
    {
        arr[i] = _malloc(cols * sizeof(bool));
    }
    return arr;
}

// Initializes a 2D integer array
int **init_2d_int(int cols, int rows)
{
    int i;
    int **arr = _malloc(rows * sizeof(int *));
    for (i = 0; i < rows; i++)
    {
        arr[i] = _malloc(cols * sizeof(int));
    }
    return arr;
}

// Initializes a 2D large integer array
long long int **init_2d_ll(int cols, int rows)
{
    int i;
    long long int **arr = _malloc(rows * sizeof(long long int *));
    for (i = 0; i < rows; i++)
    {
        arr[i] = _malloc(cols * sizeof(long long int));
    }
    return arr;
}

// Hashes a string (e.g. A --> 0, E --> 5, etc.)
void hash_str(char *s, int *hash)
{
    memset(hash, 0, ALPHABET_SIZE * sizeof(int));
    for (int i = 0; s[i] != '\0'; i++)
    {
        hash[HASH_LOWER_CHAR(s[i])]++;
    }
}

// Does string exist in array?
bool str_in_array(const char **arr, int size, char *target)
{
    for (int i = 0; i < size; i++)
    {
        if (str_equals(arr[i], target)) return true;
    }
    return false;
}

// Gets the index of the first occurence in a string
int find_in_str(const char *s, char target)
{
    return get_x_occurence(s, target, 1);
}

// Converts a string to an int, stops at a terminator
int str_to_int(char *s, char end)
{
    char temp[MAX_DIGITS + 1];
    int i;
    for (i = 0; i < MAX_DIGITS && s[i] != end && s[i] != '\0'; i++)
    {
        temp[i] = s[i];
    }
    temp[i] = '\0';
    //printf("%d\n", atoi(temp));
    return atoi(temp);
}

// Converts a string to a large int, stops at a terminator
long long int str_to_ll(char *s, char end)
{
    char temp[MAX_DIGITS_LL + 1];
    int i;
    for (i = 0; i < MAX_DIGITS_LL && s[i] != end && s[i] != '\0'; i++)
    {
        temp[i] = s[i];
    }
    temp[i] = '\0';
    //printf("%d\n", atoll(temp));
    return atoll(temp);
}

// Gets the length of a string
int str_length(char *s)
{
    int c = 0;
    while (s[c] != '\0') c++;
    return c;
}

void int_to_str(int n, char *s)
{
    sprintf(s, "%d", n);
}

void ll_to_str(long long int n, char *s)
{
    sprintf(s, "%lld", n);
}

void concat_str(char *s1, char *s2)
{
    copy_str(s2, s1 + str_length(s1), str_length(s2));
}

// Splits a string to an array of ints given a delimiter
int split_to_int(int *arr, int size, char *str, char delimiter)
{
    int i;
    int *occurences = NULL;
    int count = get_occurences(str, delimiter, &occurences, size);
    int c = 0;

    arr[c++] = str_to_int(str, delimiter);
    if (count == 0)
    {
        return c;   // no delimiter: the string is a single value
    }
    for (i = 0; i < count - 1; i++)
    {
        arr[c++] = str_to_int(str + occurences[i] + 1, delimiter);
    }
    arr[c++] = str_to_int(str + occurences[i] + 1, '\n');

    return c;
}

// Splits a string to an array of ints given a delimiter when the number of separate values is unknown
int split_to_int_unknown_size(int **arr, char *str, char delimiter)
{
    int size = count_occurences(str, delimiter);
    *arr = _malloc((size + 1) * sizeof(int));
    return split_to_int(*arr, size, str, delimiter);
}

// Splits a string to an array of large ints given a delimiter
int split_to_ll(long long int *arr, int size, char *str, char delimiter)
{
    int i;
    int *occurences = NULL;
    int count = get_occurences(str, delimiter, &occurences, size);
    int c = 0;

    arr[c++] = str_to_ll(str, delimiter);
    if (count == 0)
    {
        return c;   // no delimiter: the string is a single value
    }
    for (i = 0; i < count - 1; i++)
    {
        arr[c++] = str_to_ll(str + occurences[i] + 1, delimiter);
    }
    arr[c++] = str_to_ll(str + occurences[i] + 1, '\n');
    return c;
}

// Splits a string to an array of large ints given a delimiter when the number of separate values is unknown
int split_to_ll_unknown_size(long long int **arr, char *str, char delimiter)
{
    int size = count_occurences(str, delimiter);
    *arr = _malloc((size + 1) * sizeof(long long int));
    return split_to_ll(*arr, size, str, delimiter);
}

// Shifts all characters in a string from a starting index to the left
void shift_left(char *s, int index)
{
    for (int i = index; s[i] != '\0'; i++)
    {
        s[i] = s[i + 1];
    }
}

// Shift left given an index into an int array
void shift_left_arr(int *arr, int size, int index)
{
    for (int i = index; i < size; i++)
    {
        arr[i] = arr[i + 1];
    }
}

// Inserts an int into an array
void insert_into_arr(int *arr, int size, int index, int value)
{
        for (int i = size - 1; i >= index + 1; i--)
        {
            arr[i] = arr[i - 1];
        }
        arr[index] = value;
}

// Inserts value into an ascending sorted int array holding size elements, keeping it sorted.
// The array must have room for size + 1 elements. Duplicates are kept (inserted after equal values).
// Returns the new size.
int insert_sorted(int *arr, int size, int value)
{
    int lo = 0, hi = size, mid, i;

    // Binary search for the first element greater than value
    while (lo < hi)
    {
        mid = lo + (hi - lo) / 2;
        if (arr[mid] <= value)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid;
        }
    }

    for (i = size; i > lo; i--)
    {
        arr[i] = arr[i - 1];
    }
    arr[lo] = value;

    return size + 1;
}

// Inserts value into an ascending sorted large int array holding size elements, keeping it sorted.
// The array must have room for size + 1 elements. Duplicates are kept (inserted after equal values).
// Returns the new size.
int insert_sorted_ll(long long int *arr, int size, long long int value)
{
    int lo = 0, hi = size, mid, i;

    // Binary search for the first element greater than value
    while (lo < hi)
    {
        mid = lo + (hi - lo) / 2;
        if (arr[mid] <= value)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid;
        }
    }

    for (i = size; i > lo; i--)
    {
        arr[i] = arr[i - 1];
    }
    arr[lo] = value;

    return size + 1;
}

// Binary searches an ascending sorted int array for target.
// Returns the index of its first occurrence, or -1 if it isn't there.
int search_sorted(int *arr, int size, int target)
{
    int lo = 0, hi = size, mid;

    // Find the first element not less than target
    while (lo < hi)
    {
        mid = lo + (hi - lo) / 2;
        if (arr[mid] < target)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid;
        }
    }

    if (lo < size && arr[lo] == target)
    {
        return lo;
    }
    return -1;
}

// Binary searches an ascending sorted large int array for target.
// Returns the index of its first occurrence, or -1 if it isn't there.
int search_sorted_ll(long long int *arr, int size, long long int target)
{
    int lo = 0, hi = size, mid;

    // Find the first element not less than target
    while (lo < hi)
    {
        mid = lo + (hi - lo) / 2;
        if (arr[mid] < target)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid;
        }
    }

    if (lo < size && arr[lo] == target)
    {
        return lo;
    }
    return -1;
}

// Adds value to an ascending sorted int array if it isn't already there, keeping it sorted.
// The array must have room for *size + 1 elements. Updates *size when value is added.
// Returns true if value was added, false if it was already present.
bool add_sorted_unique(int *arr, int *size, int value)
{
    if (search_sorted(arr, *size, value) != -1)
    {
        return false;
    }
    *size = insert_sorted(arr, *size, value);
    return true;
}

// Adds value to an ascending sorted large int array if it isn't already there, keeping it sorted.
// The array must have room for *size + 1 elements. Updates *size when value is added.
// Returns true if value was added, false if it was already present.
bool add_sorted_unique_ll(long long int *arr, int *size, long long int value)
{
    if (search_sorted_ll(arr, *size, value) != -1)
    {
        return false;
    }
    *size = insert_sorted_ll(arr, *size, value);
    return true;
}

// Removes duplicate delimiters next to each other in a string
void remove_extra_delimiters(char *s, char delimiter)
{
    for(int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == delimiter && s[i + 1] == delimiter)
        {
            shift_left(s, i + 1);
            i--;
        }
    }
}

// Removes all occurences of a character in a string
void remove_char(char *s, char target)
{
    for(int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == target)
        {
            shift_left(s, i);
            i--;
        }
    }
}

// Opens an input file for reading; exits with a message if it's missing or empty
FILE *open_input(const char *path)
{
    FILE *fp = fopen(path, "r");
    if (fp == NULL)
    {
        printf("Input file not found: %s\n", path);
        exit(1);
    }

    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0)
    {
        printf("Input file is empty: %s\n", path);
        fclose(fp);
        exit(1);
    }
    rewind(fp);

    return fp;
}

// Removes unwanted characters when copy/pasting from a text file
void clean_input(char *s)
{
    remove_char(s, '\n');
    remove_char(s, CR);
}

// Gets the greatest common denominator of two values
long long int gcd(long long int a, long long int b)
{
    if (b == 0)
    {
        return a;
    }

    return gcd(b, a % b);
}

// Gets the least common multiple of two values
long long int lcm(long long int a, long long int b)
{
    return (a / gcd(a, b)) * b;
}

// Prints the amount of time between two time stamps
void print_time(clock_t start, clock_t end)
{
    double total_time = end - start;
    int ms = (int)(total_time / CLOCKS_PER_SEC * 1000);
    int sec = ms / 1000;
    ms = ms % 1000;
    int min = sec / 60;
    sec = sec % 60;
    printf("Total runtime: %dm %ds %dms\n", min, sec, ms);
}

// Outputs an int array
void print_int_arr(int *arr, int size)
{
    int i;
    for (i = 0; i < size - 1; i++)
    {
        printf("%d, ", arr[i]);
    }
    printf("%d\n", arr[i]);
}

// Outputs a large int array
void print_ll_arr(long long int *arr, int size)
{
    int i;
    for (i = 0; i < size - 1; i++)
    {
        printf("%lld, ", arr[i]);
    }
    printf("%lld\n", arr[i]);
}

// Outputs a string array
void print_2d_char_arr(char **arr, int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            printf("%c", arr[i][j]);
        }
        printf("\n");
    }
}

void print_bool_arr(bool *arr, int size)
{
    int i;
    for (i = 0; i < size - 1; i++)
    {
        printf("%s, ", arr[i] ? "TRUE" : "FALSE");
    }
    printf("%s\n", arr[i] ? "TRUE" : "FALSE");
}

// Merges two int arrays, utility for sorting algorithm
void merge(int *arr, int l, int m, int r)
{
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;
    int *L, *R;

    L = malloc(n1 * sizeof(int));
    R = malloc(n2 * sizeof(int));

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
        if (L[i] <= R[j])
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

//Sorts two int arrays
void merge_sort(int *arr, int l, int r)
{
    if (l < r)
    {
        int m = l + (r - l) / 2;

        merge_sort(arr, l, m);
        merge_sort(arr, m + 1, r);

        merge(arr, l, m, r);
    }
}

// Gets the distance between two points in a grid-like path
int manhattan_dist(int x, int y)
{
    return ABS(x) + ABS(y);
}

// Gets the grid (Manhattan) distance between two coordinates, moving only up/down/left/right
int grid_dist(coordinates a, coordinates b)
{
    return manhattan_dist(a.x - b.x, a.y - b.y);
}

// Gets the straight-line (Euclidean) distance between two coordinates
double straight_dist(coordinates a, coordinates b)
{
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

// Gets the squared length of a segment (exact, no floating point)
long long int segment_len_sq(segment *s)
{
    long long int dx = s->a.x - s->b.x;
    long long int dy = s->a.y - s->b.y;
    return dx * dx + dy * dy;
}

// Compares the lengths of two segments: negative if s1 is shorter, 0 if equal, positive if s1 is longer
int compare_segment_len(segment *s1, segment *s2)
{
    long long int l1 = segment_len_sq(s1);
    long long int l2 = segment_len_sq(s2);
    return (l1 > l2) - (l1 < l2);
}

// Converts degrees to radians
double degree_to_radians(double d)
{
    return (d * (PI / 180));
}

// TODO
long long int mul_inv(long long int a, long long int b)
{
    long long int t, q;
    long long int b0 = b;
    long long int x0 = 0;
    long long int x1 = 1;
    if (b == 1)
    {
        return 1;
    }
    
    while (a > 1)
    {
        q = a / b;
        t = b;
        b = a % b;
        a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    if (x1 < 0)
    {
        x1 += b0;
    }
    
    return x1;
}

// TODO
long long int chinese_remainder(int *n, int *a, int len)
{
    int p, i;
    long long int prod = 1;
    long long int sum = 0;

    for (i = 0; i < len; i++)
    {
        prod *= n[i];
    }
    for (i = 0; i < len; i++)
    {
        p = prod / n[i];
        sum += a[i] * mul_inv(p, n[i]) * p;
    }

    return sum % prod;
}

// Prints answers for sweet stars
void print_results(char *msg, int res)
{
    printf("%s: %d\n", msg, res);
}

// Prints answers for sweet stars
void print_results_ll(char *msg, long long int res)
{
    printf("%s: %lld\n", msg, res);
}