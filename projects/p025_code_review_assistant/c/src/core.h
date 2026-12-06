#ifndef CORE_H
#define CORE_H

#include "types.h"

#define ERR_NONE 0
#define ERR_SYNTAX 1
#define ERR_BAD_ID 2
#define ERR_NO_ENTRY 3
#define ERR_BAD_COUNT 4
#define ERR_MISSING_TEXT 5
#define ERR_TEXT_TOO_LONG 6
#define ERR_EMPTY 7

typedef struct Engine {
    Entry *entries;
    int count;
    int cap;
    HistoryRecord *stack;
    int stack_count;
    int stack_cap;
    long next_hint;
} Engine;

void engine_init(Engine *eng);
void engine_free(Engine *eng);
int handle_line(Engine *eng, const char *line);
void rules_lines(void);
void help_lines(void);
int is_blank(const char *line);
const char *error_name(int code);

#endif
