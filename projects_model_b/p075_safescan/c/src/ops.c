#include "common.h"

static const char *const OPS_FIELDS[4] = {"size", "risk", "path", "quarantine"};

StatusCode ops_register(Registry *reg, Journal *jrn, const LexLine *cmd) {
    if (cmd->argc != 4) {
        return ST_SYNTAX;
    }
    char rid[SC_ID_MAX + 1];
    char path[SC_PATH_MAX + 1];
    if (!lex_id(cmd->args[0], rid) || !lex_path(cmd->args[1], path)) {
        return ST_BAD_ARG;
    }
    int64_t size_kb = 0;
    int64_t risk = 0;
    if (!lex_uint(cmd->args[2], 1, SC_MAX_SIZE, &size_kb) ||
        !lex_uint(cmd->args[3], 0, SC_MAX_RISK, &risk)) {
        return ST_BOUNDS;
    }
    if (reg_find(reg, rid) != NULL) {
        return ST_DUP;
    }
    if (reg_size(reg) >= SC_MAX_FILES) {
        return ST_LIMIT;
    }
    jrn_record(jrn, reg);
    DomRecord rec;
    dom_create(&rec, rid, path, size_kb, risk);
    reg_insert(reg, &rec);
    printf("OK REGISTER %s %s\n", rid, dom_status(&rec));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *jrn, const LexLine *cmd) {
    if (cmd->argc != 1) {
        return ST_SYNTAX;
    }
    char rid[SC_ID_MAX + 1];
    if (!lex_id(cmd->args[0], rid)) {
        return ST_BAD_ARG;
    }
    if (reg_find(reg, rid) == NULL) {
        return ST_NOT_FOUND;
    }
    jrn_record(jrn, reg);
    reg_remove(reg, rid);
    printf("OK REMOVE %s\n", rid);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *jrn, const LexLine *cmd) {
    if (cmd->argc != 3) {
        return ST_SYNTAX;
    }
    char rid[SC_ID_MAX + 1];
    char field[SC_ID_MAX + 1];
    if (!lex_id(cmd->args[0], rid) ||
        !lex_mode(cmd->args[1], OPS_FIELDS, 4, field)) {
        return ST_BAD_ARG;
    }
    DomRecord *rec = reg_find(reg, rid);
    if (rec == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t number = 0;
    char text[SC_PATH_MAX + 1];
    text[0] = '\0';
    if (strcmp(field, "path") == 0) {
        if (!lex_path(cmd->args[2], text)) {
            return ST_BAD_ARG;
        }
    } else if (strcmp(field, "size") == 0) {
        if (!lex_uint(cmd->args[2], 1, SC_MAX_SIZE, &number)) {
            return ST_BOUNDS;
        }
    } else if (strcmp(field, "risk") == 0) {
        if (!lex_uint(cmd->args[2], 0, SC_MAX_RISK, &number)) {
            return ST_BOUNDS;
        }
    } else if (!lex_uint(cmd->args[2], 0, 1, &number)) {
        return ST_BOUNDS;
    }
    if (strcmp(field, "quarantine") == 0 && number == 1 &&
        strcmp(dom_base_status(rec->risk), "INFECTED") != 0) {
        return ST_QUARANTINE;
    }
    bool same = false;
    if (strcmp(field, "path") == 0) {
        same = strcmp(rec->path, text) == 0;
    } else if (strcmp(field, "size") == 0) {
        same = rec->size_kb == number;
    } else if (strcmp(field, "risk") == 0) {
        same = rec->risk == number;
    } else {
        same = rec->quarantine == (int)number;
    }
    if (same) {
        return ST_NOCHANGE;
    }
    jrn_record(jrn, reg);
    if (strcmp(field, "path") == 0) {
        strcpy(rec->path, text);
    } else if (strcmp(field, "size") == 0) {
        rec->size_kb = number;
    } else if (strcmp(field, "risk") == 0) {
        rec->risk = number;
    } else {
        rec->quarantine = (int)number;
    }
    char shown[SC_PATH_MAX + 1];
    if (strcmp(field, "path") == 0) {
        strcpy(shown, text);
    } else {
        snprintf(shown, sizeof shown, "%" PRId64, number);
    }
    printf("OK UPDATE %s %s %s %s\n", rid, field, shown, dom_status(rec));
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *jrn, const LexLine *cmd) {
    if (cmd->argc != 1) {
        return ST_SYNTAX;
    }
    int64_t steps = 0;
    if (!lex_uint(cmd->args[0], 1, SC_MAX_JOURNAL, &steps)) {
        return ST_BOUNDS;
    }
    if ((int)steps > jrn_depth(jrn)) {
        return ST_JOURNAL;
    }
    DomRecord rows[SC_MAX_FILES];
    int count = 0;
    jrn_rewind(jrn, (int)steps, rows, &count);
    reg_restore(reg, rows, count);
    printf("OK ROLLBACK %" PRId64 " restored=%d depth=%d\n",
           steps, reg_size(reg), jrn_depth(jrn));
    return ST_OK;
}
