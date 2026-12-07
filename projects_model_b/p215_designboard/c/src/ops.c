#include "common.h"

static const char *const DEFINE_ALLOWED[8] = {"id", "kind", "x", "y", "w", "h",
                                              "style", "note"};
static const char *const UPDATE_ALLOWED[6] = {"id", "dx", "dy", "scale",
                                              "style", "note"};
static const char *const LINK_ALLOWED[3] = {"from", "to", "label"};
static const char *const ONE_KEY[1] = {"id"};
static const char *const ROLLBACK_ALLOWED[1] = {"n"};

static StatusCode optional_int(const Command *args, const char *key,
                               int64_t fallback, int64_t lo, int64_t hi,
                               int64_t *out) {
    const char *value = lex_value(args, key);
    if (value == NULL) {
        *out = fallback;
        return ST_OK;
    }
    return lex_int(value, lo, hi, out);
}

static bool update_touched(const Command *args) {
    return lex_has(args, "dx") || lex_has(args, "dy") || lex_has(args, "scale") ||
           lex_has(args, "style") || lex_has(args, "note");
}

static int edge_compare(const void *left, const void *right) {
    const Edge *a_edge = (const Edge *)left;
    const Edge *b_edge = (const Edge *)right;
    const int compared = strcmp(a_edge->to, b_edge->to);
    if (compared != 0) {
        return compared;
    }
    return strcmp(a_edge->label, b_edge->label);
}

static StatusCode op_define(Engine *engine, const Command *args, LineSink sink,
                            void *ctx) {
    StatusCode status = lex_reject_extra(args, DEFINE_ALLOWED, 8);
    if (status != ST_OK) {
        return status;
    }
    const char *id_text = NULL;
    const char *kind_text = NULL;
    status = lex_require(args, "id", &id_text);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(args, "kind", &kind_text);
    if (status != ST_OK) {
        return status;
    }
    int64_t x = 0;
    int64_t y = 0;
    int64_t w = 100;
    int64_t h = 100;
    status = optional_int(args, "x", 0, 0, 1000, &x);
    if (status != ST_OK) {
        return status;
    }
    status = optional_int(args, "y", 0, 0, 1000, &y);
    if (status != ST_OK) {
        return status;
    }
    status = optional_int(args, "w", 100, 1, 1000, &w);
    if (status != ST_OK) {
        return status;
    }
    status = optional_int(args, "h", 100, 1, 1000, &h);
    if (status != ST_OK) {
        return status;
    }
    const char *style_text = lex_value(args, "style");
    const char *note_text = lex_value(args, "note");
    Element element;
    status = dom_build(id_text, kind_text, (int)x, (int)y, (int)w, (int)h,
                       style_text == NULL ? "solid" : style_text,
                       note_text == NULL ? "" : note_text, &element);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(&engine->registry, &element);
    if (status != ST_OK) {
        return status;
    }
    char fields[256];
    char line[512];
    dom_fields(&element, fields, sizeof(fields));
    snprintf(line, sizeof(line), "OK DEFINE %s total=%d", fields,
             reg_count(&engine->registry));
    sink(line, ctx);
    return ST_OK;
}

static StatusCode op_update(Engine *engine, const Command *args, LineSink sink,
                            void *ctx) {
    StatusCode status = lex_reject_extra(args, UPDATE_ALLOWED, 6);
    if (status != ST_OK) {
        return status;
    }
    const char *id_text = NULL;
    status = lex_require(args, "id", &id_text);
    if (status != ST_OK) {
        return status;
    }
    if (!update_touched(args)) {
        return ST_BAD_ARG;
    }
    Element *element = NULL;
    status = reg_get(&engine->registry, id_text, &element);
    if (status != ST_OK) {
        return status;
    }
    int64_t dx = 0;
    int64_t dy = 0;
    status = optional_int(args, "dx", 0, -2000, 2000, &dx);
    if (status != ST_OK) {
        return status;
    }
    status = optional_int(args, "dy", 0, -2000, 2000, &dy);
    if (status != ST_OK) {
        return status;
    }
    const char *scale_text = lex_value(args, "scale");
    if (scale_text != NULL) {
        int64_t scale = 0;
        status = lex_int(scale_text, 100, MAX_LEGAL_SCALE, &scale);
        if (status != ST_OK) {
            return status;
        }
        dom_scale(element, (int)scale);
    }
    if (lex_has(args, "dx") || lex_has(args, "dy")) {
        dom_move(element, (int)dx, (int)dy);
    }
    const char *style_text = lex_value(args, "style");
    if (style_text != NULL) {
        status = lex_enum(style_text, STYLES, 3, element->style, STYLE_CAP);
        if (status != ST_OK) {
            return status;
        }
    }
    const char *note_text = lex_value(args, "note");
    if (note_text != NULL) {
        status = lex_note(note_text, element->note);
        if (status != ST_OK) {
            return status;
        }
    }
    char line[512];
    snprintf(line, sizeof(line),
             "OK UPDATE id=%s x=%d y=%d w=%d h=%d style=%s rev=%" PRId64,
             element->id, element->x, element->y, element->w, element->h,
             element->style, engine->registry.rev);
    sink(line, ctx);
    return ST_OK;
}

