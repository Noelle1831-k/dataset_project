#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AS_OF_DATE 20260101
#define MAX_AMOUNT 1000000000
#define MAX_ID_LEN 12
#define MAX_TAG_LEN 16
#define HISTORY_LIMIT 64

typedef enum {
    TYPE_INVOICE = 0,
    TYPE_RECEIPT = 1,
    TYPE_PAYMENT = 2,
    TYPE_TAX = 3
} DocType;

typedef struct {
    char id[MAX_ID_LEN + 1];
    DocType dtype;
    int amount;
    int due;
    char tag[MAX_TAG_LEN + 1];
} Document;

typedef struct {
    Document *items;
    int count;
    int capacity;
} Store;

typedef struct {
    Document *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot snapshot;
    char label[8];
    char doc_id[MAX_ID_LEN + 1];
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    int count;
    int capacity;
} History;

typedef struct {
    Document **items;
    int count;
} RowList;

char *trim_line(char *line);
int tokenize_line(char *line, char **tokens, int max_tokens);
bool parse_int(const char *token, int *value);
bool valid_id(const char *token);
bool valid_tag(const char *token);
bool valid_date(const char *token);
bool parse_type(const char *token, DocType *dtype);
bool parse_type_or_all(const char *token, bool *is_all, DocType *dtype);
bool valid_amount(const char *token, int *amount);
bool valid_k(const char *token, int *k);
const char *type_name(DocType dtype);

void store_init(Store *store);
void store_free(Store *store);
int store_find(const Store *store, const char *doc_id);
Document *store_get(Store *store, const char *doc_id);
bool store_contains(const Store *store, const char *doc_id);
bool store_add(Store *store, const Document *doc);
void store_remove_at(Store *store, int index);
bool store_snapshot(const Store *store, Snapshot *snapshot);
void snapshot_free(Snapshot *snapshot);
void store_restore(Store *store, const Snapshot *snapshot);
void document_format(const Document *doc, char *out, size_t cap);
const char *document_status(const Document *doc);

void history_init(History *history);
void history_free(History *history);
void history_record(History *history, const Store *store, const char *label, const char *doc_id);
const char *history_undo(History *history, Store *store, char *out, size_t cap);

const char *add_document(Store *store, History *history, char **args, int nargs);
const char *update_document(Store *store, History *history, char **args, int nargs);
const char *delete_document(Store *store, History *history, char **args, int nargs);

const char *list_documents(Store *store, char **args, int nargs, RowList *rows);
const char *top_documents(Store *store, char **args, int nargs, RowList *rows);
const char *stats_documents(Store *store, char **args, int nargs, char *out, size_t cap);

#endif
