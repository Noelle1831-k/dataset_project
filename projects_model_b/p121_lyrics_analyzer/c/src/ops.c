#include "common.h"

void ops_register(Engine *engine, const char *rest, Result *out) {
    PairBag bag;
    const char *error;
    const char *sid;
    const char *title;
    const char *genre_text;
    const char *bpm_text;
    char genre[MAX_GENRE];
    int64_t bpm = 0;
    Song temp;

    error = lex_split_pairs(rest, &bag);
    if (error != NULL) {
        res_add(out, "ERR %s", error);
        return;
    }
    sid = lex_pair_get(&bag, "id");
    title = lex_pair_get(&bag, "title");
    genre_text = lex_pair_get(&bag, "genre");
    bpm_text = lex_pair_get(&bag, "bpm");
    if (sid == NULL || title == NULL || genre_text == NULL || bpm_text == NULL) {
        res_add(out, "ERR MISSING_ARG");
        return;
    }
    if (!dom_valid_id(sid)) {
        res_add(out, "ERR BAD_ID");
        return;
    }
    if (!dom_valid_title(title)) {
        res_add(out, "ERR BAD_TITLE");
        return;
    }
    lex_trim_copy(genre, sizeof genre, genre_text);
    lex_lower(genre);
    if (!dom_valid_genre(genre)) {
        res_add(out, "ERR BAD_GENRE");
        return;
    }
    if (lex_parse_int(bpm_text, &bpm) != ST_OK || !dom_valid_bpm(bpm)) {
        res_add(out, "ERR BAD_BPM");
        return;
    }
    if (reg_find(engine->repo, sid) != NULL) {
        res_add(out, "ERR DUP_ID");
        return;
    }
    jrn_record(engine->journal, engine->repo);
    dom_song_init(&temp, sid, title, genre, bpm);
    if (!reg_add(engine->repo, &temp)) {
        dom_song_free(&temp);
        res_add(out, "ERR DUP_ID");
        return;
    }
    dom_song_free(&temp);
    res_add(out, "OK REGISTERED %s", sid);
}

void ops_line(Engine *engine, const char *rest, Result *out) {
    char key[32];
    char value[MAX_TEXT];
    char remainder[MAX_TEXT];
    char tokens[MAX_TOKENS][MAX_WORD];
    const char *error;
    int count;
    int64_t letters = 0;
    Song *song;

    error = lex_take_pair(rest, key, sizeof key, value, sizeof value,
                          remainder, sizeof remainder);
    if (error != NULL) {
        res_add(out, "ERR %s", error);
        return;
    }
    if (strcmp(key, "id") != 0) {
        res_add(out, "ERR BAD_ARG");
        return;
    }
    if (strncmp(remainder, "text=", 5) != 0) {
        res_add(out, "ERR MISSING_ARG");
        return;
    }
    count = lex_tokenize(remainder + 5, tokens, MAX_TOKENS, &letters);
    if (count <= 0) {
        res_add(out, "ERR BAD_TEXT");
        return;
    }
    song = reg_find(engine->repo, value);
    if (song == NULL) {
        res_add(out, "ERR NOT_FOUND");
        return;
    }
    jrn_record(engine->journal, engine->repo);
    dom_append_line(song, tokens, count, letters);
    res_add(out, "OK LINE %s lines=%" PRId64 " words=%" PRId64,
            song->id, song->lines, song->words);
}

