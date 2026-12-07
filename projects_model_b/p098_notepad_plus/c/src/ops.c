#include "common.h"

static const char *CREATE_KEYS[] = {"id", "title", "theme", "text", "status"};
static const char *CREATE_REQ[] = {"id", "title", "theme"};
static const char *EDIT_KEYS[] = {"id", "mode", "text", "pos", "find", "with", "count"};
static const char *EDIT_REQ[] = {"id", "mode"};
static const char *TEXT_REQ[] = {"text"};
static const char *FIND_REQ[] = {"find"};
static const char *UNDO_KEYS[] = {"id", "steps"};
static const char *ID_REQ[] = {"id"};
static const char *REMOVE_KEYS[] = {"id"};

void ops_create(OperationEngine *engine, const Args *args, OpResult *out)
{
    char line[MAX_LINE_LEN];
    if (!lex_clean_keys(args, CREATE_KEYS, 5) || !lex_require(args, CREATE_REQ, 3)) {
        result_err(out, "ARG");
        return;
    }
    const char *id = lex_arg(args, "id");
    const char *title = lex_arg(args, "title");
    const char *theme = lex_arg(args, "theme");
    const char *raw_text = lex_arg(args, "text");
    const char *raw_status = lex_arg(args, "status");
    const char *status = raw_status == NULL ? "active" : raw_status;
    const char *content = raw_text == NULL ? "" : raw_text;
    if (!lex_id_ok(id) || !lex_title_ok(title)) {
        result_err(out, "ARG");
        return;
    }
    if (!lex_theme_ok(theme) || !lex_status_ok(status)) {
        result_err(out, "DOMAIN");
        return;
    }
    if (!lex_text_ok(content)) {
        result_err(out, "RANGE");
        return;
    }
    if (reg_get(engine->registry, id) != NULL) {
        result_err(out, "EXISTS");
        return;
    }
    char decoded[MAX_TEXT + 1];
    lex_decode(content, decoded);
    Document doc;
    dom_make(&doc, id, title, theme, dom_life_from(status), decoded);
    if (!reg_add(engine->registry, &doc)) {
        result_err(out, "RANGE");
        return;
    }
    snprintf(line, sizeof(line), "OK CREATE id=%s rev=%" PRId64 " chars=%" PRId64
             " words=%" PRId64, doc.id, doc.revision, dom_chars(&doc), dom_words(&doc));
    result_ok(out, line);
}

