#include "common.h"

static void dom_copy_text(char *target, size_t capacity, const char *source)
{
    size_t length = strlen(source);

    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(target, source, length);
    target[length] = '\0';
}

void dom_init(Ninja *ninja, const char *id, const char *name,
              int hp, int stamina, int stealth)
{
    if (ninja == NULL) {
        return;
    }
    dom_copy_text(ninja->id, sizeof(ninja->id), id);
    dom_copy_text(ninja->name, sizeof(ninja->name), name);
    ninja->hp = hp;
    ninja->stamina = stamina;
    ninja->stealth = stealth;
    ninja->score = 0;
    ninja->missions = 0;
    ninja->state = NINJA_ACTIVE;
}

void dom_clone(Ninja *target, const Ninja *source)
{
    if (target == NULL || source == NULL) {
        return;
    }
    *target = *source;
}

NinjaState dom_state_for(int hp)
{
    return hp > 0 ? NINJA_ACTIVE : NINJA_DOWN;
}

const char *dom_state_name(NinjaState state)
{
    return state == NINJA_ACTIVE ? "ACTIVE" : "DOWN";
}

void dom_refresh_state(Ninja *ninja)
{
    if (ninja != NULL) {
        ninja->state = dom_state_for(ninja->hp);
    }
}

const char *dom_tier_for(int64_t score)
{
    if (score >= 200) {
        return "MASTER";
    }
    if (score >= 100) {
        return "JONIN";
    }
    if (score >= 50) {
        return "CHUNIN";
    }
    return "GENIN";
}

int dom_tier_rank(int64_t score)
{
    if (score >= 200) {
        return 3;
    }
    if (score >= 100) {
        return 2;
    }
    if (score >= 50) {
        return 1;
    }
    return 0;
}
