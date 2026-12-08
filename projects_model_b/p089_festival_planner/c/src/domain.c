#include "common.h"

static const char *const GENRES[] = {"rock", "pop", "jazz", "electronic", "folk", "hiphop"};
static const int GENRE_COUNT = 6;

static bool valid_token(const char *token)
{
    size_t i;
    size_t len;
    if (token == NULL) {
        return false;
    }
    len = strlen(token);
    if (len == 0 || len > 20) {
        return false;
    }
    for (i = 0; i < len; ++i) {
        unsigned char ch = (unsigned char) token[i];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

StatusCode dom_parse_genre(const char *raw, char *out)
{
    int i;
    size_t j;
    if (raw == NULL || strlen(raw) >= 16) {
        return ST_BAD_ARG;
    }
    for (j = 0; raw[j] != '\0'; ++j) {
        out[j] = (char) tolower((unsigned char) raw[j]);
    }
    out[j] = '\0';
    for (i = 0; i < GENRE_COUNT; ++i) {
        if (strcmp(out, GENRES[i]) == 0) {
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

bool dom_parse_status(const char *raw, bool *active)
{
    char value[16];
    size_t i;
    if (raw == NULL || strlen(raw) >= sizeof(value)) {
        return false;
    }
    for (i = 0; raw[i] != '\0'; ++i) {
        value[i] = (char) tolower((unsigned char) raw[i]);
    }
    value[i] = '\0';
    if (strcmp(value, "active") == 0) {
        *active = true;
        return true;
    }
    if (strcmp(value, "inactive") == 0) {
        *active = false;
        return true;
    }
    return false;
}

StatusCode dom_make_artist(const char *id, const char *name, const char *genre,
                           int64_t fee, int64_t draw, Artist *out)
{
    char canonical[16];
    if (!valid_token(id) || !valid_token(name) || fee < 0 || draw < 0) {
        return ST_BAD_ARG;
    }
    if (dom_parse_genre(genre, canonical) != ST_OK) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    strcpy(out->name, name);
    strcpy(out->genre, canonical);
    out->fee = fee;
    out->draw = draw;
    out->active = true;
    return ST_OK;
}

int64_t dom_score(const Artist *artist)
{
    return (artist->draw * 1000) / (artist->fee + 1);
}

int64_t dom_clamp(int64_t value, int64_t low, int64_t high)
{
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
