#include "common.h"

static const char *const REGISTER_KEYS[] = {"id", "tempo", "key", "instr", "harm", "loud"};
static const char *const UPDATE_KEYS[] = {"id", "tempo", "key", "instr", "harm", "loud"};
static const char *const REMOVE_KEYS[] = {"id"};
static const char *const ROLLBACK_KEYS[] = {"steps"};
static const char *const MUTABLE_KEYS[] = {"tempo", "key", "instr", "harm", "loud"};

#define COUNT_OF(array) ((int)(sizeof(array) / sizeof((array)[0])))

void ops_init(Engine *engine, Registry *registry, JournalLog *journal)
{
    engine->registry = registry;
    engine->journal = journal;
}

static void ops_register(Engine *engine, char tokens[][MAX_TOKEN], int count, Lines *lines)
{
    Args args;
    if (lex_pairs(tokens, count, &args) != ST_OK ||
        lex_reject_unknown(&args, REGISTER_KEYS, COUNT_OF(REGISTER_KEYS))) {
        lines_add(lines, "ERR SYNTAX");
        return;
    }
    const char *id = lex_find(&args, "id");
    if (id == NULL || !lex_valid_id(id)) {
        lines_add(lines, "ERR ARG");
        return;
    }
    int64_t tempo = 0;
    int64_t instr = 0;
    int64_t harm = 0;
    int64_t loud = 0;
    char key_buffer[MAX_TOKEN] = {0};
    if (lex_read_int(&args, "tempo", TEMPO_MIN, TEMPO_MAX, true, &tempo, NULL) != ST_OK ||
        lex_read_int(&args, "instr", BP_MIN, BP_MAX, true, &instr, NULL) != ST_OK ||
        lex_read_int(&args, "harm", BP_MIN, BP_MAX, true, &harm, NULL) != ST_OK ||
        lex_read_int(&args, "loud", BP_MIN, BP_MAX, true, &loud, NULL) != ST_OK ||
        lex_read_token(&args, "key", KEY_NAMES, 7, true, key_buffer, sizeof(key_buffer)) != ST_OK) {
        lines_add(lines, "ERR ARG");
        return;
    }
    Track track;
    StatusCode status = dom_build_track(id, tempo, key_buffer[0], instr, harm, loud, &track);
    if (status != ST_OK) {
        lines_add(lines, "%s", dom_error_code(status));
        return;
    }
    status = reg_add(engine->registry, &track);
    if (status == ST_DUP) {
        lines_add(lines, "ERR DUP");
        return;
    }
    if (status == ST_LIMIT) {
        lines_add(lines, "ERR LIMIT");
        return;
    }
    jrn_push(engine->journal, JRN_REGISTER, &track);
    Profile profile = dom_profile(&track);
    lines_add(lines, "OK REGISTER %s %s score=%" PRId64, id,
              dom_descriptor_name(profile.descriptor), profile.score);
}

