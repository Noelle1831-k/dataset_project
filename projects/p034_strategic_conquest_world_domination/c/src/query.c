#include "app.h"

void territory_line(char *out, size_t capacity, const Region *region) {
    char neighbors[64];
    csv_ids(neighbors, sizeof(neighbors), region->neighbors, region->neighbor_count);
    snprintf(out, capacity, "T id=%d name=%s owner=%s terrain=%s troops=%d defense=%d income=%d neighbors=%s",
             region->id, region->name, region->owner, region->terrain, region->troops,
             region->defense, region->income, neighbors);
}

void faction_line(char *out, size_t capacity, const Faction *faction) {
    snprintf(out, capacity, "F name=%s gold=%d territories=%d troops=%d income=%d",
             faction->name, faction->gold, faction->territories, faction->troops, faction->income);
}

int report_state(Game *game, const char *owner, char lines[][LINE_LEN], int max_lines) {
    int count = 0;
    if (count >= max_lines) {
        return count;
    }
    snprintf(lines[count], LINE_LEN, "STATE turn=%d scenario=%d max_turns=%d",
             game->turn, game->scenario, game->max_turns);
    count++;
    for (int index = 0; index < OWNER_COUNT && count < max_lines; index++) {
        if (owner == NULL || owner[0] == '\0' || strcmp(game->factions[index].name, owner) == 0) {
            faction_line(lines[count], LINE_LEN, &game->factions[index]);
            count++;
        }
    }
    for (int index = 0; index < REGION_COUNT && count < max_lines; index++) {
        if (owner == NULL || owner[0] == '\0' || strcmp(game->regions[index].owner, owner) == 0) {
            territory_line(lines[count], LINE_LEN, &game->regions[index]);
            count++;
        }
    }
    return count;
}

int report_territory(Game *game, int region_id, char lines[][LINE_LEN], int max_lines) {
    Region *region = find_region(game, region_id);
    if (region == NULL) {
        return 0;
    }
    if (max_lines < 2) {
        return 0;
    }
    snprintf(lines[0], LINE_LEN, "TERRITORY id=%d", region_id);
    territory_line(lines[1], LINE_LEN, region);
    return 2;
}

int report_owner(Game *game, const char *owner, char lines[][LINE_LEN], int max_lines) {
    Faction *faction = get_faction(game, owner);
    if (faction == NULL || max_lines < 2) {
        return 0;
    }
    snprintf(lines[0], LINE_LEN, "OWNER name=%s", owner);
    faction_line(lines[1], LINE_LEN, faction);
    int count = 2;
    for (int index = 0; index < REGION_COUNT && count < max_lines; index++) {
        if (strcmp(game->regions[index].owner, owner) == 0) {
            territory_line(lines[count], LINE_LEN, &game->regions[index]);
            count++;
        }
    }
    return count;
}

int report_adjacent(Game *game, int region_id, char lines[][LINE_LEN], int max_lines) {
    Region *region = find_region(game, region_id);
    if (region == NULL || max_lines < 1) {
        return 0;
    }
    char neighbors[64];
    csv_ids(neighbors, sizeof(neighbors), region->neighbors, region->neighbor_count);
    snprintf(lines[0], LINE_LEN, "ADJ id=%d neighbors=%s", region_id, neighbors);
    return 1;
}

int shortest_path(Game *game, int start_id, int end_id, int *route) {
    int previous[8];
    int queue[8];
    int head = 0;
    int tail = 0;
    for (int index = 0; index < 8; index++) {
        previous[index] = -1;
    }
    previous[start_id] = 0;
    queue[tail] = start_id;
    tail++;
    while (head < tail) {
        int current = queue[head];
        head++;
        if (current == end_id) {
            break;
        }
        Region *region = find_region(game, current);
        if (region == NULL) {
            continue;
        }
        for (int slot = 0; slot < region->neighbor_count; slot++) {
            int neighbor = region->neighbors[slot];
            if (previous[neighbor] == -1) {
                previous[neighbor] = current;
                queue[tail] = neighbor;
                tail++;
            }
        }
    }
    if (previous[end_id] == -1) {
        return 0;
    }
    int count = 0;
    int cursor = end_id;
    while (cursor != 0) {
        route[count] = cursor;
        count++;
        cursor = previous[cursor];
    }
    for (int left = 0, right = count - 1; left < right; left++, right--) {
        int swap = route[left];
        route[left] = route[right];
        route[right] = swap;
    }
    return count;
}

int report_path(char *out, size_t capacity, Game *game, int start_id, int end_id) {
    if (find_region(game, start_id) == NULL || find_region(game, end_id) == NULL) {
        return 0;
    }
    int route[8];
    int count = shortest_path(game, start_id, end_id, route);
    char route_text[64];
    csv_ids(route_text, sizeof(route_text), route, count);
    snprintf(out, capacity, "PATH from=%d to=%d hops=%d route=%s", start_id, end_id, count - 1, route_text);
    return 1;
}
