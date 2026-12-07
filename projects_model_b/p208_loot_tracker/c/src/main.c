#include "common.h"

#define OUT_CAP 1024

static void emit_error(StatusCode code) {
    printf("ERR %s\n", st_name(code));
}

static bool known_command(const char *word) {
    static const char *const names[9] = {
        "REGISTER", "UPDATE", "REMOVE", "TICK", "ROLLBACK",
        "FILTER", "LEADERBOARD", "REPORT", "INSPECT"
    };
    for (int index = 0; index < 9; ++index) {
        if (strcmp(names[index], word) == 0) return true;
    }
    return false;
}

static void upper_command(const char *raw, char *out) {
    size_t length = strlen(raw);
    if (length >= LX_TOKEN_MAX) length = LX_TOKEN_MAX - 1;
    for (size_t index = 0; index < length; ++index) {
        char ch = raw[index];
        if (ch >= 'a' && ch <= 'z') ch = (char)(ch - 'a' + 'A');
        out[index] = ch;
    }
    out[length] = '\0';
}

static StatusCode handle_filter(Engine *eng, const PairList *pairs) {
    Item chosen[DOM_CAPACITY];
    int count = 0;
    StatusCode status = srch_filter(&eng->registry, pairs, eng->clock,
                                    chosen, DOM_CAPACITY, &count);
    if (status != ST_OK) return status;
    printf("OK FILTER count=%d\n", count);
    for (int index = 0; index < count; ++index) {
        char line[OUT_CAP];
        status = dom_format(&chosen[index], eng->clock, line, sizeof(line));
        if (status != ST_OK) return status;
        printf("ITEM %s\n", line);
    }
    return ST_OK;
}

static StatusCode handle_leaderboard(Engine *eng, const PairList *pairs) {
    RankEntry entries[DOM_CAPACITY];
    int shown = 0;
    int64_t rank = 0;
    StatusCode status = srch_leaderboard(&eng->registry, pairs, entries,
                                         DOM_CAPACITY, &shown, &rank);
    if (status != ST_OK) return status;
    printf("OK LEADERBOARD k=%" PRId64 " shown=%d\n", rank, shown);
    for (int index = 0; index < shown; ++index) {
        printf("RANK pos=%d id=%s score=%" PRId64 "\n", index + 1,
               entries[index].id, entries[index].score);
    }
    return ST_OK;
}

static StatusCode handle_report(Engine *eng, const PairList *pairs) {
    if (pairs->count != 0) return ST_SYNTAX;
    Item items[DOM_CAPACITY];
    int count = reg_ordered(&eng->registry, items);
    Summary summary;
    StatusCode status = met_summarize(items, count, eng->clock, &summary);
    if (status != ST_OK) return status;
    char line[OUT_CAP];
    status = met_format(&summary, line, sizeof(line));
    if (status != ST_OK) return status;
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode handle_inspect(Engine *eng, const PairList *pairs) {
    if (!lex_has(pairs, "id")) return ST_SYNTAX;
    for (int index = 0; index < pairs->count; ++index) {
        if (strcmp(pairs->items[index].key, "id") != 0) return ST_BAD_ARG;
    }
    char id[DOM_ID_MAX + 1];
    StatusCode status = lex_id(lex_get(pairs, "id"), id);
    if (status != ST_OK) return status;
    Item *item = reg_find(&eng->registry, id);
    if (item == NULL) return ST_NOT_FOUND;
    char body[OUT_CAP];
    status = dom_format(item, eng->clock, body, sizeof(body));
    if (status != ST_OK) return status;
    printf("OK INSPECT %s total=%" PRId64 "\n", body, dom_total(item));
    return ST_OK;
}

static StatusCode run_command(Engine *eng, const char *word,
                              const PairList *pairs, char *out, size_t cap) {
    if (strcmp(word, "REGISTER") == 0) {
        return ops_register(eng, pairs, out, cap);
    }
    if (strcmp(word, "UPDATE") == 0) {
        return ops_update(eng, pairs, out, cap);
    }
    if (strcmp(word, "REMOVE") == 0) {
        return ops_remove(eng, pairs, out, cap);
    }
    if (strcmp(word, "TICK") == 0) {
        return ops_tick(eng, pairs, out, cap);
    }
    if (strcmp(word, "ROLLBACK") == 0) {
        return ops_rollback(eng, pairs, out, cap);
    }
    if (strcmp(word, "FILTER") == 0) return handle_filter(eng, pairs);
    if (strcmp(word, "LEADERBOARD") == 0) return handle_leaderboard(eng, pairs);
    if (strcmp(word, "REPORT") == 0) return handle_report(eng, pairs);
    if (strcmp(word, "INSPECT") == 0) return handle_inspect(eng, pairs);
    return ST_UNKNOWN_CMD;
}

int main(void) {
    Engine engine;
    ops_init(&engine);
    char line[OUT_CAP];
    char tokens[LX_MAX_TOKENS][LX_TOKEN_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = 0;
        StatusCode status = lex_tokenize(line, tokens, &count);
        if (status != ST_OK) {
            emit_error(status);
            continue;
        }
        if (count == 0) continue;
        char word[LX_TOKEN_MAX];
        upper_command(tokens[0], word);
        if (strcmp(word, "EXIT") == 0 || strcmp(word, "QUIT") == 0) return 0;
        if (!known_command(word)) {
            emit_error(ST_UNKNOWN_CMD);
            continue;
        }
        PairList pairs;
        status = lex_pairs(&tokens[1], count - 1, &pairs);
        if (status != ST_OK) {
            emit_error(status);
            continue;
        }
        char out[OUT_CAP];
        out[0] = '\0';
        status = run_command(&engine, word, &pairs, out, sizeof(out));
        if (status != ST_OK) {
            emit_error(status);
        } else if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    return 0;
}
