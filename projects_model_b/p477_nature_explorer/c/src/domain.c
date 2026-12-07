#include "common.h"

static bool in_words(const char *value, const char *const *words, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(value, words[i]) == 0) {
            return true;
        }
    }
    return false;
}

static const char *const KINDS[] = {"animal", "plant"};
static const char *const HABITATS[] = {
    "desert", "forest", "grassland", "pond", "reef", "tundra"
};
static const char *const WEATHERS[] = {"cloudy", "foggy", "rainy", "sunny"};

bool dom_valid_kind(const char *value) {
    return in_words(value, KINDS, 2);
}

bool dom_valid_habitat(const char *value) {
    return in_words(value, HABITATS, 6);
}

bool dom_valid_weather(const char *value) {
    return in_words(value, WEATHERS, 4);
}

int64_t dom_score(int64_t rarity, int64_t count, int64_t conf) {
    return (rarity * count * conf) / 100;
}

StatusCode dom_build_species(const KvMap *kv, Species *out) {
    static const char *const KEYS[] = {
        "sid", "name", "kind", "habitat", "rarity"
    };
    if (lex_exact_keys(kv, KEYS, 5) != ST_OK) {
        return ST_BAD_ARG;
    }
    const char *sid = lex_get(kv, "sid");
    const char *name = lex_get(kv, "name");
    const char *kind = lex_get(kv, "kind");
    const char *habitat = lex_get(kv, "habitat");
    if (!lex_is_id(sid) || !lex_is_id(name) ||
        !dom_valid_kind(kind) || !dom_valid_habitat(habitat)) {
        return ST_BAD_ARG;
    }
    int64_t rarity = 0;
    if (lex_to_int(lex_get(kv, "rarity"), 1, 5, &rarity) != ST_OK) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    lex_copy(out->sid, sizeof(out->sid), sid);
    lex_copy(out->name, sizeof(out->name), name);
    lex_copy(out->kind, sizeof(out->kind), kind);
    lex_copy(out->habitat, sizeof(out->habitat), habitat);
    out->rarity = rarity;
    return ST_OK;
}

StatusCode dom_build_observation(const KvMap *kv, const Species *species,
                                 Observation *out) {
    static const char *const KEYS[] = {"oid", "sid", "count", "conf", "weather"};
    if (lex_exact_keys(kv, KEYS, 5) != ST_OK || species == NULL) {
        return ST_BAD_ARG;
    }
    const char *oid = lex_get(kv, "oid");
    const char *weather = lex_get(kv, "weather");
    if (!lex_is_id(oid) || !dom_valid_weather(weather)) {
        return ST_BAD_ARG;
    }
    int64_t count = 0;
    int64_t conf = 0;
    if (lex_to_int(lex_get(kv, "count"), 1, 99, &count) != ST_OK ||
        lex_to_int(lex_get(kv, "conf"), 0, 100, &conf) != ST_OK) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    lex_copy(out->oid, sizeof(out->oid), oid);
    lex_copy(out->sid, sizeof(out->sid), species->sid);
    lex_copy(out->weather, sizeof(out->weather), weather);
    out->count = count;
    out->conf = conf;
    out->points = dom_score(species->rarity, count, conf);
    return ST_OK;
}
