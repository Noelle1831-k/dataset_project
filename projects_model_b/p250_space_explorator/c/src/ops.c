#include "common.h"

void ops_init(Engine *engine) {
    reg_init(&engine->reg);
    jrn_init(&engine->jrn);
}

void ops_free(Engine *engine) {
    reg_free(&engine->reg);
    jrn_free(&engine->jrn);
}

static void print_field_value(const char *field, const char *text, int64_t number) {
    if (strcmp(field, "name") == 0 || strcmp(field, "kind") == 0) {
        printf("=%s\n", text);
    } else {
        printf("=%" PRId64 "\n", number);
    }
}

static bool ops_register(Engine *engine, const Tokens *tok) {
    Body body;
    const char *err = NULL;
    if (!dom_build_body(tok, &body, &err)) {
        printf("%s\n", err);
        return true;
    }
    if (!reg_add(&engine->reg, &body)) {
        printf("ERR DUP_ID\n");
        return true;
    }
    jrn_record(&engine->jrn, JRN_ADD, body.id, NULL, &body);
    printf("OK REGISTERED %s %d\n", body.id, engine->reg.count);
    return true;
}

static bool ops_update(Engine *engine, const Tokens *tok) {
    char id[MAX_ID];
    char text[MAX_NAME];
    const char *err = NULL;
    const Body *found = NULL;
    Body before;
    Body updated;
    bool is_text = false;
    int64_t number = 0;
    if (tok->argc != 3) {
        printf("ERR SYNTAX\n");
        return true;
    }
    if (!lex_id(tok->args[0], id, &err)) {
        printf("%s\n", err);
        return true;
    }
    found = reg_find(&engine->reg, id);
    if (found == NULL) {
        printf("ERR NOT_FOUND\n");
        return true;
    }
    if (!dom_field(tok->args[1], &err)) {
        printf("%s\n", err);
        return true;
    }
    if (!dom_field_value(tok->args[1], tok->args[2], text, &number, &is_text, &err)) {
        printf("%s\n", err);
        return true;
    }
    before = *found;
    updated = before;
    if (is_text) {
        if (strcmp(tok->args[1], "name") == 0) {
            memcpy(updated.name, text, strlen(text) + 1);
        } else {
            memcpy(updated.kind, text, strlen(text) + 1);
        }
    } else if (strcmp(tok->args[1], "orbit") == 0) {
        updated.orbit = number;
    } else if (strcmp(tok->args[1], "mass") == 0) {
        updated.mass = number;
    } else {
        updated.hazard = number;
    }
    reg_replace(&engine->reg, &updated);
    jrn_record(&engine->jrn, JRN_MODIFY, id, &before, &updated);
    printf("OK UPDATED %s %s", id, tok->args[1]);
    print_field_value(tok->args[1], text, number);
    return true;
}

static bool ops_remove(Engine *engine, const Tokens *tok) {
    char id[MAX_ID];
    const char *err = NULL;
    Body removed;
    if (tok->argc != 1) {
        printf("ERR SYNTAX\n");
        return true;
    }
    if (!lex_id(tok->args[0], id, &err)) {
        printf("%s\n", err);
        return true;
    }
    if (!reg_remove(&engine->reg, id, &removed)) {
        printf("ERR NOT_FOUND\n");
        return true;
    }
    jrn_record(&engine->jrn, JRN_DELETE, id, &removed, NULL);
    printf("OK REMOVED %s %d\n", id, engine->reg.count);
    return true;
}

static bool ops_probe(Engine *engine, const Tokens *tok) {
    char buf[160];
    if (tok->argc < 1) {
        printf("ERR SYNTAX\n");
        return true;
    }
    if (tok->argc > 4) {
        printf("ERR BAD_ARG\n");
        return true;
    }
    for (int i = 0; i < tok->argc; ++i) {
        char id[MAX_ID];
        const char *err = NULL;
        const Body *body = NULL;
        if (!lex_id(tok->args[i], id, &err)) {
            printf("ERR BAD_ID\n");
            continue;
        }
        body = reg_find(&engine->reg, id);
        if (body == NULL) {
            printf("ERR NOT_FOUND %s\n", id);
        } else {
            dom_line(body, buf, sizeof(buf));
            printf("%s\n", buf);
        }
    }
    return true;
}

