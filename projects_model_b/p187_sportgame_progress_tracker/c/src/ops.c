#include "common.h"

void resp_init(Response *response) {
    memset(response, 0, sizeof(*response));
    response->ok = true;
}

bool resp_add(Response *response, const char *line) {
    if (response->line_count >= MAX_OUT_LINES) {
        return false;
    }
    snprintf(response->lines[response->line_count], LINE_CAP, "%s", line);
    response->line_count += 1;
    return true;
}

void resp_fail(Response *response, StatusCode status) {
    response->ok = false;
    snprintf(response->error, sizeof(response->error), "%s", st_text(status));
}

static StatusCode undo_entry(OperationEngine *engine, const JournalEntry *entry) {
    if (entry->kind == JRN_REGISTER) {
        reg_drop_athlete(engine->registry, entry->athlete_id);
        return ST_OK;
    }
    if (entry->kind == JRN_LOG) {
        reg_drop_game(engine->registry, entry->athlete_id, entry->game);
        return ST_OK;
    }
    if (entry->kind == JRN_UPDATE) {
        return reg_restore_values(engine->registry, entry->athlete_id, entry->game,
                                  entry->score, entry->minutes, entry->seq);
    }
    if (entry->kind == JRN_REMOVE) {
        Performance snapshot;
        StatusCode status = dom_make_performance(&snapshot, entry->game, entry->score,
                                                 entry->minutes, entry->seq);
        if (status != ST_OK) {
            return status;
        }
        return reg_restore_game(engine->registry, entry->athlete_id, &snapshot);
    }
    return ST_BAD_ARG;
}

StatusCode ops_register(OperationEngine *engine, const char *athlete_id,
                        const char *sport, Response *response) {
    StatusCode status = reg_register(engine->registry, athlete_id, sport);
    if (status != ST_OK) {
        return status;
    }
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_REGISTER;
    snprintf(entry.athlete_id, sizeof(entry.athlete_id), "%s", athlete_id);
    status = jrn_record(engine->journal, &entry);
    if (status != ST_OK) {
        return status;
    }
    char line[LINE_CAP];
    snprintf(line, sizeof(line), "OK REGISTER athlete=%s sport=%s", athlete_id, sport);
    resp_add(response, line);
    return ST_OK;
}

StatusCode ops_log(OperationEngine *engine, const char *athlete_id, const char *game,
                   int64_t score, int64_t minutes, Response *response) {
    Performance record;
    StatusCode status = reg_log(engine->registry, athlete_id, game, score, minutes, &record);
    if (status != ST_OK) {
        return status;
    }
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_LOG;
    snprintf(entry.athlete_id, sizeof(entry.athlete_id), "%s", athlete_id);
    snprintf(entry.game, sizeof(entry.game), "%s", game);
    entry.score = score;
    entry.minutes = minutes;
    entry.seq = record.seq;
    status = jrn_record(engine->journal, &entry);
    if (status != ST_OK) {
        return status;
    }
    char line[LINE_CAP];
    snprintf(line, sizeof(line), "OK LOG athlete=%s game=%s score=%" PRId64 " minutes=%" PRId64,
             athlete_id, game, score, minutes);
    resp_add(response, line);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const char *athlete_id, const char *game,
                      int64_t score, int64_t minutes, Response *response) {
    Performance record;
    int64_t old_score = 0;
    int64_t old_minutes = 0;
    StatusCode status = reg_update(engine->registry, athlete_id, game, score, minutes,
                                   &record, &old_score, &old_minutes);
    if (status != ST_OK) {
        return status;
    }
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_UPDATE;
    snprintf(entry.athlete_id, sizeof(entry.athlete_id), "%s", athlete_id);
    snprintf(entry.game, sizeof(entry.game), "%s", game);
    entry.score = old_score;
    entry.minutes = old_minutes;
    entry.seq = record.seq;
    status = jrn_record(engine->journal, &entry);
    if (status != ST_OK) {
        return status;
    }
    char line[LINE_CAP];
    snprintf(line, sizeof(line),
             "OK UPDATE athlete=%s game=%s score=%" PRId64 " minutes=%" PRId64
             " prev_score=%" PRId64 " prev_minutes=%" PRId64,
             athlete_id, game, score, minutes, old_score, old_minutes);
    resp_add(response, line);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const char *athlete_id, const char *game,
                      Response *response) {
    Performance record;
    StatusCode status = reg_remove(engine->registry, athlete_id, game, &record);
    if (status != ST_OK) {
        return status;
    }
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_REMOVE;
    snprintf(entry.athlete_id, sizeof(entry.athlete_id), "%s", athlete_id);
    snprintf(entry.game, sizeof(entry.game), "%s", game);
    entry.score = record.score;
    entry.minutes = record.minutes;
    entry.seq = record.seq;
    status = jrn_record(engine->journal, &entry);
    if (status != ST_OK) {
        return status;
    }
    char line[LINE_CAP];
    snprintf(line, sizeof(line),
             "OK REMOVE athlete=%s game=%s score=%" PRId64 " minutes=%" PRId64,
             athlete_id, game, record.score, record.minutes);
    resp_add(response, line);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, int64_t steps, Response *response) {
    if (steps < 1 || steps > 100) {
        return ST_BAD_ARG;
    }
    if (jrn_depth(engine->journal) < steps) {
        return ST_EMPTY;
    }
    for (int64_t index = 0; index < steps; ++index) {
        JournalEntry entry;
        if (!jrn_pop(engine->journal, &entry)) {
            return ST_EMPTY;
        }
        StatusCode status = undo_entry(engine, &entry);
        if (status != ST_OK) {
            return status;
        }
    }
    char line[LINE_CAP];
    snprintf(line, sizeof(line), "OK ROLLBACK steps=%" PRId64 " applied=%" PRId64,
             steps, steps);
    resp_add(response, line);
    return ST_OK;
}
