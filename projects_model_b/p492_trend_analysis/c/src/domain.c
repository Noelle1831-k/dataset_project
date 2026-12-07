#include "common.h"

bool dom_valid_word(const char *text, size_t limit, const char *extra) {
    const size_t length = strlen(text);
    if (length == 0 || length > limit) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        const char ch = text[index];
        const bool digit = ch >= '0' && ch <= '9';
        const bool upper = ch >= 'A' && ch <= 'Z';
        const bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || strchr(extra, ch) != NULL)) {
            return false;
        }
    }
    return true;
}

int64_t dom_score(const Entity *entity) {
    return (entity->reach * 7 + entity->engagement * 3) / 10
           + (entity->sentiment + 100) * 50;
}

StatusCode dom_build(const Pairs *pairs, Entity *entity) {
    const char *id = pairs_get(pairs, "id");
    const char *topic = pairs_get(pairs, "topic");
    const char *category = pairs_get(pairs, "category");
    const char *sentiment = pairs_get(pairs, "sentiment");
    const char *reach = pairs_get(pairs, "reach");
    const char *engagement = pairs_get(pairs, "engagement");
    if (id == NULL || topic == NULL || category == NULL || sentiment == NULL
        || reach == NULL || engagement == NULL) {
        return ST_BAD_ARG;
    }
    if (!dom_valid_word(id, 16, "_") || !dom_valid_word(topic, 32, "_-")) {
        return ST_BAD_ARG;
    }
    Entity built;
    built.sentiment = 0;
    built.reach = 0;
    built.engagement = 0;
    memcpy(built.id, id, strlen(id) + 1);
    memcpy(built.topic, topic, strlen(topic) + 1);
    StatusCode status = lex_parse_category(category, built.category);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(sentiment, -100, 100, &built.sentiment);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(reach, 0, 1000000, &built.reach);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(engagement, 0, 1000000, &built.engagement);
    if (status != ST_OK) {
        return status;
    }
    *entity = built;
    return ST_OK;
}

StatusCode dom_change(const Entity *current, const Pairs *pairs, Entity *revised) {
    Entity next = *current;
    for (int index = 0; index < pairs->count; ++index) {
        const char *key = pairs->keys[index];
        const char *text = pairs->values[index];
        if (strcmp(key, "id") == 0) {
            continue;
        }
        if (strcmp(key, "topic") == 0) {
            if (!dom_valid_word(text, 32, "_-")) {
                return ST_BAD_ARG;
            }
            memcpy(next.topic, text, strlen(text) + 1);
        } else if (strcmp(key, "category") == 0) {
            StatusCode status = lex_parse_category(text, next.category);
            if (status != ST_OK) {
                return status;
            }
        } else {
            const int64_t low = strcmp(key, "sentiment") == 0 ? -100 : 0;
            const int64_t high = strcmp(key, "sentiment") == 0 ? 100 : 1000000;
            int64_t value = 0;
            StatusCode status = lex_parse_int(text, low, high, &value);
            if (status != ST_OK) {
                return status;
            }
            if (strcmp(key, "sentiment") == 0) {
                next.sentiment = value;
            } else if (strcmp(key, "reach") == 0) {
                next.reach = value;
            } else {
                next.engagement = value;
            }
        }
    }
    *revised = next;
    return ST_OK;
}