static void ops_update(Engine *engine, char tokens[][MAX_TOKEN], int count, Lines *lines)
{
    Args args;
    if (lex_pairs(tokens, count, &args) != ST_OK ||
        lex_reject_unknown(&args, UPDATE_KEYS, COUNT_OF(UPDATE_KEYS))) {
        lines_add(lines, "ERR SYNTAX");
        return;
    }
    const char *id = lex_find(&args, "id");
    if (id == NULL || !lex_valid_id(id)) {
        lines_add(lines, "ERR ARG");
        return;
    }
    int present = 0;
    for (int i = 0; i < COUNT_OF(MUTABLE_KEYS); i += 1) {
        if (lex_find(&args, MUTABLE_KEYS[i]) != NULL) {
            present += 1;
        }
    }
    if (present == 0) {
        lines_add(lines, "ERR ARG");
        return;
    }
    int64_t tempo = 0;
    int64_t instr = 0;
    int64_t harm = 0;
    int64_t loud = 0;
    bool has_tempo = false;
    bool has_instr = false;
    bool has_harm = false;
    bool has_loud = false;
    bool has_key = false;
    char key_buffer[MAX_TOKEN] = {0};
    if (lex_read_int(&args, "tempo", TEMPO_MIN, TEMPO_MAX, false, &tempo, &has_tempo) != ST_OK ||
        lex_read_int(&args, "instr", BP_MIN, BP_MAX, false, &instr, &has_instr) != ST_OK ||
        lex_read_int(&args, "harm", BP_MIN, BP_MAX, false, &harm, &has_harm) != ST_OK ||
        lex_read_int(&args, "loud", BP_MIN, BP_MAX, false, &loud, &has_loud) != ST_OK ||
        lex_read_token(&args, "key", KEY_NAMES, 7, false, key_buffer, sizeof(key_buffer)) != ST_OK) {
        lines_add(lines, "ERR ARG");
        return;
    }
    has_key = lex_find(&args, "key") != NULL;
    const Track *track = reg_get(engine->registry, id);
    if (track == NULL) {
        lines_add(lines, "ERR NOT_FOUND");
        return;
    }
    int64_t next_tempo = has_tempo ? tempo : track->tempo;
    char next_key = has_key ? key_buffer[0] : track->key;
    int64_t next_instr = has_instr ? instr : track->instr;
    int64_t next_harm = has_harm ? harm : track->harm;
    int64_t next_loud = has_loud ? loud : track->loud;
    Track fresh;
    StatusCode status = dom_build_track(id, next_tempo, next_key, next_instr, next_harm,
                                        next_loud, &fresh);
    if (status != ST_OK) {
        lines_add(lines, "%s", dom_error_code(status));
        return;
    }
    jrn_push(engine->journal, JRN_UPDATE, track);
    reg_put(engine->registry, &fresh);
    Profile profile = dom_profile(&fresh);
    lines_add(lines, "OK UPDATE %s %s score=%" PRId64, id,
              dom_descriptor_name(profile.descriptor), profile.score);
}

static void ops_remove(Engine *engine, char tokens[][MAX_TOKEN], int count, Lines *lines)
{
    Args args;
    if (lex_pairs(tokens, count, &args) != ST_OK ||
        lex_reject_unknown(&args, REMOVE_KEYS, COUNT_OF(REMOVE_KEYS))) {
        lines_add(lines, "ERR SYNTAX");
        return;
    }
    const char *id = lex_find(&args, "id");
    if (id == NULL || !lex_valid_id(id)) {
        lines_add(lines, "ERR ARG");
        return;
    }
    const Track *track = reg_get(engine->registry, id);
    if (track == NULL) {
        lines_add(lines, "ERR NOT_FOUND");
        return;
    }
    jrn_push(engine->journal, JRN_REMOVE, track);
    reg_remove(engine->registry, id);
    lines_add(lines, "OK REMOVE %s", id);
}

static void ops_rollback(Engine *engine, char tokens[][MAX_TOKEN], int count, Lines *lines)
{
    Args args;
    if (lex_pairs(tokens, count, &args) != ST_OK ||
        lex_reject_unknown(&args, ROLLBACK_KEYS, COUNT_OF(ROLLBACK_KEYS))) {
        lines_add(lines, "ERR SYNTAX");
        return;
    }
    int64_t steps = 0;
    bool has_steps = false;
    if (lex_read_int(&args, "steps", 1, 64, false, &steps, &has_steps) != ST_OK) {
        lines_add(lines, "ERR ARG");
        return;
    }
    if (jrn_empty(engine->journal)) {
        lines_add(lines, "ERR EMPTY");
        return;
    }
    int64_t target = has_steps ? steps : 1;
    int64_t applied = 0;
    while (applied < target) {
        JournalEntry entry;
        if (!jrn_pop(engine->journal, &entry)) {
            break;
        }
        if (entry.kind == JRN_REGISTER) {
            reg_remove(engine->registry, entry.id);
        } else {
            reg_put(engine->registry, &entry.snapshot);
        }
        reg_note_rollback(engine->registry);
        applied += 1;
    }
    lines_add(lines, "OK ROLLBACK applied=%" PRId64 " remaining=%d", applied,
              jrn_size(engine->journal));
}

void ops_run(Engine *engine, const char *verb, char tokens[][MAX_TOKEN], int count,
             Lines *lines)
{
    if (strcmp(verb, "REGISTER") == 0) {
        ops_register(engine, tokens, count, lines);
    } else if (strcmp(verb, "UPDATE") == 0) {
        ops_update(engine, tokens, count, lines);
    } else if (strcmp(verb, "REMOVE") == 0) {
        ops_remove(engine, tokens, count, lines);
    } else if (strcmp(verb, "ROLLBACK") == 0) {
        ops_rollback(engine, tokens, count, lines);
    } else {
        lines_add(lines, "ERR SYNTAX");
    }
}
