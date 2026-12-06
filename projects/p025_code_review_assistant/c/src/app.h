#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "algo.h"
#include "core.h"
#include "types.h"

int parser_is_space(char ch);
int parser_is_blank(const char *line);
int parser_count_words(const char *raw);
long parser_parse_count(const char *raw);
char *parser_trim_copy(const char *src);

char *store_dup_text(const char *src);
int store_ensure_cap(Engine *eng);
int store_find_index(const Engine *eng, long eid);
Entry *slot_for(Engine *eng, long eid);
void store_entry_release(Entry *entry);
void store_entry_erase(Engine *eng, int at);
long store_next_id(const Engine *eng);

long history_apply(Engine *eng, long k);

void ranking_sort(Entry *ranked, int total);

int analytics_stats(const Engine *eng);

#endif
