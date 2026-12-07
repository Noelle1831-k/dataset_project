#include "common.h"

static const char *const ARTICLE_ALLOWED[] = {
    "id", "topic", "source", "score", "quality", "freshness", "status", NULL
};
static const char *const ARTICLE_REQUIRED[] = {
    "id", "topic", "source", "score", "quality", "freshness", NULL
};
static const char *const UPDATE_REQUIRED[] = {
    "id", NULL
};
static const char *const PREF_ALLOWED[] = {
    "user", "topic", "weight", NULL
};

StatusCode dom_parse_status(const char *text, char out[6])
{
    char lowered[6];
    size_t length = strlen(text);
    if (length >= sizeof(lowered)) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        lowered[index] = ch;
    }
    lowered[length] = '\0';
    if (strcmp(lowered, "live") != 0 && strcmp(lowered, "muted") != 0) {
        return ST_BAD_ARG;
    }
    strcpy(out, lowered);
    return ST_OK;
}

StatusCode dom_build_article(const Line *line, Article *article)
{
    StatusCode status = lex_check(line, ARTICLE_ALLOWED, ARTICLE_REQUIRED);
    if (status != ST_OK) {
        return status;
    }
    Article built;
    memset(&built, 0, sizeof(built));
    if (lex_word(line, "id", 24, true, built.id) != ST_OK ||
        lex_word(line, "topic", 24, true, built.topic) != ST_OK ||
        lex_word(line, "source", 24, true, built.source) != ST_OK) {
        return ST_BAD_ARG;
    }
    long long value = 0;
    status = lex_int(line, "score", 0, 100, true, 0, &value);
    if (status != ST_OK) return status;
    built.score = (int)value;
    status = lex_int(line, "quality", 0, 100, true, 0, &value);
    if (status != ST_OK) return status;
    built.quality = (int)value;
    status = lex_int(line, "freshness", 0, 100, true, 0, &value);
    if (status != ST_OK) return status;
    built.freshness = (int)value;
    strcpy(built.status, "live");
    if (lex_field(line, "status") >= 0 &&
        dom_parse_status(line->vals[lex_field(line, "status")], built.status) != ST_OK) {
        return ST_BAD_ARG;
    }
    *article = built;
    return ST_OK;
}

StatusCode dom_patch_article(const Article *base, const Line *line, Article *article)
{
    StatusCode status = lex_check(line, ARTICLE_ALLOWED, UPDATE_REQUIRED);
    if (status != ST_OK) {
        return status;
    }
    const char *mutable_fields[] = {
        "topic", "source", "score", "quality", "freshness", "status", NULL
    };
    bool changed = false;
    for (int index = 0; mutable_fields[index] != NULL; index++) {
        if (lex_field(line, mutable_fields[index]) >= 0) {
            changed = true;
        }
    }
    if (!changed) {
        return ST_BAD_ARG;
    }
    Article result = *base;
    if (lex_field(line, "topic") >= 0 &&
        lex_word(line, "topic", 24, true, result.topic) != ST_OK) return ST_BAD_ARG;
    if (lex_field(line, "source") >= 0 &&
        lex_word(line, "source", 24, true, result.source) != ST_OK) return ST_BAD_ARG;
    long long value = 0;
    if (lex_field(line, "score") >= 0) {
        status = lex_int(line, "score", 0, 100, true, 0, &value);
        if (status != ST_OK) return status;
        result.score = (int)value;
    }
    if (lex_field(line, "quality") >= 0) {
        status = lex_int(line, "quality", 0, 100, true, 0, &value);
        if (status != ST_OK) return status;
        result.quality = (int)value;
    }
    if (lex_field(line, "freshness") >= 0) {
        status = lex_int(line, "freshness", 0, 100, true, 0, &value);
        if (status != ST_OK) return status;
        result.freshness = (int)value;
    }
    if (lex_field(line, "status") >= 0 &&
        dom_parse_status(line->vals[lex_field(line, "status")], result.status) != ST_OK) {
        return ST_BAD_ARG;
    }
    *article = result;
    return ST_OK;
}

StatusCode dom_build_pref(const Line *line, Pref *pref)
{
    StatusCode status = lex_check(line, PREF_ALLOWED, PREF_ALLOWED);
    if (status != ST_OK) {
        return status;
    }
    Pref built;
    memset(&built, 0, sizeof(built));
    if (lex_word(line, "user", 24, true, built.user) != ST_OK ||
        lex_word(line, "topic", 24, true, built.topic) != ST_OK) {
        return ST_BAD_ARG;
    }
    long long weight = 0;
    status = lex_int(line, "weight", 0, 100, true, 0, &weight);
    if (status != ST_OK) return status;
    built.weight = (int)weight;
    built.used = true;
    *pref = built;
    return ST_OK;
}

StatusCode dom_parse_limit(const Line *line, int *limit)
{
    long long value = 0;
    StatusCode status = lex_int(line, "limit", 1, 20, false, 5, &value);
    if (status != ST_OK) return status;
    *limit = (int)value;
    return ST_OK;
}
