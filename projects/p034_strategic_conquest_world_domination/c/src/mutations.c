#include "app.h"

bool battle(Game *game, Region *source, Region *target, int sent, char *previous_owner) {
    int attack = sent * 100 + source->income * 2 + (game->turn % 3) * 4;
    int defend = target->troops * 100 + target->defense * 13 + terrain_bonus(target->terrain) * 9 +
        (game->turn % 2) * 3;
    if (attack > defend) {
        int survivors = sent - target->troops / 2;
        if (survivors < 1) {
            survivors = 1;
        }
        snprintf(previous_owner, OWNER_LEN, "%s", target->owner);
        snprintf(target->owner, sizeof(target->owner), "%s", source->owner);
        target->troops = survivors;
        source->troops -= sent;
        return true;
    }
    target->troops = target->troops - sent / 4;
    if (target->troops < 1) {
        target->troops = 1;
    }
    source->troops -= sent;
    snprintf(previous_owner, OWNER_LEN, "%s", target->owner);
    return false;
}

void march_text(char *out, size_t capacity, const char *prefix, const MarchResult *payload) {
    snprintf(out, capacity, "%s from=%d to=%d result=%s owner=%s troops=%d attacker=%d turn=%d",
             prefix, payload->from, payload->to, payload->result, payload->owner, payload->troops,
             payload->attacker, payload->turn);
}

static void fill_march(MarchResult *payload, int from_id, int to_id, const char *result,
                       const Region *target, const Region *source, int turn, const char *previous) {
    payload->from = from_id;
    payload->to = to_id;
    snprintf(payload->result, sizeof(payload->result), "%s", result);
    snprintf(payload->owner, sizeof(payload->owner), "%s", target->owner);
    payload->troops = target->troops;
    payload->attacker = source->troops;
    payload->turn = turn;
    snprintf(payload->previous, sizeof(payload->previous), "%s", previous);
}

const char *do_march(Game *game, int source_id, int target_id, int sent, MarchResult *out) {
    Region *source = find_region(game, source_id);
    if (source == NULL) {
        return "ERR UNKNOWN_TERRITORY";
    }
    Region *target = find_region(game, target_id);
    if (target == NULL) {
        return "ERR UNKNOWN_TERRITORY";
    }
    if (strcmp(source->owner, "P1") != 0) {
        return "ERR NOT_OWNER";
    }
    if (source_id == target_id) {
        return "ERR SAME_TERRITORY";
    }
    int adjacent = 0;
    for (int index = 0; index < source->neighbor_count; index++) {
        if (source->neighbors[index] == target_id) {
            adjacent = 1;
        }
    }
    if (!adjacent) {
        return "ERR NOT_ADJACENT";
    }
    if (sent <= 0) {
        return "ERR RANGE";
    }
    if (sent >= source->troops) {
        return "ERR NOT_ENOUGH_TROOPS";
    }
    char previous[OWNER_LEN];
    snprintf(previous, sizeof(previous), "%s", target->owner);
    const char *result = "MOVE";
    if (strcmp(target->owner, source->owner) == 0) {
        target->troops += sent;
        source->troops -= sent;
    } else {
        result = battle(game, source, target, sent, previous) ? "CAPTURE" : "REPELLED";
    }
    recount(game);
    fill_march(out, source_id, target_id, result, target, source, game->turn, previous);
    return NULL;
}

const char *do_recruit(Game *game, int territory_id, int amount, int *new_troops, int *gold) {
    Region *region = find_region(game, territory_id);
    if (region == NULL) {
        return "ERR UNKNOWN_TERRITORY";
    }
    if (strcmp(region->owner, "P1") != 0) {
        return "ERR NOT_OWNER";
    }
    if (amount <= 0 || amount > 50) {
        return "ERR RANGE";
    }
    Faction *faction = get_faction(game, "P1");
    int cost = amount * 3;
    if (faction->gold < cost) {
        return "ERR NOT_ENOUGH_GOLD";
    }
    faction->gold -= cost;
    region->troops += amount;
    recount(game);
    *new_troops = region->troops;
    *gold = faction->gold;
    return NULL;
}

const char *do_fortify(Game *game, int territory_id, int points, int *new_defense, int *gold) {
    Region *region = find_region(game, territory_id);
    if (region == NULL) {
        return "ERR UNKNOWN_TERRITORY";
    }
    if (strcmp(region->owner, "P1") != 0) {
        return "ERR NOT_OWNER";
    }
    if (points <= 0 || points > 10) {
        return "ERR RANGE";
    }
    if (region->defense >= 60) {
        return "ERR DEFENSE_CAP";
    }
    Faction *faction = get_faction(game, "P1");
    int cost = points * 5;
    if (faction->gold < cost) {
        return "ERR NOT_ENOUGH_GOLD";
    }
    faction->gold -= cost;
    region->defense += points;
    if (region->defense > 60) {
        region->defense = 60;
    }
    *new_defense = region->defense;
    *gold = faction->gold;
    return NULL;
}

AiChoice choose_ai_move(Game *game, const char *owner) {
    AiChoice best;
    best.found = 0;
    best.priority = 0;
    best.source_id = 0;
    best.target_id = 0;
    for (int index = 0; index < REGION_COUNT; index++) {
        Region *source = &game->regions[index];
        if (strcmp(source->owner, owner) != 0 || source->troops < 6) {
            continue;
        }
        for (int slot = 0; slot < source->neighbor_count; slot++) {
            int target_id = source->neighbors[slot];
            Region *target = find_region(game, target_id);
            if (target == NULL || strcmp(target->owner, owner) == 0) {
                continue;
            }
            int priority = target->defense * 5 + target->troops * 2 - terrain_bonus(target->terrain) * 3;
            int better = !best.found || priority < best.priority;
            if (!better && best.found && priority == best.priority) {
                better = target_id < best.target_id || (target_id == best.target_id && source->id < best.source_id);
            }
            if (better) {
                best.found = 1;
                best.priority = priority;
                best.source_id = source->id;
                best.target_id = target_id;
            }
        }
    }
    return best;
}

int ai_phase(Game *game, char lines[][LINE_LEN], int max_lines) {
    int count = 0;
    const char owners[2][OWNER_LEN] = {"A1", "A2"};
    for (int index = 0; index < 2; index++) {
        AiChoice choice = choose_ai_move(game, owners[index]);
        if (!choice.found) {
            continue;
        }
        Region *source = find_region(game, choice.source_id);
        Region *target = find_region(game, choice.target_id);
        int sent = source->troops * 3 / 5;
        if (sent < 2) {
            sent = 2;
        }
        if (sent >= source->troops) {
            sent = source->troops - 1;
        }
        char previous[OWNER_LEN];
        snprintf(previous, sizeof(previous), "%s", target->owner);
        bool captured = battle(game, source, target, sent, previous);
        recount(game);
        MarchResult payload;
        fill_march(&payload, source->id, target->id, captured ? "CAPTURE" : "REPELLED",
                   target, source, game->turn, previous);
        if (count < max_lines) {
            march_text(lines[count], LINE_LEN, "AI MARCH", &payload);
            count++;
        }
    }
    return count;
}

const char *do_step(Game *game, int *gained, char lines[][LINE_LEN], int max_lines, int *actions) {
    if (game->turn >= game->max_turns) {
        return "ERR MAX_TURNS";
    }
    game->turn += 1;
    *gained = get_faction(game, "P1")->income;
    for (int index = 0; index < OWNER_COUNT; index++) {
        game->factions[index].gold += game->factions[index].income;
    }
    recount(game);
    *actions = ai_phase(game, lines, max_lines);
    return NULL;
}
