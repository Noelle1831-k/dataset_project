#include "app.h"

static const char *KIND_LIST[5] = {"raid", "stealth", "bribe", "recruit", "patrol"};

static bool is_kind(const char *kind) {
    for (int i = 0; i < 5; i += 1) {
        if (strcmp(kind, KIND_LIST[i]) == 0) {
            return true;
        }
    }
    return false;
}

const char *parse_add(char *tokens[], int ntokens, District *out) {
    if (ntokens != 6) {
        return "ERR ADD_ARGS";
    }
    int id = 0;
    int heat = 0;
    int crew = 0;
    int crimes = 0;
    int level = 0;
    if (!valid_name(tokens[1])) {
        return "ERR BAD_NAME";
    }
    if (!parse_range(tokens[0], 1, 1000000, &id)) {
        return "ERR ADD_ARGS";
    }
    if (!parse_range(tokens[2], 0, MAX_HEAT, &heat)) {
        return "ERR ADD_ARGS";
    }
    if (!parse_range(tokens[3], 0, MAX_CREW, &crew)) {
        return "ERR ADD_ARGS";
    }
    if (!parse_range(tokens[4], 0, MAX_CRIMES, &crimes)) {
        return "ERR RANGE";
    }
    if (!parse_range(tokens[5], 1, MAX_LEVEL, &level)) {
        return "ERR RANGE";
    }
    out->id = id;
    out->heat = heat;
    out->crew = crew;
    out->crimes = crimes;
    out->level = level;
    memset(out->name, 0, NAME_MAX);
    snprintf(out->name, NAME_MAX, "%s", tokens[1]);
    return NULL;
}

const char *parse_act(char *tokens[], int ntokens, int *id, char **kind, int *mag) {
    if (ntokens != 3) {
        return "ERR ACT_ARGS";
    }
    if (!parse_range(tokens[0], 1, 1000000, id)) {
        return "ERR ACT_ARGS";
    }
    *kind = tokens[1];
    if (!is_kind(*kind)) {
        return "ERR KIND";
    }
    if (!parse_range(tokens[2], 1, 500, mag)) {
        return "ERR MAGNITUDE";
    }
    return NULL;
}

void compute_act(const District *node, const char *kind, int mag,
                 int *heat, int *crew, int *crimes) {
    *heat = node->heat;
    *crew = node->crew;
    *crimes = node->crimes;
    if (strcmp(kind, "raid") == 0) {
        *crimes = clamp_int(*crimes + mag, 0, MAX_CRIMES);
        *heat = clamp_int(*heat + mag * 3, 0, MAX_HEAT);
        if (*crew > 0) {
            *crew -= 1;
        }
    } else if (strcmp(kind, "stealth") == 0) {
        *crimes = clamp_int(*crimes + mag * 2, 0, MAX_CRIMES);
        *heat = clamp_int(*heat - mag * 2, 0, MAX_HEAT);
    } else if (strcmp(kind, "bribe") == 0) {
        *heat = clamp_int(*heat - mag * 5, 0, MAX_HEAT);
    } else if (strcmp(kind, "recruit") == 0) {
        *crew = clamp_int(*crew + mag, 0, MAX_CREW);
        *heat = clamp_int(*heat + 1, 0, MAX_HEAT);
    } else if (strcmp(kind, "patrol") == 0) {
        *heat = clamp_int(*heat - mag, 0, MAX_HEAT);
        *crimes = clamp_int(*crimes + 1, 0, MAX_CRIMES);
    }
}

void apply_add(World *world, const District *node, History *hist) {
    if (world_find(world, node->id) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (!world_add(world, node)) {
        printf("ERR CAPACITY\n");
        return;
    }
    history_record_create(hist, node);
    world->tick += 1;
    printf("OK ADD %d\n", node->id);
}

void apply_act(World *world, int id, const char *kind, int mag, History *hist) {
    District *node = world_find(world, id);
    if (node == NULL) {
        printf("ERR NO_ID\n");
        return;
    }
    District before = *node;
    int heat = 0;
    int crew = 0;
    int crimes = 0;
    compute_act(&before, kind, mag, &heat, &crew, &crimes);
    node->heat = heat;
    node->crew = crew;
    node->crimes = crimes;
    history_record_update(hist, &before);
    world->tick += 1;
    if (node->heat > world->heat_limit) {
        printf("ALERT %d %d\n", id, node->heat);
    } else {
        printf("OK ACT %d %d %d %d\n", id, node->heat, node->crimes, node->crew);
    }
}
