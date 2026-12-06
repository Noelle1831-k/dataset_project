#include "algo.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int is_blank_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r';
}

static int is_alpha_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    return 0;
}

static int is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

static int is_ascii_alnum(const char *s) {
    if (s[0] == '\0') {
        return 0;
    }
    int i = 0;
    while (s[i] != '\0') {
        if (!is_alpha_char(s[i]) && !is_digit_char(s[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

long parse_decimal(const char *s, int n) {
    long value = 0;
    for (int i = 0; i < n; i++) {
        value = value * 10 + (s[i] - '0');
        if (value > ID_CEILING) {
            return ID_CEILING;
        }
    }
    return value;
}

/*
 * Grammar: GRP-<digits>-<digits> with at least five characters.
 * Bounds saturate at ID_CEILING; a reversed range is rejected.
 */
int parse_group(const char *tok, long *lo, long *hi) {
    int n = (int)strlen(tok);
    if (n < 6) {
        return 0;
    }
    if (strncmp(tok, "GRP-", 4) != 0) {
        return 0;
    }
    int dash = -1;
    for (int i = 4; i < n; i++) {
        if (tok[i] == '-') {
            dash = i;
            break;
        }
    }
    if (dash < 0) {
        return 0;
    }
    int left = dash - 4;
    int right = n - dash - 1;
    if (left <= 0 || right <= 0) {
        return 0;
    }
    for (int i = 4; i < dash; i++) {
        if (!is_digit_char(tok[i])) {
            return 0;
        }
    }
    for (int i = dash + 1; i < n; i++) {
        if (!is_digit_char(tok[i])) {
            return 0;
        }
    }
    *lo = parse_decimal(tok + 4, left);
    *hi = parse_decimal(tok + dash + 1, right);
    return *lo <= *hi;
}

int is_name_token(const char *tok) {
    if ((int)strlen(tok) < 3) {
        return 0;
    }
    int lower = 0;
    int i = 0;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            lower = 1;
        } else if (!is_alpha_char(ch) && ch != '_') {
            return 0;
        }
        i++;
    }
    return !lower;
}

char grade_for(double score) {
    if (score >= 90.0) {
        return 'A';
    } else if (score >= 75.0) {
        return 'B';
    } else if (score >= 60.0) {
        return 'C';
    } else if (score >= 40.0) {
        return 'D';
    }
    return 'F';
}

double normalize(double x) {
    if (fabs(x) < 1e-9) {
        return 0.0;
    }
    return x;
}

void fmt2(double x, char *buf) {
    double val = normalize(x);
    snprintf(buf, 32, "%.2f", val);
    if (fabs(val) < 0.005) {
        snprintf(buf, 32, "%.2f", 0.0);
    }
}

int compare_violation(const void *pa, const void *pb) {
    const Violation *a = (const Violation *)pa;
    const Violation *b = (const Violation *)pb;
    if (a->line != b->line) {
        return a->line < b->line ? -1 : 1;
    }
    int cmp = strcmp(a->rule, b->rule);
    if (cmp != 0) {
        return cmp;
    }
    cmp = strcmp(a->detail, b->detail);
    if (cmp != 0) {
        return cmp;
    }
    return a->seq - b->seq;
}

int count_tokens(const char *text) {
    long len = (long)strlen(text);
    int count = 0;
    int inside = 0;
    for (long i = 0; i < len; i++) {
        char ch = text[i];
        if (ch == '\n' || is_blank_char(ch)) {
            inside = 0;
        } else if (!inside) {
            inside = 1;
            count++;
        }
    }
    return count;
}

static int count_lines(const char *text) {
    int lines = 1;
    for (const char *p = text; *p != '\0'; p++) {
        if (*p == '\n') {
            lines++;
        }
    }
    return lines;
}

static Token *tokenize(const char *text, int *count_out) {
    int cap = count_tokens(text);
    if (cap < 1) {
        cap = 1;
    }
    Token *arr = (Token *)malloc(sizeof(Token) * (size_t)cap);
    if (arr == NULL) {
        *count_out = 0;
        return NULL;
    }
    long len = (long)strlen(text);
    long line = 1;
    int pos = 0;
    int count = 0;
    for (long i = 0; i < len;) {
        char ch = text[i];
        if (ch == '\n') {
            line++;
            pos = 0;
            i++;
            continue;
        }
        if (is_blank_char(ch)) {
            pos++;
            i++;
            continue;
        }
        long start = i;
        while (i < len && text[i] != '\n' && !is_blank_char(text[i])) {
            i++;
        }
        if (count >= cap) {
            break;
        }
        long span = i - start;
        if (span > 127) {
            span = 127;
        }
        memcpy(arr[count].text, text + start, (size_t)span);
        arr[count].text[span] = '\0';
        arr[count].line = line;
        arr[count].pos = pos;
        count++;
        pos += (int)(i - start);
    }
    *count_out = count;
    return arr;
}

static void push_violation(Violation **list, int *n, int *cap, const char *rule, long line, const char *detail, int sev) {
    if (*n >= *cap) {
        int next = *cap * 2 + 8;
        Violation *grown = (Violation *)realloc(*list, sizeof(Violation) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        *list = grown;
        *cap = next;
    }
    Violation *v = &(*list)[*n];
    strncpy(v->rule, rule, 3);
    v->rule[3] = '\0';
    v->line = line;
    strncpy(v->detail, detail, 95);
    v->detail[95] = '\0';
    v->sev = sev;
    v->seq = *n;
    (*n)++;
}

static void rule_long_line(const char *text, Violation **list, int *n, int *cap) {
    long len = (long)strlen(text);
    long line = 1;
    long start = 0;
    int guards = 0;
    while (1) {
        long stop = start;
        while (stop < len && text[stop] != '\n') {
            stop++;
        }
        if (stop - start > LONG_LINE_LIMIT) {
            char detail[96];
            snprintf(detail, sizeof(detail), "len=%ld", stop - start);
            push_violation(list, n, cap, "R1", line, detail, 2);
        }
        if (stop >= len || guards > 100000) {
            break;
        }
        line++;
        start = stop + 1;
        guards++;
    }
}

static void rule_forbidden(const Token *tokens, int nt, const char *lang, Violation **list, int *n, int *cap) {
    char a[32];
    char b[32];
    if (strcmp(lang, "py") == 0) {
        strcpy(a, "eval");
        strcpy(b, "goto");
    } else if (strcmp(lang, "js") == 0) {
        strcpy(a, "eval");
        strcpy(b, "debugger");
    } else if (strcmp(lang, "cpp") == 0) {
        strcpy(a, "goto");
        strcpy(b, "using_namespace");
    } else {
        strcpy(a, "goto");
        strcpy(b, "strcpy");
    }
    for (int i = 0; i < nt; i++) {
        if (strcmp(tokens[i].text, a) != 0 && strcmp(tokens[i].text, b) != 0) {
            continue;
        }
        char detail[96];
        snprintf(detail, sizeof(detail), "token=%s", tokens[i].text);
        push_violation(list, n, cap, "R2", tokens[i].line, detail, 3);
    }
}

typedef struct CountEntry {
    const char *key;
    int count;
} CountEntry;

static int compare_key(const void *pa, const void *pb) {
    const CountEntry *a = (const CountEntry *)pa;
    const CountEntry *b = (const CountEntry *)pb;
    return strcmp(a->key, b->key);
}

/* Accumulates token counts and emits R3 once per identifier seen three times. */
static void rule_duplicate(const Token *tokens, int nt, Violation **list, int *n, int *cap) {
    CountEntry *map = (CountEntry *)malloc(sizeof(CountEntry) * (size_t)(nt + 1));
    if (map == NULL) {
        return;
    }
    int size = 0;
    for (int i = 0; i < nt; i++) {
        long lo = 0;
        long hi = 0;
        if (parse_group(tokens[i].text, &lo, &hi)) {
            continue;
        }
        if (!is_ascii_alnum(tokens[i].text)) {
            continue;
        }
        int at = -1;
        for (int k = 0; k < size; k++) {
            if (strcmp(map[k].key, tokens[i].text) == 0) {
                at = k;
                break;
            }
        }
        if (at < 0) {
            map[size].key = tokens[i].text;
            map[size].count = 1;
            size++;
        } else {
            map[at].count += 1;
        }
    }
    if (size > 0) {
        qsort(map, (size_t)size, sizeof(CountEntry), compare_key);
    }
    for (int k = 0; k < size; k++) {
        if (map[k].count < 3) {
            continue;
        }
        char detail[96];
        snprintf(detail, sizeof(detail), "token=%s n=%d", map[k].key, map[k].count);
        push_violation(list, n, cap, "R3", 0, detail, 1);
    }
    free(map);
}

static void rule_deep_nest(const Token *tokens, int nt, Violation **list, int *n, int *cap) {
    for (int i = 0; i < nt; i++) {
        int depth = 0;
        const char *p = tokens[i].text;
        while (*p != '\0') {
            if (*p == '{') {
                depth++;
            }
            p++;
        }
        if (depth >= DEEP_NEST_LIMIT) {
            char detail[96];
            snprintf(detail, sizeof(detail), "depth=%d", depth);
            push_violation(list, n, cap, "R4", tokens[i].line, detail, 2);
        }
    }
}

typedef struct GroupHit {
    char key[128];
    long lo;
    long hi;
} GroupHit;

static int compare_group(const void *pa, const void *pb) {
    const GroupHit *a = (const GroupHit *)pa;
    const GroupHit *b = (const GroupHit *)pb;
    if (a->lo != b->lo) {
        return a->lo < b->lo ? -1 : 1;
    }
    if (a->hi != b->hi) {
        return a->hi < b->hi ? -1 : 1;
    }
    return strcmp(a->key, b->key);
}

/* Merge every GRP-a-b token by its (lo, hi) range, then scan for holes. */
static void rule_group_missing(const Token *tokens, int nt, Violation **list, int *n, int *cap) {
    GroupInfo *groups = (GroupInfo *)malloc(sizeof(GroupInfo) * (size_t)(nt + 1));
    long *endpoints = (long *)malloc(sizeof(long) * (size_t)(nt * 2 + 2));
    if (groups == NULL || endpoints == NULL) {
        free(groups);
        free(endpoints);
        return;
    }
    int ng = 0;
    for (int i = 0; i < nt; i++) {
        long lo = 0;
        long hi = 0;
        if (!parse_group(tokens[i].text, &lo, &hi)) {
            continue;
        }
        int at = -1;
        for (int k = 0; k < ng; k++) {
            if (groups[k].lo == lo && groups[k].hi == hi) {
                at = k;
                break;
            }
        }
        if (at < 0) {
            at = ng;
            groups[ng].lo = lo;
            groups[ng].hi = hi;
            groups[ng].npresent = 0;
            ng++;
        }
        if (groups[at].npresent < 8) {
            groups[at].present[groups[at].npresent] = lo;
            groups[at].npresent++;
        }
        if (groups[at].npresent < 8) {
            groups[at].present[groups[at].npresent] = hi;
            groups[at].npresent++;
        }
    }
    GroupHit *ordered = (GroupHit *)malloc(sizeof(GroupHit) * (size_t)(ng + 1));
    if (ordered == NULL) {
        free(groups);
        free(endpoints);
        return;
    }
    for (int k = 0; k < ng; k++) {
        ordered[k].lo = groups[k].lo;
        ordered[k].hi = groups[k].hi;
        snprintf(ordered[k].key, sizeof(ordered[k].key), "%ld-%ld", groups[k].lo, groups[k].hi);
    }
    if (ng > 0) {
        qsort(ordered, (size_t)ng, sizeof(GroupHit), compare_group);
    }
    for (int k = 0; k < ng; k++) {
        const GroupInfo *g = NULL;
        for (int m = 0; m < ng; m++) {
            if (groups[m].lo == ordered[k].lo && groups[m].hi == ordered[k].hi) {
                g = &groups[m];
                break;
            }
        }
        if (g == NULL) {
            continue;
        }
        int used = 0;
        for (int e = 0; e < g->npresent; e++) {
            int dup = 0;
            for (int f = 0; f < used; f++) {
                if (endpoints[f] == g->present[e]) {
                    dup = 1;
                    break;
                }
            }
            if (!dup) {
                endpoints[used] = g->present[e];
                used++;
            }
        }
        long span = g->hi - g->lo + 1;
        long missing = span - (long)used;
        if (missing <= 0) {
            continue;
        }
        long first = g->lo;
        if (span <= 512) {
            for (long id = g->lo; id <= g->hi; id++) {
                int found = 0;
                for (int e = 0; e < used; e++) {
                    if (endpoints[e] == id) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    first = id;
                    break;
                }
            }
        }
        char detail[96];
        snprintf(detail, sizeof(detail), "grp=%s missing=%ld cnt=%ld", ordered[k].key, first, missing);
        push_violation(list, n, cap, "R5", 0, detail, (int)(missing * 2));
    }
    free(ordered);
    free(groups);
    free(endpoints);
}

static void rule_naming(const Token *tokens, int nt, Violation **list, int *n, int *cap) {
    for (int i = 0; i < nt; i++) {
        if (!is_name_token(tokens[i].text)) {
            continue;
        }
        char detail[96];
        snprintf(detail, sizeof(detail), "token=%s", tokens[i].text);
        push_violation(list, n, cap, "R6", tokens[i].line, detail, 1);
    }
}

Report run_rules(const char *text, const char *lang) {
    Report rep;
    Violation *list = NULL;
    int n = 0;
    int cap = 0;
    int nt = 0;
    Token *tokens = tokenize(text, &nt);
    rule_long_line(text, &list, &n, &cap);
    rule_forbidden(tokens, nt, lang, &list, &n, &cap);
    rule_duplicate(tokens, nt, &list, &n, &cap);
    rule_deep_nest(tokens, nt, &list, &n, &cap);
    rule_group_missing(tokens, nt, &list, &n, &cap);
    rule_naming(tokens, nt, &list, &n, &cap);
    free(tokens);
    int total = 0;
    int i = 0;
    while (i < n) {
        total += list[i].sev;
        i++;
    }
    if (n > 1) {
        qsort(list, (size_t)n, sizeof(Violation), compare_violation);
    }
    double score = 100.0 - (double)total * 5.0;
    if (score < 0.0) {
        score = 0.0;
    }
    rep.items = list;
    rep.count = n;
    rep.lines = count_lines(text);
    rep.total = total;
    rep.score = normalize(score);
    rep.grade = grade_for(rep.score);
    return rep;
}

void report_free(Report *rep) {
    free(rep->items);
    rep->items = NULL;
    rep->count = 0;
}
