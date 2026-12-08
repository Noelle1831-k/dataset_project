#include "common.h"

const char *const ASSET_NAMES[ASSET_COUNT] = {"farm", "barracks", "market", "wall"};

StatusCode dom_make_kingdom(Kingdom *kingdom, const char *kid, const char *house,
                            int64_t gold, int64_t grain) {
    memset(kingdom, 0, sizeof(Kingdom));
    snprintf(kingdom->kid, sizeof(kingdom->kid), "%s", kid);
    snprintf(kingdom->house, sizeof(kingdom->house), "%s", house);
    kingdom->gold = gold;
    kingdom->grain = grain;
    kingdom->troops = 0;
    kingdom->active = true;
    if (kingdom->gold < 0 || kingdom->grain < 0 || kingdom->troops < 0) {
        return ST_RANGE;
    }
    return ST_OK;
}

int64_t dom_score(const Kingdom *kingdom) {
    int64_t build = 0;
    for (int slot = 0; slot < ASSET_COUNT; slot += 1) {
        build += kingdom->assets[slot];
    }
    return kingdom->gold + kingdom->grain + kingdom->troops * 3 + build * 50 +
           (int64_t)dom_holdings(kingdom) * 120;
}

int dom_holdings(const Kingdom *kingdom) {
    int count = 0;
    for (int index = 1; index <= MAX_TERRITORY; index += 1) {
        if (kingdom->held[index]) {
            count += 1;
        }
    }
    return count;
}

int64_t dom_develop_cost(int64_t level) {
    return (level + 1) * 40;
}

int64_t dom_recruit_gold(int64_t troops) {
    return troops * 3;
}

int64_t dom_recruit_grain(int64_t troops) {
    return troops * 2;
}

int64_t dom_march_power(int64_t sent, int64_t barracks, int64_t wall) {
    return sent * 4 + barracks * 30 + wall * 20;
}

int64_t dom_garrison_for(int index) {
    return 300 + (int64_t)index * 25;
}

StatusCode dom_parse_territory(const char *text, int *index, char *name, size_t name_size) {
    if (strlen(text) < 2 || (text[0] != 'T' && text[0] != 't')) {
        return ST_RANGE;
    }
    const char *body = text + 1;
    if (body[0] == '\0') {
        return ST_RANGE;
    }
    for (const char *cursor = body; *cursor != '\0'; cursor += 1) {
        if (*cursor < '0' || *cursor > '9') {
            return ST_RANGE;
        }
    }
    if (body[0] == '0' && body[1] != '\0') {
        return ST_RANGE;
    }
    int64_t value = 0;
    for (const char *cursor = body; *cursor != '\0'; cursor += 1) {
        value = value * 10 + (int64_t)(*cursor - '0');
        if (value > MAX_TERRITORY) {
            return ST_RANGE;
        }
    }
    if (value < 1) {
        return ST_RANGE;
    }
    *index = (int)value;
    snprintf(name, name_size, "T%d", *index);
    return ST_OK;
}

int dom_asset_index(const char *name) {
    for (int slot = 0; slot < ASSET_COUNT; slot += 1) {
        if (strcmp(ASSET_NAMES[slot], name) == 0) {
            return slot;
        }
    }
    return -1;
}
