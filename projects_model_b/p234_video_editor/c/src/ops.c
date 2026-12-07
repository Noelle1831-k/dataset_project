#include "common.h"

static const char *IMPORT_KEYS[] = {"id", "kind", "dur"};
static const char *IMPORT_REQ[] = {"id", "kind", "dur"};
static const char *PLACE_KEYS[] = {"asset", "at", "in", "out", "track"};
static const char *PLACE_REQ[] = {"asset", "at", "in", "out"};
static const char *MODIFY_KEYS[] = {"id", "at", "in", "out", "track",
                                    "effect", "strength", "gain"};
static const char *MODIFY_REQ[] = {"id"};
static const char *ONE_ID[] = {"id"};
static const char *ROLLBACK_KEYS[] = {"version"};
static const char *ROLLBACK_REQ[] = {"version"};

static StatusCode ops_gate(Engine *engine) {
    return jrn_can_record(&engine->journal) ? ST_OK : ST_FULL;
}

StatusCode ops_import(Engine *engine, char tokens[][TOKEN_MAX], int ntok) {
    StatusCode status = lex_validate_kv(tokens, ntok, IMPORT_KEYS, 3,
                                        IMPORT_REQ, 3);
    if (status != ST_OK) {
        return status;
    }
    char raw_id[TOKEN_MAX];
    char id[ID_MAX];
    char kind[KIND_MAX];
    status = lex_get_text(tokens, ntok, "id", raw_id, sizeof(raw_id));
    if (status == ST_OK) status = lex_require_id(raw_id, id, sizeof(id));
    if (status == ST_OK) status = lex_get_text(tokens, ntok, "kind", kind, sizeof(kind));
    int64_t duration = 0;
    if (status == ST_OK) {
        status = lex_int_key(tokens, ntok, "dur", true, 0,
                             INT64_MIN, INT64_MAX, &duration);
    }
    Asset asset;
    if (status == ST_OK) status = dom_make_asset(&asset, id, kind, duration);
    if (status == ST_OK) status = ops_gate(engine);
    if (status == ST_OK) status = reg_add_asset(&engine->registry, &asset);
    if (status == ST_OK) status = jrn_record(&engine->journal, &engine->registry);
    if (status == ST_OK) {
        printf("OK IMPORT id=%s assets=%d\n", id, engine->registry.asset_count);
    }
    return status;
}

StatusCode ops_place(Engine *engine, char tokens[][TOKEN_MAX], int ntok) {
    StatusCode status = lex_validate_kv(tokens, ntok, PLACE_KEYS, 5, PLACE_REQ, 4);
    if (status != ST_OK) return status;
    char raw_id[TOKEN_MAX];
    char asset_id[ID_MAX];
    status = lex_get_text(tokens, ntok, "asset", raw_id, sizeof(raw_id));
    if (status == ST_OK) status = lex_require_id(raw_id, asset_id, sizeof(asset_id));
    Asset *asset = status == ST_OK ? reg_get_asset(&engine->registry, asset_id) : NULL;
    if (status == ST_OK && asset == NULL) status = ST_NOT_FOUND;
    char track[TRACK_MAX];
    if (status == ST_OK && lex_has(tokens, ntok, "track")) {
        status = lex_get_text(tokens, ntok, "track", track, sizeof(track));
    } else if (status == ST_OK) {
        status = dom_default_track(asset->kind, track, sizeof(track));
    }
    if (status == ST_OK && !dom_track_ok(asset->kind, track)) status = ST_STATE;
    int64_t start = 0;
    int64_t in_ms = 0;
    int64_t out_ms = 0;
    if (status == ST_OK) {
        status = lex_int_key(tokens, ntok, "at", true, 0,
                             INT64_MIN, INT64_MAX, &start);
    }
    if (status == ST_OK) {
        status = lex_int_key(tokens, ntok, "in", true, 0,
                             INT64_MIN, INT64_MAX, &in_ms);
    }
    if (status == ST_OK) {
        status = lex_int_key(tokens, ntok, "out", true, 0,
                             INT64_MIN, INT64_MAX, &out_ms);
    }
    if (status == ST_OK) status = ops_gate(engine);
    Clip *clip = NULL;
    if (status == ST_OK) {
        status = reg_add_clip(&engine->registry, asset, track, start, in_ms,
                              out_ms, "none", 0, 0, &clip);
    }
    if (status == ST_OK) status = jrn_record(&engine->journal, &engine->registry);
    if (status == ST_OK) {
        printf("OK PLACE id=%s dur=%" PRId64 " clips=%d\n", clip->id,
               clip_duration(clip), engine->registry.clip_count);
    }
    return status;
}

