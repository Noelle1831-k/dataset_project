#include "app.h"

const char *classify(const char *tok) {
    long long value = 0;
    if (parse_integer(tok, &value)) {
        return "NUM";
    }
    if (is_name(tok)) {
        return "NAME";
    }
    return "OTHER";
}

bool resolve_operand(Store *store, const char *tok, long long *value, const char **status) {
    const char *kind = classify(tok);
    if (strcmp(kind, "NUM") == 0) {
        parse_integer(tok, value);
        *status = "OK";
        return true;
    }
    if (strcmp(kind, "NAME") == 0) {
        if (!store_get(store, tok, value)) {
            *status = "NOENT";
            return false;
        }
        *status = "OK";
        return true;
    }
    *status = "BADARG";
    return false;
}

int history_window(const History *hist, int limit, Entry *out, int max) {
    return hist_tail(hist, limit, out, max);
}

void entry_line(const Entry *entry, char *out, size_t cap) {
    snprintf(out, cap, "#%lld %s", entry->seq, entry->text);
}

void out_add(Output *out, const char *text) {
    if (out->count >= OUT_MAX) {
        return;
    }
    strncpy(out->lines[out->count], text, (size_t)(OUT_LINE - 1));
    out->lines[out->count][OUT_LINE - 1] = '\0';
    out->count += 1;
}

int describe(const Entry *entries, int n, Output *out) {
    int added = 0;
    int i = 0;
    while (i < n) {
        if (entries[i].text[0] == '\0') {
            i += 1;
            continue;
        }
        char line[OUT_LINE];
        entry_line(&entries[i], line, sizeof(line));
        out_add(out, line);
        added += 1;
        i += 1;
    }
    return added;
}
