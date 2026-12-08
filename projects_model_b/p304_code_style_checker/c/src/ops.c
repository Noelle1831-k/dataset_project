#include "common.h"

static bool ops_checkpoint(OperationEngine *engine) {
    RegistryState current;
    if (!reg_capture(engine->registry, &current)) {
        return false;
    }
    jrn_capture(engine->journal, current);
    return true;
}

static void emit_error(FILE *out, const char *error) {
    fprintf(out, "ERR %s\n", error);
}

void ops_register(OperationEngine *engine, int token_count,
                  char tokens[][MAX_TOKEN], FILE *out) {
    if (token_count != 5) {
        emit_error(out, "ARG_COUNT");
        return;
    }
    DecodedText id = lex_decode_id(tokens[1]);
    if (id.error != NULL) {
        emit_error(out, id.error);
        return;
    }
    DecodedText path = lex_decode_path(tokens[2]);
    if (path.error != NULL) {
        emit_error(out, path.error);
        return;
    }
    DecodedText lang = lex_decode_lang(tokens[3]);
    if (lang.error != NULL) {
        emit_error(out, lang.error);
        return;
    }
    DecodedInt lines = lex_decode_int(tokens[4], 1, MAX_COUNT);
    if (lines.error != NULL) {
        emit_error(out, lines.error);
        return;
    }
    if (reg_find(engine->registry, id.value) >= 0) {
        emit_error(out, "DUPLICATE");
        return;
    }
    if (!ops_checkpoint(engine)) {
        emit_error(out, "ALLOC");
        return;
    }
    FileRecord record = dom_make_record(id.value, path.value, lang.value, lines.value);
    if (!reg_add(engine->registry, &record)) {
        emit_error(out, "ALLOC");
        return;
    }
    fprintf(out, "OK REGISTER id=%s path=%s lang=%s lines=%" PRId64 "\n",
            id.value, path.value, lang.value, lines.value);
}

void ops_audit(OperationEngine *engine, int token_count,
               char tokens[][MAX_TOKEN], FILE *out) {
    if (token_count != 6) {
        emit_error(out, "ARG_COUNT");
        return;
    }
    DecodedText id = lex_decode_id(tokens[1]);
    if (id.error != NULL) {
        emit_error(out, id.error);
        return;
    }
    FileRecord *record = reg_get(engine->registry, id.value);
    if (record == NULL) {
        emit_error(out, "NOT_FOUND");
        return;
    }
    int64_t counts[4] = {0, 0, 0, 0};
    for (int index = 0; index < 4; index++) {
        DecodedInt decoded = lex_decode_int(tokens[index + 2], 0, MAX_COUNT);
        if (decoded.error != NULL) {
            emit_error(out, decoded.error);
            return;
        }
        counts[index] = decoded.value;
    }
    if (!ops_checkpoint(engine)) {
        emit_error(out, "ALLOC");
        return;
    }
    dom_apply_audit(record, counts);
    fprintf(out, "OK AUDIT id=%s score=%" PRId64 " grade=%s status=%s\n",
            id.value, record->score, record->grade, record->status);
}

void ops_remove(OperationEngine *engine, int token_count,
                char tokens[][MAX_TOKEN], FILE *out) {
    if (token_count != 2) {
        emit_error(out, "ARG_COUNT");
        return;
    }
    DecodedText id = lex_decode_id(tokens[1]);
    if (id.error != NULL) {
        emit_error(out, id.error);
        return;
    }
    if (reg_find(engine->registry, id.value) < 0) {
        emit_error(out, "NOT_FOUND");
        return;
    }
    if (!ops_checkpoint(engine)) {
        emit_error(out, "ALLOC");
        return;
    }
    reg_remove(engine->registry, id.value);
    fprintf(out, "OK REMOVE id=%s\n", id.value);
}

void ops_rollback(OperationEngine *engine, int token_count,
                  char tokens[][MAX_TOKEN], FILE *out) {
    if (token_count != 2) {
        emit_error(out, "ARG_COUNT");
        return;
    }
    RegistryState saved;
    if (!jrn_restore(engine->journal, tokens[1], &saved)) {
        emit_error(out, "SNAPSHOT");
        return;
    }
    if (!ops_checkpoint(engine)) {
        reg_state_free(&saved);
        emit_error(out, "ALLOC");
        return;
    }
    if (!reg_restore(engine->registry, &saved)) {
        reg_state_free(&saved);
        emit_error(out, "ALLOC");
        return;
    }
    reg_state_free(&saved);
    fprintf(out, "OK ROLLBACK snapshot=%s files=%" PRId64 "\n",
            tokens[1], reg_count(engine->registry));
}