static bool ops_modify_has_field(char tokens[][TOKEN_MAX], int ntok) {
    for (int i = 0; i < ntok; i++) {
        const char *equals = strchr(tokens[i], '=');
        if (equals == NULL) continue;
        size_t len = (size_t)(equals - tokens[i]);
        for (int f = 0; f < 7; f++) {
            if (strlen(MODIFY_KEYS[f + 1]) == len &&
                strncmp(tokens[i], MODIFY_KEYS[f + 1], len) == 0) {
                return true;
            }
        }
    }
    return false;
}

static StatusCode ops_read_strength(char tokens[][TOKEN_MAX], int ntok,
                                    int64_t *strength) {
    StatusCode status = lex_int_key(tokens, ntok, "strength", true, 0, 0, 100,
                                    strength);
    if (status != ST_OK) return status;
    return ST_OK;
}

StatusCode ops_modify(Engine *engine, char tokens[][TOKEN_MAX], int ntok) {
    StatusCode status = lex_validate_kv(tokens, ntok, MODIFY_KEYS, 8,
                                        MODIFY_REQ, 1);
    if (status != ST_OK) return status;
    if (!ops_modify_has_field(tokens, ntok)) return ST_BAD_ARG;
    char raw_id[TOKEN_MAX];
    char id[ID_MAX];
    status = lex_get_text(tokens, ntok, "id", raw_id, sizeof(raw_id));
    if (status == ST_OK) status = lex_require_id(raw_id, id, sizeof(id));
    Clip *clip = status == ST_OK ? reg_get_clip(&engine->registry, id) : NULL;
    if (status == ST_OK && clip == NULL) status = ST_NOT_FOUND;
    if (status != ST_OK) return status;
    const Asset *asset = reg_get_asset(&engine->registry, clip->asset);
    if (asset == NULL) return ST_NOT_FOUND;
    Clip candidate = *clip;
    if (lex_has(tokens, ntok, "at")) {
        status = lex_int_key(tokens, ntok, "at", true, 0,
                             INT64_MIN, INT64_MAX, &candidate.start);
    }
    if (status == ST_OK && lex_has(tokens, ntok, "in")) {
        status = lex_int_key(tokens, ntok, "in", true, 0,
                             INT64_MIN, INT64_MAX, &candidate.in_ms);
    }
    if (status == ST_OK && lex_has(tokens, ntok, "out")) {
        status = lex_int_key(tokens, ntok, "out", true, 0,
                             INT64_MIN, INT64_MAX, &candidate.out_ms);
    }
    if (status == ST_OK && lex_has(tokens, ntok, "track")) {
        status = lex_get_text(tokens, ntok, "track", candidate.track,
                              sizeof(candidate.track));
    }
    if (status == ST_OK && !dom_track_ok(asset->kind, candidate.track)) {
        status = ST_STATE;
    }
    int64_t strength_number = clip->strength;
    if (status == ST_OK && lex_has(tokens, ntok, "effect")) {
        status = lex_get_text(tokens, ntok, "effect", candidate.effect,
                              sizeof(candidate.effect));
        if (status == ST_OK && lex_has(tokens, ntok, "strength")) {
            status = ops_read_strength(tokens, ntok, &strength_number);
        } else if (status == ST_OK) {
            strength_number = strcmp(candidate.effect, "none") == 0 ? 0 : 50;
        }
    } else if (status == ST_OK && lex_has(tokens, ntok, "strength")) {
        status = ops_read_strength(tokens, ntok, &strength_number);
    }
    if (status == ST_OK) {
        status = dom_check_effect(candidate.effect, (int)strength_number);
        candidate.strength = (int)strength_number;
    }
    if (status == ST_OK && lex_has(tokens, ntok, "gain")) {
        status = lex_int_key(tokens, ntok, "gain", true, 0,
                             -1000, 1000, &candidate.gain);
    }
    if (status == ST_OK) {
        status = dom_check_trim(asset, candidate.in_ms, candidate.out_ms,
                                candidate.start);
    }
    if (status == ST_OK) status = ops_gate(engine);
    if (status == ST_OK) {
        *clip = candidate;
        status = jrn_record(&engine->journal, &engine->registry);
    }
    if (status == ST_OK) {
        printf("OK MODIFY id=%s start=%" PRId64 " dur=%" PRId64
               " track=%s effect=%s strength=%d gain=%" PRId64 "\n",
               candidate.id, candidate.start, clip_duration(&candidate),
               candidate.track, candidate.effect, candidate.strength,
               candidate.gain);
    }
    return status;
}

