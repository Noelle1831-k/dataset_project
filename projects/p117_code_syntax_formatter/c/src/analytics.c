#include "app.h"

static int blank_text(const char *s) {
    for (int i = 0; s[i] != '\0'; i += 1) {
        if (!is_space_char(s[i])) {
            return 0;
        }
    }
    return 1;
}

void find_issues(Buffer *b, const Style *st, Issue *issues, int *count) {
    int n = 0;
    for (int idx = 0; idx < b->lines.count; idx += 1) {
        const char *line = b->lines.items[idx];
        int len = (int)strlen(line);
        int lead = 0;
        bool brace_bad = false;
        bool indent_bad = false;
        bool long_bad = false;
        bool tabs_bad = false;
        bool trail_bad = false;
        if (blank_text(line)) {
            continue;
        }
        for (int i = 0; i < len; i += 1) {
            if (line[i] == '\t') {
                tabs_bad = true;
                break;
            }
        }
        if (len > 0 && is_space_char(line[len - 1])) {
            trail_bad = true;
        }
        if (len > st->maxwidth) {
            long_bad = true;
        }
        while (lead < len && line[lead] == ' ') {
            lead += 1;
        }
        if (lead > 0 && lead % st->indent != 0) {
            indent_bad = true;
        }
        char trimmed[TEXT_CAP];
        trim_copy(line, trimmed);
        if (strcmp(st->brace, "allman") == 0) {
            int tlen = (int)strlen(trimmed);
            if (strcmp(trimmed, "{") != 0 && tlen > 0 &&
                trimmed[tlen - 1] == '{') {
                brace_bad = true;
            }
        } else if (strcmp(trimmed, "{") == 0) {
            brace_bad = true;
        }
        if (brace_bad) {
            issues[n].line = idx + 1;
            strcpy(issues[n].code, "BRACE");
            n += 1;
        }
        if (indent_bad) {
            issues[n].line = idx + 1;
            strcpy(issues[n].code, "INDENT");
            n += 1;
        }
        if (long_bad) {
            issues[n].line = idx + 1;
            strcpy(issues[n].code, "LONG");
            n += 1;
        }
        if (tabs_bad) {
            issues[n].line = idx + 1;
            strcpy(issues[n].code, "TABS");
            n += 1;
        }
        if (trail_bad) {
            issues[n].line = idx + 1;
            strcpy(issues[n].code, "TRAILING");
            n += 1;
        }
    }
    *count = n;
}

long long issue_count(Engine *e, Buffer *b) {
    Issue found[MAX_LINES * 5];
    Style *st = style_of(e, b);
    int count = 0;
    if (st == NULL) {
        return 0;
    }
    find_issues(b, st, found, &count);
    return (long long)count;
}

void build_rows(Engine *e, Buffer **buffers, int count, Row *rows) {
    for (int i = 0; i < count; i += 1) {
        Buffer *b = buffers[i];
        rows[i].buf = b;
        rows[i].lines = (long long)b->lines.count;
        rows[i].chars = total_chars(b);
        rows[i].issues = issue_count(e, b);
    }
}

static void sort_sizes(long long *sizes, int count) {
    int i = 1;
    while (i < count) {
        long long held = sizes[i];
        int j = i - 1;
        while (j >= 0 && sizes[j] > held) {
            sizes[j + 1] = sizes[j];
            j -= 1;
        }
        sizes[j + 1] = held;
        i += 1;
    }
}

void compute_stats(Engine *e, Stats *st) {
    long long sizes[MAX_BUFFERS];
    long long lines = 0;
    long long chars = 0;
    int n = e->buffer_count;
    for (int i = 0; i < n; i += 1) {
        Buffer *b = &e->buffers[i];
        long long amount = (long long)b->lines.count;
        sizes[i] = amount;
        lines += amount;
        chars += total_chars(b);
    }
    sort_sizes(sizes, n);
    st->buffers = (long long)n;
    st->styles = (long long)e->style_count;
    st->lines = lines;
    st->chars = chars;
    if (n == 0) {
        st->mean = 0;
        st->median = 0;
        st->biggest = 0;
        return;
    }
    st->mean = lines / (long long)n;
    st->biggest = sizes[n - 1];
    if (n % 2 == 1) {
        st->median = sizes[n / 2];
    } else {
        st->median = (sizes[n / 2 - 1] + sizes[n / 2]) / 2;
    }
}
