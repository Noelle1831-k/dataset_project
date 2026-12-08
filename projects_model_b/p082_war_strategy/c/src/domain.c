#include "common.h"

static const char *const TERRAIN_NAMES[] = {
    "plains", "hills", "forest", "coast"
};
static const int64_t DEFENSE_BP[] = {10000, 12500, 11500, 10500};
static const int64_t TRAIN_COST[] = {5, 7, 6, 6};

int dom_terrain_index(const char *name) {
    for (int index = 0; index < 4; ++index) {
        if (strcmp(name, TERRAIN_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

const char *dom_terrain_name(int index) {
    if (index < 0 || index >= 4) {
        return "plains";
    }
    return TERRAIN_NAMES[index];
}

int64_t dom_defense_bp(int terrain) {
    if (terrain < 0 || terrain >= 4) {
        return 10000;
    }
    return DEFENSE_BP[terrain];
}

int64_t dom_train_cost(int terrain) {
    if (terrain < 0 || terrain >= 4) {
        return 5;
    }
    return TRAIN_COST[terrain];
}

int64_t dom_combat_defense(const Territory *territory) {
    return territory->defense + territory->troops * 100
        + territory->fort * 2000 + territory->develop * 500;
}

StatusCode dom_build_territory(const ParsedLine *line, Territory *out) {
    static const char *const allowed[] = {
        "id", "owner", "terrain", "income", "troops", "defense", "fort",
        "develop", "gold"
    };
    StatusCode status;
    int terrain_index;
    int index = lex_find_arg(line, "terrain");
    if (lex_allow_only(line, allowed, 9) != ST_OK) {
        return ST_BAD_ARG;
    }
    status = lex_text_arg(line, "id", out->id, sizeof(out->id));
    if (status != ST_OK) {
        return status;
    }
    status = lex_text_arg(line, "owner", out->owner, sizeof(out->owner));
    if (status != ST_OK) {
        return status;
    }
    if (index < 0) {
        return ST_BAD_ARG;
    }
    terrain_index = dom_terrain_index(line->args[index].value);
    if (terrain_index < 0) {
        return ST_BAD_ARG;
    }
    out->terrain = terrain_index;
    status = lex_optional_int(line, "income", 100, 0, MAX_INCOME,
                              &out->income);
    if (status != ST_OK) {
        return status;
    }
    status = lex_optional_int(line, "troops", 100, 0, MAX_TROOPS,
                              &out->troops);
    if (status != ST_OK) {
        return status;
    }
    status = lex_optional_int(line, "defense", 50, 0, MAX_TROOPS,
                              &out->defense);
    if (status != ST_OK) {
        return status;
    }
    status = lex_optional_int(line, "fort", 0, 0, 5, &out->fort);
    if (status != ST_OK) {
        return status;
    }
    status = lex_optional_int(line, "develop", 0, 0, 5, &out->develop);
    if (status != ST_OK) {
        return status;
    }
    return lex_optional_int(line, "gold", 1000, 0, MAX_GOLD, &out->gold);
}