StatusCode ops_remove(Engine *engine, char tokens[][TOKEN_MAX], int ntok) {
    StatusCode status = lex_validate_kv(tokens, ntok, ONE_ID, 1, ONE_ID, 1);
    if (status != ST_OK) return status;
    char raw_id[TOKEN_MAX];
    char id[ID_MAX];
    status = lex_get_text(tokens, ntok, "id", raw_id, sizeof(raw_id));
    if (status == ST_OK) status = lex_require_id(raw_id, id, sizeof(id));
    if (status == ST_OK && reg_find_clip(&engine->registry, id) < 0) {
        status = ST_NOT_FOUND;
    }
    if (status == ST_OK) status = ops_gate(engine);
    if (status == ST_OK) status = reg_remove_clip(&engine->registry, id);
    if (status == ST_OK) status = jrn_record(&engine->journal, &engine->registry);
    if (status == ST_OK) {
        printf("OK REMOVE id=%s clips=%d\n", id, engine->registry.clip_count);
    }
    return status;
}

StatusCode ops_rollback(Engine *engine, char tokens[][TOKEN_MAX], int ntok) {
    StatusCode status = lex_validate_kv(tokens, ntok, ROLLBACK_KEYS, 1,
                                        ROLLBACK_REQ, 1);
    if (status != ST_OK) return status;
    int64_t target = 0;
    status = lex_int_key(tokens, ntok, "version", true, 0,
                         INT64_MIN, INT64_MAX, &target);
    if (status == ST_OK) {
        status = jrn_restore(&engine->journal, target, &engine->registry);
    }
    if (status == ST_OK) {
        printf("OK ROLLBACK version=%" PRId64 " assets=%d clips=%d\n",
               target, engine->registry.asset_count, engine->registry.clip_count);
    }
    return status;
}

StatusCode ops_filter(Engine *engine, char tokens[][TOKEN_MAX], int ntok) {
    return srch_filter(&engine->registry, tokens, ntok);
}

StatusCode ops_report(Engine *engine, char tokens[][TOKEN_MAX], int ntok) {
    return met_report(&engine->registry, tokens, ntok);
}

StatusCode ops_dispatch(Engine *engine, char tokens[][TOKEN_MAX], int ntok) {
    if (ntok < 1) return ST_EMPTY;
    const char *command = tokens[0];
    char (*body)[TOKEN_MAX] = tokens + 1;
    int body_count = ntok - 1;
    if (strcmp(command, "IMPORT") == 0) return ops_import(engine, body, body_count);
    if (strcmp(command, "PLACE") == 0) return ops_place(engine, body, body_count);
    if (strcmp(command, "MODIFY") == 0) return ops_modify(engine, body, body_count);
    if (strcmp(command, "REMOVE") == 0) return ops_remove(engine, body, body_count);
    if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(engine, body, body_count);
    if (strcmp(command, "FILTER") == 0) return ops_filter(engine, body, body_count);
    if (strcmp(command, "REPORT") == 0) return ops_report(engine, body, body_count);
    return ST_BAD_ARG;
}
