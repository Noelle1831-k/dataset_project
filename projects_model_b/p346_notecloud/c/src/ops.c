#include "common.h"

static const char *REG_KEYS[] = {"name", "visibility"};
static const char *ADD_KEYS[] = {"nb", "title", "tags", "words", "pinned"};
static const char *ADD_REQ[] = {"nb", "title", "words"};
static const char *UPD_KEYS[] = {"note", "title", "tags", "words", "pinned"};
static const char *RM_KEYS[] = {"note"};
static const char *RB_KEYS[] = {"steps"};

static int ops_need(const Params *params, const char *const *keys, int count,
                    char *err) {
    int i;
    for (i = 0; i < count; i++) {
        if (!lex_has(params, keys[i])) {
            strcpy(err, "ARGS");
            return -1;
        }
    }
    return 0;
}

int ops_register(Registry *reg, Journal *journal, const Params *params,
                 Output *out, char *err) {
    const Param *name_param;
    const Param *vis_param;
    Notebook *nb;
    JournalEntry entry;
    if (lex_reject_unknown(params, REG_KEYS, 2, err) != 0 ||
        ops_need(params, REG_KEYS, 2, err) != 0) {
        return -1;
    }
    name_param = lex_find(params, "name");
    vis_param = lex_find(params, "visibility");
    if (dom_check_name(name_param->value, err) != 0 ||
        dom_check_visibility(vis_param->value, err) != 0) {
        return -1;
    }
    if (reg_name_taken(reg, name_param->value)) {
        strcpy(err, "DUP_NAME");
        return -1;
    }
    nb = reg_add_notebook(reg, name_param->value, vis_param->value);
    if (nb == NULL) {
        strcpy(err, "LIMIT");
        return -1;
    }
    reg_touch(reg);
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.kind, "add_nb");
    entry.nb = nb->id;
    entry.seq = reg->rev;
    jrn_record(journal, &entry);
    snprintf(out->rows[out->count++], NC_LINE_MAX, "OK NB %lld %s %s",
             (long long)nb->id, nb->name, nb->visibility);
    return 0;
}

int ops_add(Registry *reg, Journal *journal, const Params *params,
            Output *out, char *err) {
    const Param *nb_param;
    const Param *title_param;
    const Param *tags_param;
    int64_t nb_id;
    int64_t words;
    int64_t pinned;
    Note template_note;
    Note *note;
    JournalEntry entry;
    char row[NC_LINE_MAX];
    char tags[NC_LINE_MAX];
    if (lex_reject_unknown(params, ADD_KEYS, 5, err) != 0 ||
        ops_need(params, ADD_REQ, 3, err) != 0) {
        return -1;
    }
    nb_param = lex_find(params, "nb");
    title_param = lex_find(params, "title");
    tags_param = lex_find(params, "tags");
    if (lex_decode_int(nb_param->value, &nb_id, err) != 0 ||
        lex_decode_int(lex_find(params, "words")->value, &words, err) != 0 ||
        lex_int_param(params, "pinned", ADD_KEYS, 5, false, 0, &pinned, err) != 0) {
        return -1;
    }
    if (reg_find_notebook(reg, nb_id) == NULL) {
        strcpy(err, "NO_NB");
        return -1;
    }
    if (dom_check_title(title_param->value, err) != 0) {
        return -1;
    }
    memset(&template_note, 0, sizeof(template_note));
    if (dom_parse_tags(tags_param == NULL ? "-" : tags_param->value,
                       &template_note, err) != 0) {
        return -1;
    }
    if (dom_check_words(words, err) != 0 || dom_check_pinned(pinned, err) != 0) {
        return -1;
    }
    note = reg_add_note(reg, nb_id, title_param->value, &template_note, words,
                        pinned);
    if (note == NULL) {
        strcpy(err, "LIMIT");
        return -1;
    }
    reg_touch(reg);
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.kind, "add_note");
    entry.note = note->id;
    entry.seq = reg->rev;
    jrn_record(journal, &entry);
    dom_canonical_tags(note, tags, sizeof(tags));
    snprintf(row, sizeof(row),
             "OK NOTE %lld nb=%lld title=%s tags=%s words=%lld pinned=%lld rev=%lld",
             (long long)note->id, (long long)note->nb, note->title, tags,
             (long long)note->words, (long long)note->pinned,
             (long long)note->rev);
    out_push(out, row);
    return 0;
}

