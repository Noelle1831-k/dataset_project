#include "common.h"

static int64_t sort_radius;
static char sort_order[8];

static int compare_filter(const void *left_ptr, const void *right_ptr) {
    const Player *left = *(const Player *const *)left_ptr;
    const Player *right = *(const Player *const *)right_ptr;
    if (strcmp(sort_order, "score") == 0) {
        int64_t left_score = dom_score(left, sort_radius);
        int64_t right_score = dom_score(right, sort_radius);
        if (left_score != right_score) return left_score > right_score ? -1 : 1;
    } else if (strcmp(sort_order, "hp") == 0) {
        if (left->hp != right->hp) return left->hp > right->hp ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static int compare_top(const void *left_ptr, const void *right_ptr) {
    const Player *left = *(const Player *const *)left_ptr;
    const Player *right = *(const Player *const *)right_ptr;
    if (strcmp(sort_order, "kills") == 0) {
        if (left->kills != right->kills) return left->kills > right->kills ? -1 : 1;
        int64_t left_score = dom_score(left, sort_radius);
        int64_t right_score = dom_score(right, sort_radius);
        if (left_score != right_score) return left_score > right_score ? -1 : 1;
    } else if (strcmp(sort_order, "hp") == 0) {
        if (left->hp != right->hp) return left->hp > right->hp ? -1 : 1;
        if (left->armor != right->armor) return left->armor > right->armor ? -1 : 1;
    } else {
        int64_t left_score = dom_score(left, sort_radius);
        int64_t right_score = dom_score(right, sort_radius);
        if (left_score != right_score) return left_score > right_score ? -1 : 1;
        if (left->kills != right->kills) return left->kills > right->kills ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static StatusCode validate_filters(const Command *command, const char *const *allowed,
                                   const char **team, const char **weapon) {
    StatusCode status = lex_ensure(command, allowed);
    if (status != ST_OK) return status;
    *team = NULL;
    *weapon = NULL;
    if (lex_has(command, "team")) {
        status = lex_text(command, "team", true, NULL, team);
        if (status != ST_OK || !dom_valid_team(*team)) return ST_BAD_ARG;
    }
    if (lex_has(command, "weapon")) {
        int range, damage;
        status = lex_text(command, "weapon", true, NULL, weapon);
        if (status != ST_OK || !dom_weapon(*weapon, &range, &damage)) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode srch_filter(const Registry *registry, const Command *command,
                       int64_t radius, const Player *rows[], int *count) {
    static const char *const ALLOWED[] = {
        "mode", "team", "weapon", "status", "minhp", "maxhp", "sort", "limit", NULL
    };
    const char *team;
    const char *weapon;
    const char *status_name;
    const char *order;
    int64_t minhp, maxhp, limit;
    int index;
    StatusCode status = validate_filters(command, ALLOWED, &team, &weapon);
    if (status != ST_OK) return status;
    status = lex_text(command, "status", false, "alive", &status_name);
    if (status != ST_OK) return status;
    if (strcmp(status_name, "alive") != 0 && strcmp(status_name, "dead") != 0 &&
        strcmp(status_name, "all") != 0) return ST_BAD_ARG;
    status = lex_int(command, "minhp", false, 0, &minhp);
    if (status != ST_OK) return status;
    status = lex_int(command, "maxhp", false, 150, &maxhp);
    if (status != ST_OK) return status;
    status = lex_text(command, "sort", false, "id", &order);
    if (status != ST_OK) return status;
    status = lex_int(command, "limit", false, 10, &limit);
    if (status != ST_OK) return status;
    if (minhp < 0 || minhp > 150 || maxhp < 0 || maxhp > 150 || minhp > maxhp) {
        return ST_BAD_ARG;
    }
    if (strcmp(order, "id") != 0 && strcmp(order, "score") != 0 &&
        strcmp(order, "hp") != 0) return ST_BAD_ARG;
    if (limit < 1 || limit > 100) return ST_BAD_ARG;
    *count = 0;
    for (index = 0; index < registry->count; ++index) {
        const Player *player = &registry->players[index];
        if (team != NULL && strcmp(player->team, team) != 0) continue;
        if (weapon != NULL && strcmp(player->weapon, weapon) != 0) continue;
        if (strcmp(status_name, "all") != 0 &&
            strcmp(dom_status(player), status_name) != 0) continue;
        if (player->hp < minhp || player->hp > maxhp) continue;
        rows[*count] = player;
        *count += 1;
    }
    sort_radius = radius;
    strncpy(sort_order, order, sizeof(sort_order) - 1);
    qsort(rows, (size_t)*count, sizeof(const Player *), compare_filter);
    if (*count > limit) *count = (int)limit;
    return ST_OK;
}

StatusCode srch_top(const Registry *registry, const Command *command,
                    int64_t radius, const Player *rows[], int *count) {
    static const char *const ALLOWED[] = {
        "mode", "top", "sort", "status", "team", "weapon", NULL
    };
    const char *team;
    const char *weapon;
    const char *status_name;
    const char *order;
    int64_t top;
    int index;
    StatusCode status = validate_filters(command, ALLOWED, &team, &weapon);
    if (status != ST_OK) return status;
    status = lex_int(command, "top", false, 3, &top);
    if (status != ST_OK) return status;
    status = lex_text(command, "sort", false, "score", &order);
    if (status != ST_OK) return status;
    status = lex_text(command, "status", false, "alive", &status_name);
    if (status != ST_OK) return status;
    if (top < 1 || top > 20) return ST_BAD_ARG;
    if (strcmp(order, "score") != 0 && strcmp(order, "kills") != 0 &&
        strcmp(order, "hp") != 0) return ST_BAD_ARG;
    if (strcmp(status_name, "alive") != 0 && strcmp(status_name, "all") != 0) {
        return ST_BAD_ARG;
    }
    *count = 0;
    for (index = 0; index < registry->count; ++index) {
        const Player *player = &registry->players[index];
        if (strcmp(status_name, "alive") == 0 && !dom_alive(player)) continue;
        if (team != NULL && strcmp(player->team, team) != 0) continue;
        if (weapon != NULL && strcmp(player->weapon, weapon) != 0) continue;
        rows[*count] = player;
        *count += 1;
    }
    sort_radius = radius;
    strncpy(sort_order, order, sizeof(sort_order) - 1);
    qsort(rows, (size_t)*count, sizeof(const Player *), compare_top);
    if (*count > top) *count = (int)top;
    return ST_OK;
}
