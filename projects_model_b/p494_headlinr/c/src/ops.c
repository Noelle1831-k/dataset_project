#include "common.h"

static int exact(const Parsed *parsed, const char **keys, int count) {
    if (parsed->field_count != count) return 0;
    for (int index = 0; index < count; index++) {
        if (lex_field(parsed, keys[index]) == NULL) return 0;
    }
    return 1;
}

static int only(const Parsed *parsed, const char **keys, int count) {
    for (int field = 0; field < parsed->field_count; field++) {
        int allowed = 0;
        for (int index = 0; index < count; index++) {
            allowed = allowed || strcmp(parsed->fields[field].key, keys[index]) == 0;
        }
        if (!allowed) return 0;
    }
    return 1;
}

static void reply_one(Reply *reply, const char *line) {
    reply->count = 1;
    strcpy(reply->lines[0], line);
}

StatusCode ops_publish(Ops *ops, const Parsed *parsed, Reply *reply) {
    const char *keys[] = {"id", "topic", "source", "quality", "length"};
    if (!exact(parsed, keys, 5)) return reply_one(reply, "ERR ARGS"), ST_BAD_ARG;
    const char *id = lex_field(parsed, "id");
    const char *topic = lex_field(parsed, "topic");
    const char *source = lex_field(parsed, "source");
    if (!lex_slug(id) || !lex_slug(topic) || !lex_slug(source)) return reply_one(reply, "ERR VALUE"), ST_BAD_ARG;
    int64_t quality = 0, length = 0;
    if (!lex_integer(lex_field(parsed, "quality"), 0, 100, &quality)
        || !lex_integer(lex_field(parsed, "length"), 1, 100000, &length)) {
        return reply_one(reply, "ERR VALUE"), ST_BAD_ARG;
    }
    if (reg_get(ops->registry, id) != NULL) return reply_one(reply, "ERR EXISTS"), ST_EXISTS;
    Article article;
    memset(&article, 0, sizeof(article));
    strcpy(article.id, id);
    strcpy(article.topic, topic);
    strcpy(article.source, source);
    article.quality = quality;
    article.length = length;
    if (!dom_valid(&article)) return reply_one(reply, "ERR VALUE"), ST_BAD_ARG;
    jrn_add(ops->journal, id, ops->registry->next_seq);
    Article *saved = reg_add(ops->registry, &article);
    snprintf(reply->lines[0], REPLY_LEN, "OK PUBLISH id=%s seq=%lld", id, (long long)saved->seq);
    reply->count = 1;
    return ST_OK;
}

StatusCode ops_revise(Ops *ops, const Parsed *parsed, Reply *reply) {
    const char *keys[] = {"id", "topic", "source", "quality", "length"};
    if (parsed->field_count < 2 || !only(parsed, keys, 5) || lex_field(parsed, "id") == NULL) {
        return reply_one(reply, "ERR ARGS"), ST_BAD_ARG;
    }
    const char *id = lex_field(parsed, "id");
    if (!lex_slug(id)) return reply_one(reply, "ERR VALUE"), ST_BAD_ARG;
    Article *article = reg_get(ops->registry, id);
    if (article == NULL) return reply_one(reply, "ERR NOT_FOUND"), ST_NOT_FOUND;
    const char *topic = lex_field(parsed, "topic");
    const char *source = lex_field(parsed, "source");
    int64_t quality = article->quality, length = article->length;
    if ((topic != NULL && !lex_slug(topic)) || (source != NULL && !lex_slug(source))) {
        return reply_one(reply, "ERR VALUE"), ST_BAD_ARG;
    }
    if (lex_field(parsed, "quality") != NULL
        && !lex_integer(lex_field(parsed, "quality"), 0, 100, &quality)) {
        return reply_one(reply, "ERR VALUE"), ST_BAD_ARG;
    }
    if (lex_field(parsed, "length") != NULL
        && !lex_integer(lex_field(parsed, "length"), 1, 100000, &length)) {
        return reply_one(reply, "ERR VALUE"), ST_BAD_ARG;
    }
    Article previous = *article;
    jrn_edit(ops->journal, &previous, ops->registry->next_seq);
    if (topic != NULL) strcpy(article->topic, topic);
    if (source != NULL) strcpy(article->source, source);
    article->quality = quality;
    article->length = length;
    snprintf(reply->lines[0], REPLY_LEN, "OK REVISE id=%s quality=%lld length=%lld",
             id, (long long)quality, (long long)length);
    reply->count = 1;
    return ST_OK;
}

StatusCode ops_retract(Ops *ops, const Parsed *parsed, Reply *reply) {
    const char *keys[] = {"id"};
    if (!exact(parsed, keys, 1)) return reply_one(reply, "ERR ARGS"), ST_BAD_ARG;
    const char *id = lex_field(parsed, "id");
    if (!lex_slug(id)) return reply_one(reply, "ERR VALUE"), ST_BAD_ARG;
    Article *article = reg_get(ops->registry, id);
    if (article == NULL) return reply_one(reply, "ERR NOT_FOUND"), ST_NOT_FOUND;
    Article previous = *article;
    jrn_drop(ops->journal, &previous, ops->registry->next_seq);
    reg_remove(ops->registry, id);
    snprintf(reply->lines[0], REPLY_LEN, "OK RETRACT id=%s", id);
    reply->count = 1;
    return ST_OK;
}

StatusCode ops_pref(Ops *ops, const Parsed *parsed, Reply *reply) {
    const char *keys[] = {"topic", "weight"};
    if (!exact(parsed, keys, 2)) return reply_one(reply, "ERR ARGS"), ST_BAD_ARG;
    const char *topic = lex_field(parsed, "topic");
    if (!lex_slug(topic)) return reply_one(reply, "ERR VALUE"), ST_BAD_ARG;
    int64_t weight = 0;
    if (!lex_integer(lex_field(parsed, "weight"), 0, 100, &weight)) {
        return reply_one(reply, "ERR VALUE"), ST_BAD_ARG;
    }
    int prior = prefs_find(ops->preferences, topic);
    int had_previous = prior >= 0;
    int64_t previous_weight = had_previous ? ops->preferences->items[prior].weight : 0;
    jrn_pref(ops->journal, topic, had_previous, previous_weight, ops->registry->next_seq);
    prefs_set(ops->preferences, topic, weight);
    snprintf(reply->lines[0], REPLY_LEN, "OK PREF topic=%s weight=%lld", topic, (long long)weight);
    reply->count = 1;
    return ST_OK;
}
