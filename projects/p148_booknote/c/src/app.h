#ifndef BOOKNOTE_APP_H
#define BOOKNOTE_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 16
#define MAX_TOKEN_LEN 32
#define MAX_RAW_LEN 96
#define MAX_TOKENS 12
#define MAX_KIND_LEN 16

#define MAX_PAGES 20000
#define MAX_WORDS 100000
#define MAX_CHAPTER 999
#define MAX_BOOKS 512
#define MAX_NOTES 4096
#define MAX_HISTORY 8192
#define MAX_UNDO 1000

#define ACT_BOOK 0
#define ACT_NOTE 1
#define ACT_REVISE 2
#define ACT_DEL 3

typedef struct {
    char bid[MAX_ID_LEN + 1];
    char title[MAX_TOKEN_LEN + 1];
    char author[MAX_TOKEN_LEN + 1];
    char category[MAX_TOKEN_LEN + 1];
    int pages;
} Book;

typedef struct {
    char nid[MAX_ID_LEN + 1];
    char bid[MAX_ID_LEN + 1];
    char kind[MAX_KIND_LEN + 1];
    char tag[MAX_TOKEN_LEN + 1];
    int chapter;
    int words;
} Note;

typedef struct {
    int kind;
    char bid[MAX_ID_LEN + 1];
    char nid[MAX_ID_LEN + 1];
    int old_words;
    char old_tag[MAX_TOKEN_LEN + 1];
    Note saved;
} Action;

typedef struct {
    Book books[MAX_BOOKS];
    int book_count;
    Note notes[MAX_NOTES];
    int note_count;
    Action history[MAX_HISTORY];
    int hist_count;
} Store;

int tokenize(const char *line, char tokens[][MAX_RAW_LEN], int max_tokens);
void upper_copy(const char *src, char *dst, size_t cap);
int valid_id(const char *tok);
int valid_token(const char *tok);
int parse_uint(const char *tok, int lo, int hi, int *out);
int kind_weight(const char *kind);
int note_score(int chapter, const char *kind, int words);

void build_book(Book *book, const char *bid, const char *title, const char *author, int pages,
                const char *category);
void build_note(Note *note, const char *nid, const char *bid, int chapter, const char *kind,
                int words, const char *tag);

int book_index(const Store *store, const char *bid);
int note_index(const Store *store, const char *nid);
void add_book(Store *store, const Book *book);
void add_note(Store *store, const Note *note);
void drop_note(Store *store, const char *nid);
void drop_book(Store *store, const char *bid);
int notes_of(const Store *store, const char *bid, Note *out, int cap);

void record_book(Store *store, const Book *book);
void record_note(Store *store, const Note *note);
void record_revise(Store *store, const Note *note, int old_words, const char *old_tag);
void record_del(Store *store, const Note *note);
int undo(Store *store, int k);
int history_depth(const Store *store);

void handle_book(Store *store, char (*args)[MAX_RAW_LEN], int argc);
void handle_note(Store *store, char (*args)[MAX_RAW_LEN], int argc);
void handle_revise(Store *store, char (*args)[MAX_RAW_LEN], int argc);
void handle_del(Store *store, char (*args)[MAX_RAW_LEN], int argc);
void handle_undo(Store *store, char (*args)[MAX_RAW_LEN], int argc);

void list_notes(const Store *store, const char *bid);
void search_notes(const Store *store, const char *bid, const char *prefix);
int match_prefix(const char *tag, const char *prefix);
int distinct_tags(const Note *notes, int count);
int chapter_span(const Note *notes, int count);

void rank_notes(const Store *store, const char *bid, int k);
void top_books(const Store *store, int k);

void stats_line(const Store *store, const char *bid);

int dispatch(Store *store, char tokens[][MAX_RAW_LEN], int count);

#endif
