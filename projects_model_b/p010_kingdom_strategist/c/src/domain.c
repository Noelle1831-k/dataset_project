#include "common.h"

const char *dom_terrain_name(DomTerrain terrain) {
    switch (terrain) {
        case DOM_TERRAIN_PLAINS: return "PLAINS";
        case DOM_TERRAIN_FOREST: return "FOREST";
        case DOM_TERRAIN_HILLS: return "HILLS";
        case DOM_TERRAIN_COAST: return "COAST";
    }
    return "PLAINS";
}

const char *dom_status_name(DomStatus status) {
    return status == DOM_STATUS_FALLEN ? "FALLEN" : "ACTIVE";
}

bool dom_parse_terrain(const char *text, DomTerrain *terrain_out) {
    if (strcmp(text, "PLAINS") == 0) {
        *terrain_out = DOM_TERRAIN_PLAINS;
        return true;
    }
    if (strcmp(text, "FOREST") == 0) {
        *terrain_out = DOM_TERRAIN_FOREST;
        return true;
    }
    if (strcmp(text, "HILLS") == 0) {
        *terrain_out = DOM_TERRAIN_HILLS;
        return true;
    }
    if (strcmp(text, "COAST") == 0) {
        *terrain_out = DOM_TERRAIN_COAST;
        return true;
    }
    return false;
}

bool dom_parse_sector(const char *text, DomSector *sector_out) {
    if (strcmp(text, "farm") == 0) {
        *sector_out = DOM_SECTOR_FARM;
        return true;
    }
    if (strcmp(text, "mine") == 0) {
        *sector_out = DOM_SECTOR_MINE;
        return true;
    }
    if (strcmp(text, "barracks") == 0) {
        *sector_out = DOM_SECTOR_BARRACKS;
        return true;
    }
    if (strcmp(text, "walls") == 0) {
        *sector_out = DOM_SECTOR_WALLS;
        return true;
    }
    return false;
}

const char *dom_sector_name(DomSector sector) {
    switch (sector) {
        case DOM_SECTOR_FARM: return "farm";
        case DOM_SECTOR_MINE: return "mine";
        case DOM_SECTOR_BARRACKS: return "barracks";
        case DOM_SECTOR_WALLS: return "walls";
    }
    return "farm";
}

int64_t *dom_sector_field(DomKingdom *kingdom, DomSector sector) {
    switch (sector) {
        case DOM_SECTOR_MINE: return &kingdom->mine;
        case DOM_SECTOR_BARRACKS: return &kingdom->barracks;
        case DOM_SECTOR_WALLS: return &kingdom->walls;
        default: return &kingdom->farm;
    }
}

int64_t dom_terrain_attack(DomTerrain terrain) {
    switch (terrain) {
        case DOM_TERRAIN_PLAINS: return 2;
        case DOM_TERRAIN_FOREST: return 0;
        case DOM_TERRAIN_HILLS: return 1;
        case DOM_TERRAIN_COAST: return 3;
    }
    return 0;
}

int64_t dom_terrain_defense(DomTerrain terrain) {
    switch (terrain) {
        case DOM_TERRAIN_PLAINS: return 1;
        case DOM_TERRAIN_FOREST: return 3;
        case DOM_TERRAIN_HILLS: return 4;
        case DOM_TERRAIN_COAST: return 0;
    }
    return 0;
}

bool dom_valid_word(const char *text) {
    if (text == NULL) {
        return false;
    }
    const size_t length = strlen(text);
    if (length == 0 || length > 31) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        const unsigned char byte = (unsigned char)text[index];
        if (!isalnum(byte) && byte != '_' && byte != '-') {
            return false;
        }
    }
    return true;
}

bool dom_make_kingdom(DomKingdom *kingdom, const char *id, const char *name,
                      DomTerrain terrain, int64_t grain, int64_t gold, int64_t troops) {
    if (!dom_valid_word(id) || !dom_valid_word(name) || grain < 0 || gold < 0 ||
        troops <= 0) {
        return false;
    }
    memset(kingdom, 0, sizeof(*kingdom));
    kingdom->id = lex_strdup(id);
    kingdom->name = lex_strdup(name);
    if (kingdom->id == NULL || kingdom->name == NULL) {
        dom_kingdom_destroy(kingdom);
        return false;
    }
    kingdom->terrain = terrain;
    kingdom->grain = grain;
    kingdom->gold = gold;
    kingdom->troops = troops;
    kingdom->farm = 1;
    kingdom->mine = 1;
    kingdom->barracks = 1;
    kingdom->walls = 1;
    kingdom->morale = 60;
    kingdom->wins = 0;
    kingdom->losses = 0;
    kingdom->status = DOM_STATUS_ACTIVE;
    return true;
}

void dom_kingdom_destroy(DomKingdom *kingdom) {
    free(kingdom->id);
    free(kingdom->name);
    kingdom->id = NULL;
    kingdom->name = NULL;
}

bool dom_kingdom_clone(DomKingdom *target, const DomKingdom *source) {
    memset(target, 0, sizeof(*target));
    *target = *source;
    target->id = NULL;
    target->name = NULL;
    target->id = lex_strdup(source->id);
    target->name = lex_strdup(source->name);
    if (target->id == NULL || target->name == NULL) {
        dom_kingdom_destroy(target);
        return false;
    }
    return true;
}

int64_t dom_score(const DomKingdom *kingdom) {
    const int64_t levels =
        kingdom->farm + kingdom->mine + kingdom->barracks + kingdom->walls;
    return kingdom->grain / 10 + kingdom->gold / 5 + kingdom->troops * 2 +
           levels * 15 + kingdom->wins * 40 - kingdom->losses * 15 +
           kingdom->morale / 2;
}

DomState *dom_state_create(void) {
    return (DomState *)lex_calloc(1, sizeof(DomState));
}

void dom_state_destroy(DomState *state) {
    if (state == NULL) {
        return;
    }
    for (size_t index = 0; index < state->count; ++index) {
        dom_kingdom_destroy(&state->items[index]);
    }
    free(state->items);
    free(state);
}

bool dom_state_append_clone(DomState *state, const DomKingdom *kingdom) {
    if (state->count == state->capacity) {
        const size_t next = state->capacity == 0 ? 4 : state->capacity * 2;
        DomKingdom *items =
            (DomKingdom *)lex_realloc(state->items, next * sizeof(DomKingdom));
        if (items == NULL) {
            return false;
        }
        state->items = items;
        state->capacity = next;
    }
    if (!dom_kingdom_clone(&state->items[state->count], kingdom)) {
        return false;
    }
    state->count += 1;
    return true;
}
