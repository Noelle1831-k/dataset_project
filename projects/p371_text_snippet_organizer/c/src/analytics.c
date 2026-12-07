#include "app.h"

static bool tag_arg(const char *value, char *out, int cap) {
    if (strcmp(value, "*") == 0) {
        snprintf(out, (size_t)cap, "*");
        return true;
    }
    if (!valid_tag(value)) {
        return false;
    }
    snprintf(out, (size_t)cap, "%s", value);
    return true;
}

void op_stats(Store *st, const Tokens *args) {
    if (args->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    char tag[MAX_TAG_LEN + 1];
    if (!tag_arg(args->words[0], tag, MAX_TAG_LEN + 1)) {
        printf("ERR ARG\n");
        return;
    }
    Item pool[MAX_SNIPPETS];
    int n = collect_tag(st, tag, pool);
    if (n == 0) {
        printf("STATS 0 0 0 0 0 0\n");
        return;
    }
    long long total = 0;
    int low = 0;
    int high = 0;
    int vals[MAX_SNIPPETS];
    for (int i = 0; i < n; i++) {
        total += pool[i].chars;
        vals[i] = pool[i].chars;
        if (i == 0 || pool[i].score < low) {
            low = pool[i].score;
        }
        if (i == 0 || pool[i].score > high) {
            high = pool[i].score;
        }
    }
    for (int i = 1; i < n; i++) {
        int cur = vals[i];
        int j = i - 1;
        while (j >= 0 && vals[j] > cur) {
            vals[j + 1] = vals[j];
            j--;
        }
        vals[j + 1] = cur;
    }
    int median = 0;
    if (n % 2 == 1) {
        median = vals[n / 2];
    } else {
        median = (vals[n / 2 - 1] + vals[n / 2]) / 2;
    }
    long long mean = total / n;
    printf("STATS %d %lld %lld %d %d %d\n", n, total, mean, median, low, high);
}

static int wrap_words(const char *desc, int width, char *out, int cap) {
    Tokens words;
    tokenize_line(desc, &words);
    int lines = 0;
    int used = 0;
    char cur[MAX_DESC_LEN + 1];
    int cur_len = 0;
    for (int i = 0; i < words.count; i++) {
        int wlen = (int)strlen(words.words[i]);
        if (cur_len == 0) {
            memcpy(cur, words.words[i], (size_t)wlen + 1);
            cur_len = wlen;
        } else if (cur_len + 1 + wlen <= width) {
            cur[cur_len] = ' ';
            memcpy(cur + cur_len + 1, words.words[i], (size_t)wlen + 1);
            cur_len += wlen + 1;
        } else {
            used += snprintf(out + used, (size_t)(cap - used), "%s\n", cur);
            lines++;
            memcpy(cur, words.words[i], (size_t)wlen + 1);
            cur_len = wlen;
        }
    }
    if (cur_len > 0) {
        used += snprintf(out + used, (size_t)(cap - used), "%s\n", cur);
        lines++;
    }
    return lines;
}

void op_wrap(Store *st, const Tokens *args) {
    if (args->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int width = 0;
    if (!valid_id(args->words[0])) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int(args->words[1], &width)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(width, 1, 200)) {
        printf("ERR ARG\n");
        return;
    }
    Item *item = store_get(st, args->words[0]);
    if (item == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    char buf[512];
    int lines = wrap_words(item->desc, width, buf, 512);
    printf("WRAP %d\n", lines);
    int idx = 0;
    int pos = 0;
    int len = (int)strlen(buf);
    while (pos < len) {
        int end = pos;
        while (end < len && buf[end] != '\n') {
            end++;
        }
        printf("L%d %.*s\n", idx + 1, end - pos, buf + pos);
        idx++;
        pos = end + 1;
    }
}
