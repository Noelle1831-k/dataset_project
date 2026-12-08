#include "common.h"

static StatusCode decode_steps(const ParsedLine *line, int *steps) {
    const char *raw = lex_value(line, "steps");
    *steps = 1;
    if (raw == NULL) {
        return ST_OK;
    }
    if (strlen(raw) > 4) {
        return ST_ARG;
    }
    int value = 0;
    for (const char *cursor = raw; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) {
            return ST_ARG;
        }
        value = value * 10 + (*cursor - '0');
    }
    if (value < 1 || value > 256) {
        return ST_ARG;
    }
    *steps = value;
    return ST_OK;
}

StatusCode ops_register(Registry *registry, Journal *journal,
                        const ParsedLine *line, Output *out) {
    const char *required[] = {"id", "title", "body", "tags"};
    const char *optional[] = {"desc"};
    StatusCode status = lex_require(line, required, 4, optional, 1);
    if (status != ST_OK) {
        return status;
    }
    char tags[MAX_TAGS][MAX_TAG_LEN + 1];
    int tag_count = 0;
    status = dom_normalize_tags(lex_value(line, "tags"), tags, &tag_count);
    if (status != ST_OK) {
        return status;
    }
    const char *desc = lex_value(line, "desc");
    if (desc == NULL) {
        desc = "-";
    }
    Snippet item;
    status = dom_build_snippet(lex_value(line, "id"), lex_value(line, "title"),
                               lex_value(line, "body"), desc, tags, tag_count,
                               reg_next_seq(registry), &item);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(registry, item.id) >= 0) {
        return ST_EXISTS;
    }
    status = reg_add(registry, &item);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(journal, JK_REGISTER, &item);
    out_add(out, "OK REGISTER %s score=%" PRId64, item.id, item.score);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal,
                      const ParsedLine *line, Output *out) {
    const char *required[] = {"id"};
    const char *optional[] = {"title", "body", "tags", "desc"};
    StatusCode status = lex_require(line, required, 1, optional, 4);
    if (status != ST_OK) {
        return status;
    }
    if (line->argc == 1) {
        return ST_ARG;
    }
    int index = reg_find(registry, lex_value(line, "id"));
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    Snippet old = registry->items[index];
    const char *title = lex_value(line, "title");
    const char *body = lex_value(line, "body");
    const char *desc = lex_value(line, "desc");
    if (title == NULL) {
        title = old.title;
    }
    if (body == NULL) {
        body = old.body;
    }
    if (desc == NULL) {
        desc = old.desc;
    }
    char tags[MAX_TAGS][MAX_TAG_LEN + 1];
    int tag_count = old.tag_count;
    if (lex_has(line, "tags")) {
        status = dom_normalize_tags(lex_value(line, "tags"), tags, &tag_count);
        if (status != ST_OK) {
            return status;
        }
    } else {
        for (int tag = 0; tag < old.tag_count; ++tag) {
            strcpy(tags[tag], old.tags[tag]);
        }
    }
    Snippet candidate;
    status = dom_build_snippet(old.id, title, body, desc, tags, tag_count,
                               old.seq, &candidate);
    if (status != ST_OK) {
        return status;
    }
    candidate.rev = old.rev + 1;
    status = reg_replace(registry, &candidate);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(journal, JK_UPDATE, &old);
    out_add(out, "OK UPDATE %s score=%" PRId64 " rev=%d", candidate.id,
            candidate.score, candidate.rev);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal,
                      const ParsedLine *line, Output *out) {
    const char *required[] = {"id"};
    StatusCode status = lex_require(line, required, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    Snippet old;
    status = reg_remove(registry, lex_value(line, "id"), &old);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(journal, JK_REMOVE, &old);
    out_add(out, "OK REMOVE %s", old.id);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const ParsedLine *line, Output *out) {
    const char *optional[] = {"steps"};
    StatusCode status = lex_require(line, NULL, 0, optional, 1);
    if (status != ST_OK) {
        return status;
    }
    int steps = 0;
    status = decode_steps(line, &steps);
    if (status != ST_OK) {
        return status;
    }
    int applied = 0;
    status = jrn_rollback(journal, registry, steps, &applied);
    if (status != ST_OK) {
        return status;
    }
    out_add(out, "OK ROLLBACK steps=%d", applied);
    return ST_OK;
}

StatusCode ops_inspect(Registry *registry, const ParsedLine *line, Output *out) {
    const char *required[] = {"id"};
    StatusCode status = lex_require(line, required, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    int index = reg_find(registry, lex_value(line, "id"));
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    const Snippet *item = &registry->items[index];
    char tags[(MAX_TAGS * (MAX_TAG_LEN + 1)) + 1];
    dom_tags_text(item, tags);
    out_add(out, "SNIPPET id=%s title=%s body=%s len=%zu tags=%s desc=%s "
            "score=%" PRId64 " rev=%d seq=%" PRId64,
            item->id, item->title, item->body, strlen(item->body), tags,
            item->desc, item->score, item->rev, item->seq);
    return ST_OK;
}