static bool ops_quiz(Engine *engine, const Tokens *tok) {
    char id[MAX_ID];
    const char *err = NULL;
    int64_t hits = 0;
    int64_t total = 0;
    if (tok->argc != 3) {
        printf("ERR SYNTAX\n");
        return true;
    }
    if (!lex_id(tok->args[0], id, &err)) {
        printf("%s\n", err);
        return true;
    }
    if (!lex_int(tok->args[1], 0, 1000, &hits, &err) ||
        !lex_int(tok->args[2], 1, 1000, &total, &err)) {
        printf("%s\n", err);
        return true;
    }
    if (hits > total) {
        printf("ERR BAD_ARG\n");
        return true;
    }
    if (reg_find(&engine->reg, id) == NULL) {
        printf("ERR NOT_FOUND\n");
        return true;
    }
    int64_t bp = (hits * 10000 + total / 2) / total;
    printf("QUIZ %s %" PRId64 " %s\n", id, bp, met_grade(bp));
    return true;
}

static bool ops_rollback(Engine *engine, const Tokens *tok) {
    const char *err = NULL;
    int64_t steps = 0;
    int64_t remaining = 0;
    if (tok->argc != 1) {
        printf("ERR SYNTAX\n");
        return true;
    }
    if (!lex_int(tok->args[0], 1, 100, &steps, &err)) {
        printf("%s\n", err);
        return true;
    }
    if (!jrn_rollback(&engine->jrn, &engine->reg, steps, &remaining)) {
        printf("ERR EMPTY\n");
        return true;
    }
    printf("OK ROLLBACK %" PRId64 " %d\n", remaining, engine->reg.count);
    return true;
}

static bool ops_report(Engine *engine, const Tokens *tok) {
    if (tok->argc != 0) {
        printf("ERR SYNTAX\n");
        return true;
    }
    met_report(&engine->reg);
    return true;
}

static bool ops_inspect(Engine *engine, const Tokens *tok) {
    char id[MAX_ID];
    char buf[160];
    const char *err = NULL;
    const Body *body = NULL;
    if (tok->argc != 1) {
        printf("ERR SYNTAX\n");
        return true;
    }
    if (!lex_id(tok->args[0], id, &err)) {
        printf("%s\n", err);
        return true;
    }
    body = reg_find(&engine->reg, id);
    if (body == NULL) {
        printf("ERR NOT_FOUND\n");
        return true;
    }
    dom_line(body, buf, sizeof(buf));
    printf("%s\n", buf);
    printf("HIST %d\n", jrn_revisions_for(&engine->jrn, id));
    printf("SCORE %" PRId64 "\n", dom_score(body));
    return true;
}

bool ops_handle(Engine *engine, const Tokens *tok) {
    if (strcmp(tok->cmd, "REGISTER") == 0) {
        return ops_register(engine, tok);
    }
    if (strcmp(tok->cmd, "UPDATE") == 0) {
        return ops_update(engine, tok);
    }
    if (strcmp(tok->cmd, "REMOVE") == 0) {
        return ops_remove(engine, tok);
    }
    if (strcmp(tok->cmd, "PROBE") == 0) {
        return ops_probe(engine, tok);
    }
    if (strcmp(tok->cmd, "QUIZ") == 0) {
        return ops_quiz(engine, tok);
    }
    if (strcmp(tok->cmd, "ROLLBACK") == 0) {
        return ops_rollback(engine, tok);
    }
    if (strcmp(tok->cmd, "REPORT") == 0) {
        return ops_report(engine, tok);
    }
    if (strcmp(tok->cmd, "INSPECT") == 0) {
        return ops_inspect(engine, tok);
    }
    return false;
}
