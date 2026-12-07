#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 24
#define MAX_LINES 100000
#define MAX_FILES 200
#define MAX_TESTS 4096
#define MAX_JOURNAL 4096
#define MAX_TOKENS 16

typedef struct {
    char fid[MAX_ID_LEN + 1];
    int total;
} SourceFile;

typedef struct {
    char tid[MAX_ID_LEN + 1];
    char fid[MAX_ID_LEN + 1];
    int lo;
    int hi;
} TestCase;

typedef struct {
    SourceFile files[MAX_FILES];
    int file_count;
    TestCase tests[MAX_TESTS];
    int test_count;
    long long grand_total;
} Store;

typedef struct {
    char kind[8];
    char target[MAX_ID_LEN + 1];
    char fid[MAX_ID_LEN + 1];
    int lo;
    int hi;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

void store_init(Store *store);
SourceFile *store_file(Store *store, const char *fid);
void store_add_file(Store *store, const char *fid, int total);
bool store_remove_file(Store *store, const char *fid);
TestCase *store_test(Store *store, const char *tid);
int store_add_test(Store *store, const char *tid, const char *fid, int lo, int hi);
bool store_remove_test(Store *store, const char *tid, TestCase *out);
bool store_has_tests(const Store *store, const char *fid);
int store_covered(const Store *store, const char *fid);
int store_merged(const Store *store, const char *fid, int *los, int *his, int cap);

int split_tokens(char *line, char *tokens[], int max);
bool parse_int(const char *tok, long long *out);
bool valid_id(const char *tok);
bool in_line_bounds(long long value, int total);

void cmd_file(Store *store, Journal *journal, int argc, char **argv);
void cmd_test(Store *store, Journal *journal, int argc, char **argv);
void cmd_drop(Store *store, Journal *journal, int argc, char **argv);

void journal_init(Journal *journal);
void journal_push(Journal *journal, const char *kind, const char *target, const char *fid, int lo, int hi);
bool journal_pop(Journal *journal, JournalEntry *out);
void undo_command(Store *store, Journal *journal);

void coverage_cmd(Store *store, int argc, char **argv);
void gaps_cmd(Store *store, int argc, char **argv);
void rank_cmd(Store *store, int argc, char **argv);

int bps_of(int covered, int total);
int median_int(int *values, int n);
void summary_line(const Store *store);

#endif
