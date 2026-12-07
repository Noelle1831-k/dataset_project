#include "common.h"

bool dom_normalise_role(const char *text, char *out, size_t cap) {
    if (strlen(text) >= cap) {
        return false;
    }
    size_t i = 0;
    for (; text[i] != '\0'; i++) {
        out[i] = (char)toupper((unsigned char)text[i]);
    }
    out[i] = '\0';
    return dom_role_ok(out);
}

int64_t dom_age_factor(int64_t age) {
    if (age <= 20) {
        return 100;
    }
    if (age <= 24) {
        return 80;
    }
    if (age <= 28) {
        return 60;
    }
    if (age <= 32) {
        return 40;
    }
    return 20;
}

int64_t dom_overall_score(const Player *player) {
    return (player->skill * 6 + player->potential * 3 +
            dom_age_factor(player->age)) / 10;
}

void dom_create_player(Player *player, const char *id, const char *name,
                       const char *role, int64_t age, int64_t skill,
                       int64_t potential, int64_t fee) {
    memset(player, 0, sizeof(*player));
    strncpy(player->id, id, sizeof(player->id) - 1);
    strncpy(player->name, name, sizeof(player->name) - 1);
    strncpy(player->role, role, sizeof(player->role) - 1);
    player->age = age;
    player->skill = skill;
    player->potential = potential;
    player->fee = fee;
    player->score = dom_overall_score(player);
}

bool dom_role_ok(const char *role) {
    return strcmp(role, "GUARD") == 0 || strcmp(role, "WING") == 0 ||
           strcmp(role, "POST") == 0;
}

bool dom_rating_ok(int64_t value) {
    return value >= TR_MIN_RATING && value <= TR_MAX_RATING;
}
