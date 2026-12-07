#ifndef QUICKSEARCH_APP_H
#define QUICKSEARCH_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOOK_CAP 512
#define HISTORY_CAP 4096
#define TITLE_MAX 80
#define AUTHOR_MAX 60
#define SUMMARY_MAX 200
#define TOKEN_MAX 10
#define TOKEN_LEN 256
#define LINE_MAX_LEN 2048

typedef struct {
    int id;
    int year;
    int score;
    char title[TITLE_MAX + 1];
    char author[AUTHOR_MAX + 1];
    char summary[SUMMARY_MAX + 1];
} Book;

typedef struct {
    char kind[8];
    Book book;
    int book_id;
    bool was_read;
} Action;

typedef struct {
    Book books[BOOK_CAP];
    int book_count;
    int reading[BOOK_CAP];
    int reading_count;
    Action history[HISTORY_CAP];
    int history_count;
} Store;

typedef struct {
    int count;
    char values[TOKEN_MAX][TOKEN_LEN];
} TokenList;

typedef struct {
    int count;
    Book items[BOOK_CAP];
} BookList;

typedef struct {
    Book book;
    int relevance;
} Match;

typedef struct {
    int count;
    Match items[BOOK_CAP];
} MatchList;

char *trim_in_place(char *text);
bool tokenize_line(const char *line, TokenList *tokens);
bool is_ascii_digits(const char *text);
bool parse_integer(const char *text, int *value);
bool text_field(const char *text, int limit, char *dest);

void make_book(Book *book, int id, int year, int score, const char *title,
               const char *author, const char *summary);
int find_index(const Store *state, int book_id);
Book *find_book(Store *state, int book_id);
bool add_book(Store *state, const Book *book);
Book remove_index(Store *state, int index);
bool is_reading(const Store *state, int book_id);
bool add_reading(Store *state, int book_id);
bool remove_reading(Store *state, int book_id);

void ascii_lower(const char *text, char *dest);
int count_occurrences(const char *haystack, const char *needle);
int book_relevance(const Book *book, const char *needle);
void sort_matches(MatchList *matches);
void sort_books(BookList *books);

void search_matches(Store *state, const char *term, MatchList *matches);
void year_range(Store *state, int low, int high, BookList *selected);

void record_simple(Store *state, const char *kind, int book_id);
void record_book(Store *state, const char *kind, const Book *book, bool was_read);
int undo_actions(Store *state, int count);
void undo_command(Store *state, const TokenList *tokens, char **out, int *out_count);

void add_book_command(Store *state, const TokenList *tokens, char **out, int *out_count);
void update_book_command(Store *state, const TokenList *tokens, char **out, int *out_count);
void delete_book_command(Store *state, const TokenList *tokens, char **out, int *out_count);
void read_book_command(Store *state, const TokenList *tokens, char **out, int *out_count);
void drop_book_command(Store *state, const TokenList *tokens, char **out, int *out_count);

void format_stats(const Store *state, char *dest);

#endif