int ops_update(Registry *reg, Journal *journal, const Params *params,
               Output *out, char *err) {
    const Param *note_param = lex_find(params, "note");
    const Param *field;
    int64_t note_id;
    int64_t words = 0;
    int64_t pinned = 0;
    Note before;
    Note template_note;
    Note *note;
    JournalEntry entry;
    char row[NC_LINE_MAX];
    char detail[NC_LINE_MAX];
    if (lex_reject_unknown(params, UPD_KEYS, 5, err) != 0 ||
        note_param == NULL) {
        if (note_param == NULL) {
            strcpy(err, "ARGS");
        }
        return -1;
    }
    field = lex_find(params, "title");
    if (field == NULL && !lex_has(params, "tags") && !lex_has(params, "words") &&
        !lex_has(params, "pinned")) {
        strcpy(err, "ARGS");
        return -1;
    }
    if (lex_decode_int(note_param->value, &note_id, err) != 0) {
        return -1;
    }
    if (lex_has(params, "words") &&
        lex_decode_int(lex_find(params, "words")->value, &words, err) != 0) {
        return -1;
    }
    if (lex_has(params, "pinned") &&
        lex_int_param(params, "pinned", UPD_KEYS, 5, false, 0, &pinned, err) != 0) {
        return -1;
    }
    note = reg_find_note(reg, note_id);
    if (note == NULL) {
        strcpy(err, "NO_NOTE");
        return -1;
    }
    if (field != NULL && dom_check_title(field->value, err) != 0) {
        return -1;
    }
    memset(&template_note, 0, sizeof(template_note));
    if (lex_has(params, "tags") &&
        dom_parse_tags(lex_find(params, "tags")->value, &template_note, err) != 0) {
        return -1;
    }
    if (lex_has(params, "words") && dom_check_words(words, err) != 0) {
        return -1;
    }
    if (lex_has(params, "pinned") && dom_check_pinned(pinned, err) != 0) {
        return -1;
    }
    dom_copy_note(&before, note);
    if (field != NULL) {
        snprintf(note->title, sizeof(note->title), "%s", field->value);
    }
    if (lex_has(params, "tags")) {
        int i;
        note->tag_count = template_note.tag_count;
        for (i = 0; i < template_note.tag_count; i++) {
            snprintf(note->tags[i], NC_TAG_MAX, "%s", template_note.tags[i]);
        }
    }
    if (lex_has(params, "words")) {
        note->words = words;
    }
    if (lex_has(params, "pinned")) {
        note->pinned = pinned;
    }
    note->rev += 1;
    reg_touch(reg);
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.kind, "upd_note");
    entry.seq = reg->rev;
    dom_copy_note(&entry.before, &before);
    jrn_record(journal, &entry);
    dom_note_detail(note, detail, sizeof(detail));
    snprintf(row, sizeof(row), "OK UPD %lld rev=%lld %s", (long long)note->id,
             (long long)note->rev, detail);
    out_push(out, row);
    return 0;
}

int ops_remove(Registry *reg, Journal *journal, const Params *params,
               Output *out, char *err) {
    Note snapshot;
    Note *note;
    int64_t note_id;
    JournalEntry entry;
    char row[NC_LINE_MAX];
    if (lex_reject_unknown(params, RM_KEYS, 1, err) != 0 ||
        ops_need(params, RM_KEYS, 1, err) != 0) {
        return -1;
    }
    if (lex_decode_int(lex_find(params, "note")->value, &note_id, err) != 0) {
        return -1;
    }
    note = reg_find_note(reg, note_id);
    if (note == NULL) {
        strcpy(err, "NO_NOTE");
        return -1;
    }
    dom_copy_note(&snapshot, note);
    reg_delete_note(reg, note_id);
    reg_touch(reg);
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.kind, "rm_note");
    entry.note = snapshot.id;
    entry.seq = reg->rev;
    dom_copy_note(&entry.before, &snapshot);
    jrn_record(journal, &entry);
    snprintf(row, sizeof(row), "OK RM %lld nb=%lld", (long long)snapshot.id,
             (long long)snapshot.nb);
    out_push(out, row);
    return 0;
}

int ops_rollback(Registry *reg, Journal *journal, const Params *params,
                 Output *out, char *err) {
    int64_t steps;
    int64_t done;
    char row[NC_LINE_MAX];
    if (lex_reject_unknown(params, RB_KEYS, 1, err) != 0 ||
        ops_need(params, RB_KEYS, 1, err) != 0) {
        return -1;
    }
    if (lex_decode_int(lex_find(params, "steps")->value, &steps, err) != 0) {
        return -1;
    }
    done = jrn_undo(reg, journal, steps, err);
    if (done < 0) {
        return -1;
    }
    reg_touch(reg);
    snprintf(row, sizeof(row), "OK RB %lld rev=%lld", (long long)done,
             (long long)reg->rev);
    out_push(out, row);
    return 0;
}

void out_push(Output *out, const char *line) {
    if (out->count >= NC_ROWS_MAX) {
        return;
    }
    snprintf(out->rows[out->count], NC_LINE_MAX, "%s", line);
    out->count++;
}