static StatusCode op_link(Engine *engine, const Command *args, LineSink sink,
                          void *ctx) {
    StatusCode status = lex_reject_extra(args, LINK_ALLOWED, 3);
    if (status != ST_OK) {
        return status;
    }
    const char *source_text = NULL;
    const char *target_text = NULL;
    status = lex_require(args, "from", &source_text);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(args, "to", &target_text);
    if (status != ST_OK) {
        return status;
    }
    char source[ID_CAP];
    char target[ID_CAP];
    char label[LABEL_CAP];
    status = lex_id(source_text, source);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(target_text, target);
    if (status != ST_OK) {
        return status;
    }
    const char *label_text = lex_value(args, "label");
    status = lex_enum(label_text == NULL ? "flow" : label_text, LABELS, 3,
                      label, LABEL_CAP);
    if (status != ST_OK) {
        return status;
    }
    status = reg_link(&engine->registry, source, target, label);
    if (status != ST_OK) {
        return status;
    }
    char line[512];
    snprintf(line, sizeof(line), "OK LINK from=%s to=%s label=%s edges=%d",
             source, target, label, reg_edge_count(&engine->registry));
    sink(line, ctx);
    return ST_OK;
}

static StatusCode op_inspect(Engine *engine, const Command *args, LineSink sink,
                             void *ctx) {
    StatusCode status = lex_reject_extra(args, ONE_KEY, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *id_text = NULL;
    status = lex_require(args, "id", &id_text);
    if (status != ST_OK) {
        return status;
    }
    Element *element = NULL;
    status = reg_get(&engine->registry, id_text, &element);
    if (status != ST_OK) {
        return status;
    }
    char fields[256];
    char line[512];
    dom_fields(element, fields, sizeof(fields));
    snprintf(line, sizeof(line), "OK INSPECT %s area=%d rev=%" PRId64, fields,
             dom_area(element), engine->registry.rev);
    sink(line, ctx);
    if (element->note[0] != '\0') {
        snprintf(line, sizeof(line), "NOTE text=%s", element->note);
        sink(line, ctx);
    }
    const int total_edges = reg_edge_count(&engine->registry);
    Edge *edges = NULL;
    if (total_edges > 0) {
        edges = (Edge *)malloc((size_t)total_edges * sizeof(Edge));
        if (edges == NULL) {
            return ST_INTERNAL;
        }
        const int written = reg_outgoing(&engine->registry, element->id,
                                         edges, total_edges);
        if (written > 1) {
            qsort(edges, (size_t)written, sizeof(Edge), edge_compare);
        }
        for (int index = 0; index < written; ++index) {
            snprintf(line, sizeof(line), "EDGE to=%s label=%s", edges[index].to,
                     edges[index].label);
            sink(line, ctx);
        }
    }
    free(edges);
    return ST_OK;
}

static StatusCode op_rollback(Engine *engine, const Command *args, LineSink sink,
                              void *ctx) {
    StatusCode status = lex_reject_extra(args, ROLLBACK_ALLOWED, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *count_text = NULL;
    status = lex_require(args, "n", &count_text);
    if (status != ST_OK) {
        return status;
    }
    int64_t count = 0;
    status = lex_int(count_text, 1, 1000, &count);
    if (status != ST_OK) {
        return status;
    }
    Snapshot base;
    memset(&base, 0, sizeof(base));
    int undone = 0;
    status = jrn_rollback(&engine->journal, (int)count, &base, &undone);
    if (status != ST_OK) {
        return status;
    }
    reg_restore(&engine->registry, &base);
    jrn_discard(&engine->journal, undone);
    char line[256];
    snprintf(line, sizeof(line),
             "OK ROLLBACK undone=%d rev=%" PRId64 " elements=%d", undone,
             engine->registry.rev, reg_count(&engine->registry));
    sink(line, ctx);
    return ST_OK;
}

static StatusCode op_report(Engine *engine, const Command *args, LineSink sink,
                            void *ctx) {
    StatusCode status = lex_reject_extra(args, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    return met_report(&engine->registry, sink, ctx);
}

void ops_init(Engine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(Engine *engine) {
    jrn_free(&engine->journal);
    reg_free(&engine->registry);
}

StatusCode ops_execute(Engine *engine, const Command *args, LineSink sink, void *ctx) {
    const char *cmd = args->cmd;
    bool mutating = false;
    StatusCode status = ST_OK;
    if (strcmp(cmd, "DEFINE") == 0) {
        mutating = true;
    } else if (strcmp(cmd, "UPDATE") == 0) {
        mutating = true;
    } else if (strcmp(cmd, "LINK") == 0) {
        mutating = true;
    } else if (strcmp(cmd, "FILTER") != 0 && strcmp(cmd, "INSPECT") != 0 &&
               strcmp(cmd, "ROLLBACK") != 0 && strcmp(cmd, "REPORT") != 0) {
        return ST_UNKNOWN_CMD;
    }
    Snapshot pre;
    memset(&pre, 0, sizeof(pre));
    if (mutating) {
        status = reg_snapshot(&engine->registry, &pre);
        if (status != ST_OK) {
            return status;
        }
        engine->registry.rev += 1;
    }
    if (strcmp(cmd, "DEFINE") == 0) {
        status = op_define(engine, args, sink, ctx);
    } else if (strcmp(cmd, "UPDATE") == 0) {
        status = op_update(engine, args, sink, ctx);
    } else if (strcmp(cmd, "LINK") == 0) {
        status = op_link(engine, args, sink, ctx);
    } else if (strcmp(cmd, "FILTER") == 0) {
        status = srch_filter(&engine->registry, args, sink, ctx);
    } else if (strcmp(cmd, "INSPECT") == 0) {
        status = op_inspect(engine, args, sink, ctx);
    } else if (strcmp(cmd, "ROLLBACK") == 0) {
        status = op_rollback(engine, args, sink, ctx);
    } else {
        status = op_report(engine, args, sink, ctx);
    }
    if (mutating) {
        if (status == ST_OK) {
            jrn_record(&engine->journal, &pre);
        } else {
            engine->registry.rev -= 1;
            snap_free(&pre);
        }
    }
    return status;
}
