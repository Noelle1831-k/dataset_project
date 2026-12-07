#include "common.h"

static void ops_error(Reply *reply, const char *code)
{
    char text[32];
    snprintf(text, sizeof(text), "ERR %s", code);
    rpl_add(reply, text);
}

StatusCode ops_initialize(Registry *registry, Journal *journal, int64_t *sequence,
                          LexLine *line, Reply *reply)
{
    static const char *const allowed[] = {"seed", "players", "dice", "sides"};
    DomConfig config;
    char error[8];
    char text[REPLY_LINE_CAP];

    if (!lex_check_keys(line, allowed, 4, error)) {
        ops_error(reply, error);
        return ST_BAD_ARG;
    }
    dom_defaults(&config);
    for (int i = 0; i < line->count; i++) {
        int64_t value = 0;
        if (!lex_decode_int(line->values[i], &value)) {
            ops_error(reply, "ARG");
            return ST_BAD_ARG;
        }
        dom_assign(&config, line->keys[i], value);
    }
    if (!dom_validate(&config)) {
        ops_error(reply, "RANGE");
        return ST_RANGE;
    }
    if (!reg_reset(registry, &config)) {
        ops_error(reply, "STATE");
        return ST_STATE;
    }
    jrn_clear(journal);
    *sequence = 0;
    snprintf(text, sizeof(text), "OK INIT seed=%" PRId64 " players=%" PRId64
             " dice=%" PRId64 " sides=%" PRId64,
             config.seed, config.players, config.dice, config.sides);
    rpl_add(reply, text);
    return ST_OK;
}

StatusCode ops_roll(Registry *registry, Journal *journal, int64_t *sequence, Reply *reply)
{
    int values[DICE_MAX];
    int value_count = 0;
    int64_t after = 0;
    DomRoll record;
    char dice[64];
    char text[REPLY_LINE_CAP];
    size_t used = 0;

    if (!registry->ready) {
        ops_error(reply, "STATE");
        return ST_STATE;
    }
    int64_t before = registry->seed;
    dom_roll_values(before, (int)registry->config.dice, (int)registry->config.sides,
                    values, &value_count, &after);
    (*sequence)++;
    int player = dom_player_id(*sequence, (int)registry->config.players);
    dom_build_roll(&record, *sequence, player, (int)registry->config.players,
                   values, value_count, after);
    record.seed_before = before;
    if (!reg_add_roll(registry, &record) || !jrn_record(journal, &record)) {
        ops_error(reply, "STATE");
        return ST_STATE;
    }
    dice[0] = '\0';
    for (int i = 0; i < value_count; i++) {
        int written = snprintf(dice + used, sizeof(dice) - used, "%s%d",
                               i == 0 ? "" : ",", values[i]);
        used += (size_t)written;
    }
    snprintf(text, sizeof(text), "OK ROLL seq=%" PRId64 " player=%d round=%" PRId64
             " dice=%s total=%" PRId64,
             record.seq, record.player, record.round, dice, record.total);
    rpl_add(reply, text);
    return ST_OK;
}

StatusCode ops_undo(Registry *registry, Journal *journal, int64_t *sequence, Reply *reply)
{
    DomRoll checkpoint;
    DomRoll actual;
    char text[REPLY_LINE_CAP];

    if (!jrn_undo(journal, &checkpoint) || !reg_undo_roll(registry, &actual)) {
        ops_error(reply, "EMPTY");
        return ST_EMPTY;
    }
    (*sequence)--;
    snprintf(text, sizeof(text), "OK UNDO seq=%" PRId64 " restored_seed=%" PRId64,
             actual.seq, registry->seed);
    rpl_add(reply, text);
    return ST_OK;
}

StatusCode ops_state(const Registry *registry, Reply *reply)
{
    char scores[LEX_VALUE_CAP];
    char text[REPLY_LINE_CAP];

    if (!registry->ready) {
        ops_error(reply, "STATE");
        return ST_STATE;
    }
    reg_score_text(registry, scores);
    snprintf(text, sizeof(text), "OK STATE seed=%" PRId64 " players=%" PRId64
             " dice=%" PRId64 " sides=%" PRId64 " rolls=%zu player=%d round=%" PRId64
             " scores=%s",
             registry->seed, registry->config.players, registry->config.dice,
             registry->config.sides, registry->count, reg_next_player(registry),
             reg_next_round(registry), scores);
    rpl_add(reply, text);
    return ST_OK;
}
