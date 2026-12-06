#include "app.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *RULES[6][3] = {
    {"R1_long_line", "2", "line length over 60 characters"},
    {"R2_forbidden", "3", "forbidden token for the language"},
    {"R3_duplicate", "1", "token repeated three or more times"},
    {"R4_deep_nest", "2", "brace depth of four or more"},
    {"R5_group_missing", "2", "missing identifier inside a group range"},
    {"R6_naming", "1", "identifier without lowercase letters"},
};

static const char *HELP[12] = {
    "HELP",
    "  ADD <text...>",
    "  UPDATE <id> <text...>",
    "  DEL <id>",
    "  REVIEW <id>",
    "  SCORE <id>",
    "  RULES",
    "  TOP <n>",
    "  HISTORY <id>",
    "  UNDO <k>",
    "  STATS",
    "  QUIT",
};

static int is_space_char(char ch) {
    return parser_is_space(ch);
}

int is_blank(const char *line) {
    return parser_is_blank(line);
}

const char *error_name(int code) {
    switch (code) {
    case ERR_SYNTAX:
        return "SYNTAX";
    case ERR_BAD_ID:
        return "BAD_ID";
    case ERR_NO_ENTRY:
        return "NO_ENTRY";
    case ERR_BAD_COUNT:
        return "BAD_COUNT";
    case ERR_MISSING_TEXT:
        return "MISSING_TEXT";
    case ERR_TEXT_TOO_LONG:
        return "TEXT_TOO_LONG";
    case ERR_EMPTY:
        return "EMPTY";
    default:
        return "NONE";
    }
}

static long parse_count(const char *raw) {
    return parser_parse_count(raw);
}

static int count_words(const char *raw) {
    return parser_count_words(raw);
}

void engine_init(Engine *eng) {
    eng->entries = NULL;
    eng->count = 0;
    eng->cap = 0;
    eng->stack = NULL;
    eng->stack_count = 0;
    eng->stack_cap = 0;
    eng->next_hint = 1;
}

Entry *slot_for(Engine *eng, long eid) {
    int at = store_find_index(eng, eid);
    if (at >= 0) {
        return &eng->entries[at];
    }
    if (!store_ensure_cap(eng)) {
        return NULL;
    }
    Entry *e = &eng->entries[eng->count];
    e->id = eid;
    e->text = NULL;
    e->rev = 0;
    e->history = NULL;
    e->hist_count = 0;
    e->hist_cap = 0;
    e->report.items = NULL;
    e->report.count = 0;
    eng->count++;
    return e;
}

