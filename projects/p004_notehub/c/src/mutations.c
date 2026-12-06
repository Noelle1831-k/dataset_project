#include "app.h"

void outcome_init(Outcome *outcome) {
    memset(outcome, 0, sizeof(Outcome));
}

void outcome_fail(Outcome *outcome, const char *code) {
    outcome_init(outcome);
    snprintf(outcome->message, sizeof(outcome->message), "ERR %s", code);
}

static int fill_note(const char *ident, const char *title, const char *lang,
                     const char *topic, int score, int lines, Note *note) {
    int index = 0;
    int known = 0;
    if (strlen(ident) > 32 || !is_token(ident)) {
        return 0;
    }
    if (!is_token(title) || !is_token(topic)) {
        return 0;
    }
    while (index < LANGUAGE_COUNT) {
        if (strcmp(LANGS[index], lang) == 0) {
            known = 1;
            break;
        }
        index += 1;
    }
    if (!known) {
        return 0;
    }
    snprintf(note->id, sizeof(note->id), "%s", ident);
    snprintf(note->title, sizeof(note->title), "%s", title);
    snprintf(note->lang, sizeof(note->lang), "%s", lang);
    snprintf(note->topic, sizeof(note->topic), "%s", topic);
    note->score = score;
    note->lines = lines;
    return 1;
}

Outcome add_note(Store *store, char **parts, int count) {
    Outcome outcome;
    int score = 0;
    int lines = 0;
    Note note;
    const char *bad;
    if (count != 7) {
        outcome_fail(&outcome, "ARGS");
        return outcome;
    }
    if (!parse_integer(parts[5], 0, 100, &score) ||
        !parse_integer(parts[6], 1, MAX_LINES, &lines)) {
        outcome_fail(&outcome, "VALUE");
        return outcome;
    }
    if (!fill_note(parts[1], parts[2], parts[3], parts[4], score, lines,
                   &note)) {
        outcome_fail(&outcome, "VALUE");
        return outcome;
    }
    bad = store_add(store, &note);
    if (bad != NULL) {
        outcome_fail(&outcome, bad);
        return outcome;
    }
    outcome_init(&outcome);
    snprintf(outcome.message, sizeof(outcome.message), "OK ADD %s %d",
             note.id, store_count(store));
    outcome.has_record = 1;
    snprintf(outcome.record.kind, sizeof(outcome.record.kind), "ADD");
    snprintf(outcome.record.id, sizeof(outcome.record.id), "%s", note.id);
    return outcome;
}

Outcome update_note(Store *store, char **parts, int count) {
    Outcome outcome;
    Note *note;
    int score = 0;
    int lines = 0;
    int old_score;
    int old_lines;
    if (count != 4) {
        outcome_fail(&outcome, "ARGS");
        return outcome;
    }
    if (!parse_integer(parts[2], 0, 100, &score) ||
        !parse_integer(parts[3], 1, MAX_LINES, &lines) ||
        !is_token(parts[1])) {
        outcome_fail(&outcome, "VALUE");
        return outcome;
    }
    note = store_get(store, parts[1]);
    if (note == NULL) {
        outcome_fail(&outcome, "NOT_FOUND");
        return outcome;
    }
    old_score = note->score;
    old_lines = note->lines;
    note->score = score;
    note->lines = lines;
    outcome_init(&outcome);
    snprintf(outcome.message, sizeof(outcome.message), "OK UPDATE %s %d %d",
             parts[1], old_score, score);
    outcome.has_record = 1;
    snprintf(outcome.record.kind, sizeof(outcome.record.kind), "UPDATE");
    snprintf(outcome.record.id, sizeof(outcome.record.id), "%s", parts[1]);
    outcome.record.old_score = old_score;
    outcome.record.old_lines = old_lines;
    return outcome;
}

Outcome delete_note(Store *store, char **parts, int count) {
    Outcome outcome;
    Note removed;
    if (count != 2) {
        outcome_fail(&outcome, "ARGS");
        return outcome;
    }
    if (!is_token(parts[1])) {
        outcome_fail(&outcome, "VALUE");
        return outcome;
    }
    if (!store_remove(store, parts[1], &removed)) {
        outcome_fail(&outcome, "NOT_FOUND");
        return outcome;
    }
    outcome_init(&outcome);
    snprintf(outcome.message, sizeof(outcome.message), "OK DEL %s %d",
             parts[1], store_count(store));
    outcome.has_record = 1;
    snprintf(outcome.record.kind, sizeof(outcome.record.kind), "DEL");
    snprintf(outcome.record.id, sizeof(outcome.record.id), "%s", parts[1]);
    outcome.record.snapshot = removed;
    return outcome;
}

Outcome batch_update(Store *store, char **parts, int count) {
    Outcome outcome;
    char lang[8];
    int delta = 0;
    int index = 0;
    int changed = 0;
    int alloc_count;
    ChangePair *changes;
    if (count != 3) {
        outcome_fail(&outcome, "ARGS");
        return outcome;
    }
    if (!parse_lang(parts[1], 0, lang, sizeof(lang)) ||
        !parse_integer(parts[2], -100, 100, &delta)) {
        outcome_fail(&outcome, "VALUE");
        return outcome;
    }
    alloc_count = store->count > 0 ? store->count : 1;
    changes = (ChangePair *)malloc(sizeof(ChangePair) * (size_t)alloc_count);
    if (changes == NULL) {
        outcome_fail(&outcome, "CAPACITY");
        return outcome;
    }
    while (index < store->count) {
        Note *note = &store->items[index];
        if (strcmp(note->lang, lang) == 0) {
            int candidate = note->score + delta;
            if (candidate < 0) {
                candidate = 0;
            }
            if (candidate > 100) {
                candidate = 100;
            }
            if (candidate != note->score) {
                snprintf(changes[changed].id, sizeof(changes[changed].id),
                         "%s", note->id);
                changes[changed].old_score = note->score;
                changed += 1;
                note->score = candidate;
            }
        }
        index += 1;
    }
    outcome_init(&outcome);
    snprintf(outcome.message, sizeof(outcome.message), "OK BATCH %d %d",
             changed, store_count(store));
    outcome.has_record = 1;
    snprintf(outcome.record.kind, sizeof(outcome.record.kind), "BATCH");
    snprintf(outcome.record.id, sizeof(outcome.record.id), "*");
    outcome.record.changes = changes;
    outcome.record.change_count = changed;
    return outcome;
}
