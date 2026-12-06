#ifndef TYPES_H
#define TYPES_H

#define LONG_LINE_LIMIT 60
#define MAX_TEXT_LEN 4000
#define DEEP_NEST_LIMIT 4
#define ID_CEILING 2147483647L
#define MAX_TOKENS 8192

typedef struct Token {
    char text[128];
    long line;
    int pos;
} Token;

typedef struct Violation {
    char rule[4];
    long line;
    char detail[96];
    int sev;
    int seq;
} Violation;

typedef struct Report {
    Violation *items;
    int count;
    long lines;
    int total;
    double score;
    char grade;
} Report;

typedef struct HistoryPoint {
    long rev;
    long chars;
    double score;
} HistoryPoint;

typedef struct Entry {
    long id;
    char *text;
    long rev;
    HistoryPoint *history;
    int hist_count;
    int hist_cap;
    Report report;
} Entry;

typedef struct HistoryRecord {
    char op[8];
    long id;
    Entry before;
    int has_before;
} HistoryRecord;

#endif