static void push_point(Entry *e, double score) {
    if (e->hist_count >= e->hist_cap) {
        int next = e->hist_cap * 2 + 4;
        HistoryPoint *grown = (HistoryPoint *)realloc(e->history, sizeof(HistoryPoint) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        e->history = grown;
        e->hist_cap = next;
    }
    e->history[e->hist_count].rev = e->rev;
    e->history[e->hist_count].chars = (long)strlen(e->text);
    e->history[e->hist_count].score = score;
    e->hist_count++;
}

static void attach_report(Entry *e, const char *text) {
    report_free(&e->report);
    e->report = run_rules(text, "py");
}

static void push_history(Engine *eng, const char *op, long eid, const Entry *before) {
    if (eng->stack_count >= eng->stack_cap) {
        int next = eng->stack_cap * 2 + 8;
        HistoryRecord *grown = (HistoryRecord *)realloc(eng->stack, sizeof(HistoryRecord) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        eng->stack = grown;
        eng->stack_cap = next;
    }
    HistoryRecord *rec = &eng->stack[eng->stack_count];
    snprintf(rec->op, sizeof(rec->op), "%s", op);
    rec->id = eid;
    if (before == NULL) {
        rec->has_before = 0;
        rec->before.text = NULL;
        rec->before.history = NULL;
        rec->before.report.items = NULL;
    } else {
        rec->has_before = 1;
        rec->before = *before;
        rec->before.text = before->text == NULL ? NULL : store_dup_text(before->text);
        rec->before.history = NULL;
        if (before->hist_count > 0) {
            rec->before.history = (HistoryPoint *)malloc(sizeof(HistoryPoint) * (size_t)before->hist_count);
            if (rec->before.history != NULL) {
                memcpy(rec->before.history, before->history, sizeof(HistoryPoint) * (size_t)before->hist_count);
                rec->before.hist_cap = before->hist_count;
            } else {
                rec->before.hist_cap = 0;
            }
        }
        rec->before.report.items = NULL;
        rec->before.report.count = 0;
        if (before->report.count > 0) {
            rec->before.report.items = (Violation *)malloc(sizeof(Violation) * (size_t)before->report.count);
            if (rec->before.report.items != NULL) {
                memcpy(rec->before.report.items, before->report.items, sizeof(Violation) * (size_t)before->report.count);
            }
        }
        rec->before.report.count = before->report.count;
        rec->before.report.lines = before->report.lines;
        rec->before.report.total = before->report.total;
        rec->before.report.score = before->report.score;
        rec->before.report.grade = before->report.grade;
    }
    eng->stack_count++;
}

void engine_free(Engine *eng) {
    for (int i = 0; i < eng->count; i++) {
        store_entry_release(&eng->entries[i]);
    }
    free(eng->entries);
    for (int i = 0; i < eng->stack_count; i++) {
        if (eng->stack[i].has_before) {
            store_entry_release(&eng->stack[i].before);
        }
    }
    free(eng->stack);
    eng->entries = NULL;
    eng->stack = NULL;
    eng->count = 0;
    eng->stack_count = 0;
}

static int parse_id_arg(const char *raw, long *out) {
    if (count_words(raw) != 1) {
        return ERR_BAD_ID;
    }
    long value = parse_count(raw);
    if (value < 1) {
        return ERR_BAD_ID;
    }
    *out = value;
    return ERR_NONE;
}

static Entry *entry_for(Engine *eng, long eid, int *err) {
    int at = store_find_index(eng, eid);
    if (at < 0) {
        *err = ERR_NO_ENTRY;
        return NULL;
    }
    *err = ERR_NONE;
    return &eng->entries[at];
}

static int op_add(Engine *eng, const char *rest) {
    char *body = parser_trim_copy(rest);
    if (body == NULL) {
        return ERR_SYNTAX;
    }
    long len = (long)strlen(body);
    if (len == 0) {
        free(body);
        return ERR_MISSING_TEXT;
    }
    if (len > MAX_TEXT_LEN) {
        free(body);
        return ERR_TEXT_TOO_LONG;
    }
    long eid = store_next_id(eng);
    Entry *e = slot_for(eng, eid);
    e->text = body;
    e->rev = 1;
    e->hist_count = 0;
    attach_report(e, body);
    push_point(e, e->report.score);
    push_history(eng, "ADD", eid, NULL);
    printf("OK %ld\n", eid);
    return ERR_NONE;
}

static int op_update(Engine *eng, const char *raw_id, const char *text) {
    long eid = 0;
    int err = parse_id_arg(raw_id, &eid);
    if (err != ERR_NONE) {
        return err;
    }
    Entry *e = entry_for(eng, eid, &err);
    if (e == NULL) {
        return err;
    }
    char *body = parser_trim_copy(text);
    if (body == NULL) {
        return ERR_SYNTAX;
    }
    long len = (long)strlen(body);
    if (len == 0) {
        free(body);
        return ERR_MISSING_TEXT;
    }
    if (len > MAX_TEXT_LEN) {
        free(body);
        return ERR_TEXT_TOO_LONG;
    }
    push_history(eng, "UPDATE", eid, e);
    free(e->text);
    e->text = body;
    e->rev += 1;
    attach_report(e, body);
    push_point(e, e->report.score);
    printf("OK %ld r%ld\n", eid, e->rev);
    return ERR_NONE;
}

static int op_del(Engine *eng, const char *raw_id) {
    long eid = 0;
    int err = parse_id_arg(raw_id, &eid);
    if (err != ERR_NONE) {
        return err;
    }
    int at = store_find_index(eng, eid);
    if (at < 0) {
        return ERR_NO_ENTRY;
    }
    push_history(eng, "DEL", eid, &eng->entries[at]);
    store_entry_erase(eng, at);
    if (eid < eng->next_hint) {
        eng->next_hint = eid;
    }
    printf("OK %ld\n", eid);
    return ERR_NONE;
}

static int op_undo(Engine *eng, const char *raw_k) {
    if (count_words(raw_k) != 1) {
        return ERR_SYNTAX;
    }
    long k = parse_count(raw_k);
    if (k < 1) {
        return ERR_BAD_COUNT;
    }
    long applied = history_apply(eng, k);
    printf("UNDO %ld applied=%ld entries=%d\n", k, applied, eng->count);
    return ERR_NONE;
}

static int op_review(Engine *eng, const char *raw_id) {
    long eid = 0;
    int err = parse_id_arg(raw_id, &eid);
    if (err != ERR_NONE) {
        return err;
    }
    Entry *e = entry_for(eng, eid, &err);
    if (e == NULL) {
        return err;
    }
    char buf[32];
    fmt2(e->report.score, buf);
    printf("REVIEW %ld score=%s grade=%c lines=%ld viol=%d\n", eid, buf, e->report.grade, e->report.lines, e->report.count);
    for (int i = 0; i < e->report.count; i++) {
        const Violation *v = &e->report.items[i];
        printf("  %s line=%ld %s\n", v->rule, v->line, v->detail);
    }
    return ERR_NONE;
}

static int op_score(Engine *eng, const char *raw_id) {
    long eid = 0;
    int err = parse_id_arg(raw_id, &eid);
    if (err != ERR_NONE) {
        return err;
    }
    Entry *e = entry_for(eng, eid, &err);
    if (e == NULL) {
        return err;
    }
    char buf[32];
    fmt2(e->report.score, buf);
    printf("SCORE %ld score=%s grade=%c total=%d\n", eid, buf, e->report.grade, e->report.total);
    return ERR_NONE;
}

/* Rank by score descending, then by ascending id; insertion sort is stable. */
static int op_top(Engine *eng, const char *raw_n) {
    if (count_words(raw_n) != 1) {
        return ERR_SYNTAX;
    }
    long n = parse_count(raw_n);
    if (n < 1) {
        return ERR_BAD_COUNT;
    }
    if (eng->count == 0) {
        return ERR_EMPTY;
    }
    Entry *ranked = (Entry *)malloc(sizeof(Entry) * (size_t)eng->count);
    if (ranked == NULL) {
        return ERR_EMPTY;
    }
    int total = eng->count;
    for (int i = 0; i < total; i++) {
        ranked[i] = eng->entries[i];
    }
    ranking_sort(ranked, total);
    int k = n < total ? (int)n : total;
    printf("TOP %d\n", k);
    char buf[32];
    for (int i = 0; i < k; i++) {
        fmt2(ranked[i].report.score, buf);
        printf("  #%d id=%ld score=%s grade=%c rev=%ld\n", i + 1, ranked[i].id, buf, ranked[i].report.grade, ranked[i].rev);
    }
    free(ranked);
    return ERR_NONE;
}

static int op_history(Engine *eng, const char *raw_id) {
    long eid = 0;
    int err = parse_id_arg(raw_id, &eid);
    if (err != ERR_NONE) {
        return err;
    }
    Entry *e = entry_for(eng, eid, &err);
    if (e == NULL) {
        return err;
    }
    printf("HISTORY %ld revs=%ld\n", eid, e->rev);
    char buf[32];
    for (int i = 0; i < e->hist_count; i++) {
        fmt2(e->history[i].score, buf);
        printf("  r%ld chars=%ld score=%s\n", e->history[i].rev, e->history[i].chars, buf);
    }
    return ERR_NONE;
}

static int op_stats(Engine *eng) {
    return analytics_stats(eng);
}

void rules_lines(void) {
    printf("RULES %d\n", 6);
    for (int i = 0; i < 6; i++) {
        printf("  %s sev=%s %s\n", RULES[i][0], RULES[i][1], RULES[i][2]);
    }
}

void help_lines(void) {
    for (int i = 0; i < 12; i++) {
        printf("%s\n", HELP[i]);
    }
}

/* Dispatch one non-blank protocol line; returns an ERR_* code. */
int handle_line(Engine *eng, const char *line) {
    const char *p = line;
    while (*p != '\0' && is_space_char(*p)) {
        p++;
    }
    char cmd[16];
    int n = 0;
    while (p[n] != '\0' && !is_space_char(p[n])) {
        if (n >= 15) {
            break;
        }
        cmd[n] = p[n];
        n++;
    }
    cmd[n] = '\0';
    const char *rest = p + n;
    while (*rest != '\0' && is_space_char(*rest)) {
        rest++;
    }
    if (strcmp(cmd, "ADD") == 0) {
        return op_add(eng, rest);
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        int at = 0;
        while (rest[at] != '\0' && !is_space_char(rest[at])) {
            at++;
        }
        if (at == 0) {
            return ERR_SYNTAX;
        }
        const char *tail = rest + at;
        while (*tail != '\0' && is_space_char(*tail)) {
            tail++;
        }
        if (*tail == '\0') {
            return ERR_MISSING_TEXT;
        }
        char head[16];
        int hn = at < 15 ? at : 15;
        memcpy(head, rest, (size_t)hn);
        head[hn] = '\0';
        return op_update(eng, head, tail);
    }
    if (count_words(rest) != 1) {
        if (strcmp(cmd, "DEL") == 0 || strcmp(cmd, "REVIEW") == 0 || strcmp(cmd, "SCORE") == 0) {
            return ERR_SYNTAX;
        } else if (strcmp(cmd, "TOP") == 0 || strcmp(cmd, "HISTORY") == 0 || strcmp(cmd, "UNDO") == 0) {
            return ERR_SYNTAX;
        }
    }
    if (strcmp(cmd, "DEL") == 0) {
        return op_del(eng, rest);
    } else if (strcmp(cmd, "REVIEW") == 0) {
        return op_review(eng, rest);
    } else if (strcmp(cmd, "SCORE") == 0) {
        return op_score(eng, rest);
    } else if (strcmp(cmd, "TOP") == 0) {
        return op_top(eng, rest);
    } else if (strcmp(cmd, "HISTORY") == 0) {
        return op_history(eng, rest);
    } else if (strcmp(cmd, "UNDO") == 0) {
        return op_undo(eng, rest);
    }
    if (strcmp(cmd, "RULES") == 0) {
        if (*rest != '\0') {
            return ERR_SYNTAX;
        }
        rules_lines();
        return ERR_NONE;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (*rest != '\0') {
            return ERR_SYNTAX;
        }
        return op_stats(eng);
    }
    if (strcmp(cmd, "HELP") == 0) {
        if (*rest != '\0') {
            return ERR_SYNTAX;
        }
        help_lines();
        return ERR_NONE;
    }
    return ERR_SYNTAX;
}