void ops_edit(OperationEngine *engine, const Args *args, OpResult *out)
{
    char new_text[MAX_TEXT + 1];
    char piece[MAX_TEXT + 1];
    char line[MAX_LINE_LEN];
    if (!lex_clean_keys(args, EDIT_KEYS, 7) || !lex_require(args, EDIT_REQ, 2)) {
        result_err(out, "ARG");
        return;
    }
    Document *doc = reg_get(engine->registry, lex_arg(args, "id"));
    if (doc == NULL) {
        result_err(out, "NOT_FOUND");
        return;
    }
    const char *mode = lex_arg(args, "mode");
    if (strcmp(mode, "append") != 0 && strcmp(mode, "prepend") != 0 &&
        strcmp(mode, "insert") != 0 && strcmp(mode, "replace") != 0 &&
        strcmp(mode, "delete") != 0 && strcmp(mode, "archive") != 0 &&
        strcmp(mode, "unarchive") != 0) {
        result_err(out, "ARG");
        return;
    }
    if (doc->status == LIFE_ARCHIVED && strcmp(mode, "unarchive") != 0) {
        result_err(out, "ARCHIVED");
        return;
    }
    snprintf(new_text, sizeof(new_text), "%s", doc->text);
    Lifecycle new_status = doc->status;
    if (strcmp(mode, "append") == 0 || strcmp(mode, "prepend") == 0 ||
        strcmp(mode, "insert") == 0) {
        if (!lex_require(args, TEXT_REQ, 1)) {
            result_err(out, "ARG");
            return;
        }
        const char *raw = lex_arg(args, "text");
        if (!lex_text_ok(raw)) {
            result_err(out, "RANGE");
            return;
        }
        lex_decode(raw, piece);
        if (piece[0] == '\0') {
            result_err(out, "ARG");
            return;
        }
        if (strlen(doc->text) + strlen(piece) > MAX_TEXT) {
            result_err(out, "RANGE");
            return;
        }
        if (strcmp(mode, "append") == 0) {
            snprintf(new_text, sizeof(new_text), "%s%s", doc->text, piece);
        } else if (strcmp(mode, "prepend") == 0) {
            snprintf(new_text, sizeof(new_text), "%s%s", piece, doc->text);
        } else {
            int64_t pos = 0;
            const char *raw_pos = lex_arg(args, "pos");
            if (raw_pos == NULL || !lex_parse_int(raw_pos, 0, (int64_t)strlen(doc->text), &pos)) {
                result_err(out, "ARG");
                return;
            }
            snprintf(new_text, sizeof(new_text), "%.*s%s%s", (int)pos, doc->text,
                     piece, doc->text + pos);
        }
    } else if (strcmp(mode, "replace") == 0) {
        const char *raw_find = lex_arg(args, "find");
        const char *raw_with = lex_arg(args, "with");
        if (!lex_require(args, FIND_REQ, 1) || raw_with == NULL) {
            result_err(out, "ARG");
            return;
        }
        if (!lex_text_ok(raw_find) || !lex_text_ok(raw_with)) {
            result_err(out, "ARG");
            return;
        }
        lex_decode(raw_find, piece);
        char replacement[MAX_TEXT + 1];
        lex_decode(raw_with, replacement);
        if (piece[0] == '\0') {
            result_err(out, "ARG");
            return;
        }
        char *found = strstr(doc->text, piece);
        if (found == NULL) {
            result_err(out, "NO_MATCH");
            return;
        }
        size_t at = (size_t)(found - doc->text);
        size_t new_length = strlen(doc->text) - strlen(piece) + strlen(replacement);
        if (new_length > MAX_TEXT) {
            result_err(out, "RANGE");
            return;
        }
        snprintf(new_text, sizeof(new_text), "%.*s%s%s", (int)at, doc->text,
                 replacement, found + strlen(piece));
    } else if (strcmp(mode, "delete") == 0) {
        int64_t count = 0;
        const char *raw_count = lex_arg(args, "count");
        if (raw_count == NULL ||
            !lex_parse_int(raw_count, 1, (int64_t)strlen(doc->text), &count)) {
            result_err(out, "RANGE");
            return;
        }
        snprintf(new_text, sizeof(new_text), "%.*s",
                 (int)(strlen(doc->text) - (size_t)count), doc->text);
    } else if (strcmp(mode, "archive") == 0) {
        if (doc->status == LIFE_ARCHIVED) {
            result_err(out, "ARCHIVED");
            return;
        }
        new_status = LIFE_ARCHIVED;
    } else {
        if (doc->status == LIFE_ACTIVE) {
            result_err(out, "ARG");
            return;
        }
        new_status = LIFE_ACTIVE;
    }
    if (strlen(new_text) > MAX_TEXT) {
        result_err(out, "RANGE");
        return;
    }
    jrn_record(engine->journal, doc, mode);
    snprintf(doc->text, sizeof(doc->text), "%s", new_text);
    doc->status = new_status;
    doc->revision += 1;
    snprintf(line, sizeof(line), "OK EDIT id=%s mode=%s rev=%" PRId64
             " chars=%" PRId64 " words=%" PRId64 " score=%" PRId64,
             doc->id, mode, doc->revision, dom_chars(doc), dom_words(doc), dom_score(doc));
    result_ok(out, line);
}

void ops_undo(OperationEngine *engine, const Args *args, OpResult *out)
{
    char line[MAX_LINE_LEN];
    if (!lex_clean_keys(args, UNDO_KEYS, 2) || !lex_require(args, ID_REQ, 1)) {
        result_err(out, "ARG");
        return;
    }
    int64_t steps = 1;
    const char *raw_steps = lex_arg(args, "steps");
    if (raw_steps != NULL && !lex_parse_int(raw_steps, 1, 20, &steps)) {
        result_err(out, "ARG");
        return;
    }
    Document *doc = reg_get(engine->registry, lex_arg(args, "id"));
    if (doc == NULL) {
        result_err(out, "NOT_FOUND");
        return;
    }
    if (jrn_undo(engine->journal, doc, steps) == 0) {
        result_err(out, "EMPTY");
        return;
    }
    snprintf(line, sizeof(line), "OK UNDO id=%s rev=%" PRId64 " chars=%" PRId64
             " words=%" PRId64 " score=%" PRId64,
             doc->id, doc->revision, dom_chars(doc), dom_words(doc), dom_score(doc));
    result_ok(out, line);
}

void ops_remove(OperationEngine *engine, const Args *args, OpResult *out)
{
    char line[MAX_LINE_LEN];
    if (!lex_clean_keys(args, REMOVE_KEYS, 1) || !lex_require(args, ID_REQ, 1)) {
        result_err(out, "ARG");
        return;
    }
    const char *id = lex_arg(args, "id");
    if (!reg_remove(engine->registry, id)) {
        result_err(out, "NOT_FOUND");
        return;
    }
    jrn_discard(engine->journal, id);
    snprintf(line, sizeof(line), "OK REMOVE id=%s", id);
    result_ok(out, line);
}