void ops_update(Engine *engine, const char *rest, Result *out) {
    PairBag bag;
    const char *error;
    const char *sid;
    const char *field_text;
    const char *value;
    char field[32];
    char genre[MAX_GENRE];
    char status[MAX_STATUS];
    int64_t bpm = 0;
    Song *song;

    error = lex_split_pairs(rest, &bag);
    if (error != NULL) {
        res_add(out, "ERR %s", error);
        return;
    }
    sid = lex_pair_get(&bag, "id");
    field_text = lex_pair_get(&bag, "field");
    value = lex_pair_get(&bag, "value");
    if (sid == NULL || field_text == NULL || value == NULL) {
        res_add(out, "ERR MISSING_ARG");
        return;
    }
    lex_trim_copy(field, sizeof field, field_text);
    lex_lower(field);
    if (strcmp(field, "title") != 0 && strcmp(field, "genre") != 0 &&
        strcmp(field, "bpm") != 0 && strcmp(field, "status") != 0) {
        res_add(out, "ERR BAD_FIELD");
        return;
    }
    if (strcmp(field, "title") == 0 && !dom_valid_title(value)) {
        res_add(out, "ERR BAD_TITLE");
        return;
    }
    lex_trim_copy(genre, sizeof genre, value);
    lex_lower(genre);
    if (strcmp(field, "genre") == 0 && !dom_valid_genre(genre)) {
        res_add(out, "ERR BAD_GENRE");
        return;
    }
    lex_trim_copy(status, sizeof status, value);
    lex_upper(status);
    if (strcmp(field, "status") == 0 && !dom_valid_status(status)) {
        res_add(out, "ERR BAD_STATUS");
        return;
    }
    if (strcmp(field, "bpm") == 0 &&
        (lex_parse_int(value, &bpm) != ST_OK || !dom_valid_bpm(bpm))) {
        res_add(out, "ERR BAD_BPM");
        return;
    }
    song = reg_find(engine->repo, sid);
    if (song == NULL) {
        res_add(out, "ERR NOT_FOUND");
        return;
    }
    jrn_record(engine->journal, engine->repo);
    if (strcmp(field, "title") == 0) {
        lex_trim_copy(song->title, sizeof song->title, value);
        res_add(out, "OK UPDATED %s title=%s", sid, song->title);
    } else if (strcmp(field, "genre") == 0) {
        lex_trim_copy(song->genre, sizeof song->genre, genre);
        res_add(out, "OK UPDATED %s genre=%s", sid, song->genre);
    } else if (strcmp(field, "status") == 0) {
        lex_trim_copy(song->status, sizeof song->status, status);
        res_add(out, "OK UPDATED %s status=%s", sid, song->status);
    } else {
        song->bpm = (int)bpm;
        res_add(out, "OK UPDATED %s bpm=%" PRId64, sid, bpm);
    }
}

void ops_remove(Engine *engine, const char *rest, Result *out) {
    PairBag bag;
    const char *error;
    const char *sid;
    error = lex_split_pairs(rest, &bag);
    if (error != NULL) {
        res_add(out, "ERR %s", error);
        return;
    }
    sid = lex_pair_get(&bag, "id");
    if (sid == NULL) {
        res_add(out, "ERR MISSING_ARG");
        return;
    }
    if (reg_find(engine->repo, sid) == NULL) {
        res_add(out, "ERR NOT_FOUND");
        return;
    }
    jrn_record(engine->journal, engine->repo);
    reg_remove(engine->repo, sid);
    res_add(out, "OK REMOVED %s", sid);
}

void ops_report(Engine *engine, const char *rest, Result *out) {
    PairBag bag;
    const char *error;
    const char *sid;
    Song *song;
    char buffer[RESULT_LINE_LEN];
    error = lex_split_pairs(rest, &bag);
    if (error != NULL) {
        res_add(out, "ERR %s", error);
        return;
    }
    sid = lex_pair_get(&bag, "id");
    if (sid == NULL) {
        res_add(out, "ERR MISSING_ARG");
        return;
    }
    song = reg_find(engine->repo, sid);
    if (song == NULL) {
        res_add(out, "ERR NOT_FOUND");
        return;
    }
    met_render_report(song, buffer, sizeof buffer);
    res_add(out, "%s", buffer);
}

void ops_rollback(Engine *engine, const char *rest, Result *out) {
    PairBag bag;
    const char *error;
    const char *steps_text;
    int64_t steps = 0;
    Registry *state = NULL;

    error = lex_split_pairs(rest, &bag);
    if (error != NULL) {
        res_add(out, "ERR %s", error);
        return;
    }
    steps_text = lex_pair_get(&bag, "steps");
    if (steps_text == NULL) {
        res_add(out, "ERR MISSING_ARG");
        return;
    }
    if (lex_parse_int(steps_text, &steps) != ST_OK) {
        res_add(out, "ERR BAD_ARG");
        return;
    }
    if (steps < 0) {
        res_add(out, "ERR BAD_ARG");
        return;
    }
    if (steps > 0) {
        if (jrn_rollback(engine->journal, (size_t)steps, &state) != ST_OK) {
            res_add(out, "ERR ROLLBACK_RANGE");
            return;
        }
        reg_restore(engine->repo, state);
        reg_free(state);
    }
    res_add(out, "OK ROLLBACK steps=%" PRId64 " songs=%zu journal=%zu",
            steps, reg_count(engine->repo), jrn_depth(engine->journal));
}
