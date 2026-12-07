#include "common.h"

static const char *REGISTER_KEYS[] = {
    "id", "title", "artist", "genre", "mood", "bpm", "duration", "energy", "rating"
};
static const char *EDITABLE[] = {
    "title", "artist", "genre", "mood", "bpm", "duration", "energy", "rating"
};
static const char *ID_KEY[] = {"id"};
static const char *STEPS_KEY[] = {"steps"};

StatusCode ops_register(OperationEngine *engine, const LexLine *line, char *out, size_t capacity) {
    Song song;
    StatusCode status;
    memset(&song, 0, sizeof(song));
    status = lex_enforce(line, REGISTER_KEYS, 9, REGISTER_KEYS, 9);
    if (status != ST_OK) return status;
    status = lex_text(line, "id", true, song.id, sizeof(song.id));
    if (status == ST_OK) status = lex_text(line, "title", true, song.title, sizeof(song.title));
    if (status == ST_OK) status = lex_text(line, "artist", true, song.artist, sizeof(song.artist));
    if (status == ST_OK) status = lex_text(line, "genre", true, song.genre, sizeof(song.genre));
    if (status == ST_OK) status = lex_text(line, "mood", true, song.mood, sizeof(song.mood));
    if (status == ST_OK) status = lex_int(line, "bpm", 40, 200, true, &song.bpm);
    if (status == ST_OK) status = lex_int(line, "duration", 10, 600, true, &song.duration);
    if (status == ST_OK) status = lex_int(line, "energy", 0, 100, true, &song.energy);
    if (status == ST_OK) status = lex_int(line, "rating", 0, 100, true, &song.rating);
    if (status != ST_OK) return status;
    if (reg_find(engine->registry, song.id) != NULL) return ST_DUPLICATE;
    status = dom_checked(&song);
    if (status != ST_OK) return status;
    reg_put(engine->registry, &song);
    jrn_record(engine->journal, "REGISTER", song.id, NULL);
    snprintf(out, capacity, "OK REGISTER id=%s", song.id);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const LexLine *line, char *out, size_t capacity) {
    const char *ALLOWED[] = {
        "id", "title", "artist", "genre", "mood", "bpm", "duration", "energy", "rating"
    };
    char id[SONG_ID_CAP];
    char text[LEX_VALUE_CAP];
    Song edited;
    Song *found;
    StatusCode status;
    int index;
    int count = 0;
    if (!lex_has(line, "id") || line->count < 2) return ST_SYNTAX;
    status = lex_enforce(line, ALLOWED, 9, NULL, 0);
    if (status != ST_OK) return status;
    status = lex_text(line, "id", true, id, sizeof(id));
    if (status != ST_OK) return status;
    found = reg_find(engine->registry, id);
    if (found == NULL) return ST_NOT_FOUND;
    edited = *found;
    for (index = 0; index < 8; ++index) {
        const char *field = EDITABLE[index];
        int64_t number;
        if (!lex_has(line, field)) continue;
        if (index < 4) {
            status = lex_text(line, field, true, text, sizeof(text));
            if (status == ST_OK) status = dom_apply_text(&edited, field, text);
        } else if (strcmp(field, "bpm") == 0) {
            status = lex_int(line, field, 40, 200, true, &number);
            if (status == ST_OK) status = dom_apply_int(&edited, field, number);
        } else if (strcmp(field, "duration") == 0) {
            status = lex_int(line, field, 10, 600, true, &number);
            if (status == ST_OK) status = dom_apply_int(&edited, field, number);
        } else {
            status = lex_int(line, field, 0, 100, true, &number);
            if (status == ST_OK) status = dom_apply_int(&edited, field, number);
        }
        if (status != ST_OK) return status;
        count += 1;
    }
    jrn_record(engine->journal, "UPDATE", id, found);
    reg_put(engine->registry, &edited);
    snprintf(out, capacity, "OK UPDATE id=%s fields=%d", id, count);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const LexLine *line, char *out, size_t capacity) {
    char id[SONG_ID_CAP];
    Song removed;
    StatusCode status = lex_enforce(line, ID_KEY, 1, ID_KEY, 1);
    if (status != ST_OK) return status;
    status = lex_text(line, "id", true, id, sizeof(id));
    if (status != ST_OK) return status;
    if (!reg_remove(engine->registry, id, &removed)) return ST_NOT_FOUND;
    jrn_record(engine->journal, "REMOVE", id, &removed);
    snprintf(out, capacity, "OK REMOVE id=%s", id);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const LexLine *line, char *out, size_t capacity) {
    int64_t steps;
    StatusCode status = lex_enforce(line, STEPS_KEY, 1, STEPS_KEY, 1);
    if (status != ST_OK) return status;
    status = lex_int(line, "steps", 1, 1000, true, &steps);
    if (status != ST_OK) return status;
    status = jrn_replay(engine->journal, engine->registry, (int)steps);
    if (status != ST_OK) return status;
    snprintf(out, capacity, "ROLLBACK reverted=%" PRId64 " remaining=%d",
             steps, jrn_remaining(engine->journal));
    return ST_OK;
}
