#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 16
#define MAX_BODY 80
#define MAX_TOK 96
#define MAX_BOOKS 256
#define MAX_NOTES 4096
#define MAX_UNDO 4096
#define MAX_TOKENS 8
#define PRINT_BASE 32
#define PRINT_SPAN 95
#define LINE_CAP 1024
#define ROW_CAP 256

enum { KIND_BOOK = 1, KIND_ADD = 2, KIND_EDIT = 3, KIND_DEL = 4 };

typedef struct {
    char id[MAX_ID];
    char name[MAX_BODY];
    int seq;
} Book;

typedef struct {
    char id[MAX_ID];
    char book[MAX_ID];
    int prio;
    int rev;
    int seq;
    int deleted;
    char body[MAX_BODY];
} Note;

typedef struct {
    int kind;
    char nid[MAX_ID];
    char bid[MAX_ID];
    int old_prio;
    int old_rev;
    char old_body[MAX_BODY];
} UndoRec;

typedef struct {
    Book books[MAX_BOOKS];
    int book_count;
    Note notes[MAX_NOTES];
    int note_count;
    UndoRec undo[MAX_UNDO];
    int undo_count;
    int book_seq;
    int note_seq;
} Vault;

/* parser.c */
int split_tokens(const char *line, char toks[][MAX_TOK], int max);
bool valid_id(const char *tok);
bool valid_text(const char *tok);
bool parse_bounded(const char *tok, int lo, int hi, int *value);
bool parse_prio(const char *tok, int *value);
bool parse_rank(const char *tok, int *value);
void lower_ascii(char *dst, size_t cap, const char *src);
bool contains(const char *haystack, const char *needle);

/* store.c */
void copy_str(char *dst, size_t cap, const char *src);
void vault_init(Vault *vault);
int note_key(const char *bid, const char *nid);
void scramble(char *dst, size_t cap, const char *plain, const char *bid, const char *nid);
void unscramble(char *dst, size_t cap, const char *cipher, const char *bid, const char *nid);
int find_book(Vault *vault, const char *bid);
int find_note(Vault *vault, const char *nid);
int add_book(Vault *vault, const char *bid, const char *name);
int add_note(Vault *vault, const char *nid, const char *bid, int prio, const char *plain);
int drop_book(Vault *vault, const char *bid);
int note_size(const Note *note);
int active_count(Vault *vault);
int book_active_count(Vault *vault, const char *bid);
int seq_of_book(Vault *vault, const char *bid);

/* mutations.c */
int op_book(Vault *vault, char toks[][MAX_TOK], int n);
int op_add(Vault *vault, char toks[][MAX_TOK], int n);
int op_edit(Vault *vault, char toks[][MAX_TOK], int n);
int op_del(Vault *vault, char toks[][MAX_TOK], int n);

/* history.c */
void record_undo(Vault *vault, int kind, const char *nid, const char *bid, int old_prio,
                 int old_rev, const char *old_body);
void prune_undo(Vault *vault);
int undo_last(Vault *vault);

/* query.c */
bool note_matches(Vault *vault, const Note *note, const char *bid, const char *token);
int collect_hits(Vault *vault, const char *bid, const char *token, Note **hits);
int op_find(Vault *vault, char toks[][MAX_TOK], int n);

/* ranking.c */
int note_score(Vault *vault, const Note *note);
void sort_notes(Vault *vault, Note **items, int count);
void format_row(Vault *vault, const Note *note, char *dst, size_t cap);
int op_rank(Vault *vault, char toks[][MAX_TOK], int n);

/* analytics.c */
void mean_prio(int total, int count, char *dst, size_t cap);
void median_prio(int *values, int count, char *dst, size_t cap);
int top_book(Vault *vault, char *dst, size_t cap);
int op_stats(Vault *vault, char toks[][MAX_TOK], int n);

/* main.c */
int dispatch(Vault *vault, char toks[][MAX_TOK], int n);

#endif
