#include "common.h"

static bool ops_push_snapshot(OpsContext *context) {
    Snapshot snapshot;
    if (!reg_snapshot(context->registry, &snapshot)) {
        return false;
    }
    if (!jrn_push(context->journal, snapshot)) {
        free(snapshot.tracks);
        return false;
    }
    return true;
}

StatusCode ops_register(OpsContext *context, const Args *args) {
    int64_t tempo = 0;
    int64_t bars = 0;
    int64_t level = 0;
    if (!lex_to_int(args_get(args, "tempo"), FMJ_TEMPO_MIN, FMJ_TEMPO_MAX, &tempo)) {
        return ST_BAD_ARG;
    }
    if (!lex_to_int(args_get(args, "bars"), FMJ_BARS_MIN, FMJ_BARS_MAX, &bars)) {
        return ST_BAD_ARG;
    }
    if (!lex_to_int(args_get(args, "level"), FMJ_LEVEL_MIN, FMJ_LEVEL_MAX, &level)) {
        return ST_BAD_ARG;
    }
    Track track;
    memset(&track, 0, sizeof(track));
    const StatusCode built = dom_build_track(args_get(args, "id"), args_get(args, "member"),
                                             args_get(args, "instrument"), tempo, bars, level,
                                             &track);
    if (built != ST_OK) {
        return built;
    }
    if (reg_has(context->registry, track.id)) {
        return ST_DUPLICATE;
    }
    if (!ops_push_snapshot(context)) {
        return ST_BAD_ARG;
    }
    if (!reg_insert(context->registry, &track)) {
        return ST_BAD_ARG;
    }
    printf("OK REGISTER %s score=%" PRId64 "\n", track.id, dom_track_score(&track));
    return ST_OK;
}

StatusCode ops_update(OpsContext *context, const Args *args) {
    char field[FMJ_TOKEN_MAX];
    lex_lower_copy(args_get(args, "field"), field, sizeof(field));
    int64_t low = 0;
    int64_t high = 0;
    if (strcmp(field, "tempo") == 0) {
        low = FMJ_TEMPO_MIN;
        high = FMJ_TEMPO_MAX;
    } else if (strcmp(field, "bars") == 0) {
        low = FMJ_BARS_MIN;
        high = FMJ_BARS_MAX;
    } else if (strcmp(field, "level") == 0) {
        low = FMJ_LEVEL_MIN;
        high = FMJ_LEVEL_MAX;
    } else {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    if (!lex_to_int(args_get(args, "value"), low, high, &value)) {
        return ST_BAD_ARG;
    }
    Track *track = reg_find_mut(context->registry, args_get(args, "id"));
    if (track == NULL) {
        return ST_NOT_FOUND;
    }
    if (!ops_push_snapshot(context)) {
        return ST_BAD_ARG;
    }
    if (strcmp(field, "tempo") == 0) {
        track->tempo = value;
    } else if (strcmp(field, "bars") == 0) {
        track->bars = value;
    } else {
        track->level = value;
    }
    printf("OK UPDATE %s score=%" PRId64 "\n", track->id, dom_track_score(track));
    return ST_OK;
}

StatusCode ops_remove(OpsContext *context, const Args *args) {
    const Track *track = reg_find(context->registry, args_get(args, "id"));
    if (track == NULL) {
        return ST_NOT_FOUND;
    }
    char id[FMJ_NAME_MAX + 1];
    strcpy(id, track->id);
    if (!ops_push_snapshot(context)) {
        return ST_BAD_ARG;
    }
    reg_remove(context->registry, id);
    printf("OK REMOVE %s\n", id);
    return ST_OK;
}

StatusCode ops_rollback(OpsContext *context, const Args *args) {
    int64_t steps = 0;
    if (!lex_to_int(args_get(args, "n"), 1, FMJ_ABS_MAX, &steps)) {
        return ST_BAD_ARG;
    }
    if (steps > (int64_t)jrn_depth(context->journal)) {
        return ST_NO_HISTORY;
    }
    Snapshot state;
    if (!jrn_rewind(context->journal, (int)steps, &state)) {
        return ST_NO_HISTORY;
    }
    reg_restore(context->registry, &state);
    free(state.tracks);
    printf("OK ROLLBACK n=%" PRId64 " depth=%d\n", steps, jrn_depth(context->journal));
    return ST_OK;
}
