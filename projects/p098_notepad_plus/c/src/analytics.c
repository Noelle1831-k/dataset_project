#include "app.h"

static int word_count(const char *text) {
    int words = 0;
    int inside = 0;
    const char *p = text;
    while (*p != '\0') {
        if (*p == ' ' || *p == '\t') {
            inside = 0;
        } else if (!inside) {
            inside = 1;
            words += 1;
        }
        p += 1;
    }
    return words;
}

void doc_stats(const Doc *doc, Stats *stats) {
    int index = 0;
    stats->lines = doc->line_count;
    stats->chars = 0;
    stats->words = 0;
    stats->longest = 0;
    stats->indent = 0;
    stats->empty = 0;
    while (index < doc->line_count) {
        const char *text = doc->lines[index];
        int size = (int)strlen(text);
        stats->chars += size;
        stats->words += word_count(text);
        if (size > stats->longest) {
            stats->longest = size;
        }
        if (size == 0) {
            stats->empty += 1;
        } else if (text[0] == ' ' || text[0] == '\t') {
            stats->indent += 1;
        }
        index += 1;
    }
    stats->score = score_doc(doc);
}

void print_stats(const Doc *doc) {
    Stats stats;
    doc_stats(doc, &stats);
    printf("STATS %d lines=%d chars=%d words=%d longest=%d indent=%d empty=%d score=%d\n",
           doc->doc_id,
           stats.lines,
           stats.chars,
           stats.words,
           stats.longest,
           stats.indent,
           stats.empty,
           stats.score);
}
