#include "common.h"

static const char *const MOTIFS[] = {"dot", "stripe", "wave", "grid"};
static const char *const BLENDS[] = {"normal", "multiply", "screen"};

int64_t dom_score(int64_t scale, int64_t rotation, int64_t opacity, int64_t tiles)
{
    const int64_t turn = rotation < 0 ? -rotation : rotation;
    return scale * 4 + turn * 2 + opacity / 50 + tiles * 25;
}

const char *dom_alert(int64_t score, int64_t opacity)
{
    const bool high = score >= 3600;
    const bool low = opacity < 1000;
    if (high && low) return "high_impact+low_opacity";
    if (high) return "high_impact";
    if (low) return "low_opacity";
    return "none";
}

static bool valid_motif(const char *motif)
{
    for (int i = 0; i < 4; i += 1) if (strcmp(motif, MOTIFS[i]) == 0) return true;
    return false;
}

static bool valid_blend(const char *blend)
{
    for (int i = 0; i < 3; i += 1) if (strcmp(blend, BLENDS[i]) == 0) return true;
    return false;
}

static bool valid_pattern(const Pattern *pattern)
{
    return valid_motif(pattern->motif) && valid_blend(pattern->blend) &&
        pattern->scale >= 10 && pattern->scale <= 1000 &&
        pattern->rotation >= -180 && pattern->rotation <= 180 &&
        pattern->opacity >= 0 && pattern->opacity <= 10000 &&
        pattern->tiles >= 1 && pattern->tiles <= 64;
}

StatusCode dom_build(const FieldSet *fields, Pattern *out)
{
    const char *id = lex_get(fields, "id");
    const char *motif = lex_get(fields, "motif");
    const char *blend = lex_get(fields, "blend");
    const char *scale = lex_get(fields, "scale");
    const char *rotation = lex_get(fields, "rotation");
    const char *opacity = lex_get(fields, "opacity");
    const char *tiles = lex_get(fields, "tiles");
    if (id == NULL || motif == NULL || blend == NULL || scale == NULL ||
        rotation == NULL || opacity == NULL || tiles == NULL) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    StatusCode status = lex_id(id, out->id);
    if (status != ST_OK) return status;
    status = lex_choice(motif, MOTIFS, 4, out->motif);
    if (status != ST_OK) return status;
    status = lex_int(scale, 10, 1000, &out->scale);
    if (status != ST_OK) return status;
    status = lex_int(rotation, -180, 180, &out->rotation);
    if (status != ST_OK) return status;
    status = lex_int(opacity, 0, 10000, &out->opacity);
    if (status != ST_OK) return status;
    status = lex_choice(blend, BLENDS, 3, out->blend);
    if (status != ST_OK) return status;
    status = lex_int(tiles, 1, 64, &out->tiles);
    if (status != ST_OK) return status;
    out->rev = 1;
    if (!valid_pattern(out)) return ST_RANGE;
    out->score = dom_score(out->scale, out->rotation, out->opacity, out->tiles);
    return ST_OK;
}

StatusCode dom_revise(const Pattern *current, const char *motif, int64_t scale,
                      int64_t rotation, int64_t opacity, const char *blend, int64_t tiles,
                      Pattern *out)
{
    *out = *current;
    snprintf(out->motif, sizeof(out->motif), "%s", motif);
    snprintf(out->blend, sizeof(out->blend), "%s", blend);
    out->scale = scale;
    out->rotation = rotation;
    out->opacity = opacity;
    out->tiles = tiles;
    out->rev += 1;
    if (!valid_pattern(out)) return ST_RANGE;
    out->score = dom_score(out->scale, out->rotation, out->opacity, out->tiles);
    return ST_OK;
}
