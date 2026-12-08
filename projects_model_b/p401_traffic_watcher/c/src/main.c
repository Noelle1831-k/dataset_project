#include "common.h"

typedef struct {
    Registry reg;
    Journal journal;
} Session;

static const char *REPORT_KEYS[] = {"id"};

static const char *main_param(const ParsedLine *line, const char *key) {
    for (size_t index = 0; index < line->nparams; ++index) {
        if (strcmp(line->params[index].key, key) == 0) {
            return line->params[index].value;
        }
    }
    return NULL;
}

static StatusCode main_report(Session *session, const ParsedLine *line,
                              LineBuf *out) {
    StatusCode status = lex_ensure(line, REPORT_KEYS, 1);
    if (status != ST_OK) return status;
    if (main_param(line, "id") != NULL) {
        char id[SEG_ID_CAP];
        status = lex_id(line, "id", id, sizeof(id));
        if (status != ST_OK) return status;
        const Segment *segment = reg_get(&session->reg, id);
        if (segment == NULL) return ST_NOT_FOUND;
        met_segment(out, segment);
        return ST_OK;
    }
    Segment segments[SEG_CAP];
    size_t count = reg_all(&session->reg, segments, SEG_CAP);
    srch_order(segments, count);
    const char *top_id = count == 0 ? "-" : segments[0].id;
    int counts[4];
    reg_status_counts(&session->reg, counts);
    met_aggregate(out, segments, count, counts, top_id);
    return ST_OK;
}

static StatusCode main_dispatch(Session *session, const ParsedLine *line,
                                LineBuf *out, bool *stop) {
    if (strcmp(line->verb, "REGISTER") == 0) {
        return ops_register(&session->reg, &session->journal, line, out);
    }
    if (strcmp(line->verb, "UPDATE") == 0) {
        return ops_update(&session->reg, &session->journal, line, out);
    }
    if (strcmp(line->verb, "REMOVE") == 0) {
        return ops_remove(&session->reg, &session->journal, line, out);
    }
    if (strcmp(line->verb, "ROLLBACK") == 0) {
        return ops_rollback(&session->reg, &session->journal, line, out);
    }
    if (strcmp(line->verb, "FILTER") == 0) {
        return srch_filter(&session->reg, line, out);
    }
    if (strcmp(line->verb, "LEADERBOARD") == 0) {
        return srch_leaderboard(&session->reg, line, out);
    }
    if (strcmp(line->verb, "REPORT") == 0) {
        return main_report(session, line, out);
    }
    if (strcmp(line->verb, "EXIT") == 0) {
        StatusCode status = lex_ensure(line, NULL, 0);
        if (status == ST_OK) *stop = true;
        return status;
    }
    return ST_SYNTAX;
}

int main(void) {
    Session session;
    char input[TEXT_CAP + 8];
    bool stop = false;
    memset(&session, 0, sizeof(session));
    while (!stop && fgets(input, sizeof(input), stdin) != NULL) {
        ParsedLine line;
        LineBuf out;
        lb_reset(&out);
        StatusCode status = lex_parse(input, &line);
        if (status == ST_OK && line.blank) {
            continue;
        }
        if (status == ST_OK) {
            status = main_dispatch(&session, &line, &out, &stop);
        }
        if (status != ST_OK) {
            printf("ERR %s\n", st_name(status));
            continue;
        }
        for (size_t index = 0; index < out.count; ++index) {
            printf("%s\n", out.lines[index]);
        }
    }
    return 0;
}
