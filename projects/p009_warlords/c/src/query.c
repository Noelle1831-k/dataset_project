#include "app.h"

static int query_compare_id(const void *left_ptr, const void *right_ptr) {
    const Province *left = *(Province * const *)left_ptr;
    const Province *right = *(Province * const *)right_ptr;
    if (left->id < right->id) {
        return -1;
    } else if (left->id > right->id) {
        return 1;
    }
    return 0;
}

int query_filter(World *world, const char *owner, int has_owner,
                 const char *terrain, int has_terrain, Province **rows) {
    int count = 0;
    for (int index = 0; index < world->count; index += 1) {
        Province *province = &world->items[index];
        if (has_owner && strcmp(province->owner, owner) != 0) {
            continue;
        }
        if (has_terrain && strcmp(province->terrain, terrain) != 0) {
            continue;
        }
        rows[count] = province;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(Province *), query_compare_id);
    return count;
}

void query_format(const Province *province, char *buffer) {
    snprintf(buffer, LINE_LEN, "PROV %d %s %s %s %d %d %d",
             province->id, province->name, province->owner, province->terrain,
             province->troops, province->gold, ranking_score(province));
}

static void query_add_line(Lines *result, const char *line) {
    snprintf(result->lines[result->count], LINE_LEN, "%s", line);
    result->count += 1;
}

Lines query_command(World *world, char tokens[][TOKEN_LEN], int count) {
    Lines result;
    result.ok = 0;
    result.count = 0;
    if (count < 2 || count > 3) {
        query_add_line(&result, "ERR ARGS");
        return result;
    }
    const char *owner = tokens[1];
    if (!parser_is_ident(owner)) {
        query_add_line(&result, "ERR OWNER");
        return result;
    }
    const char *terrain = "";
    int has_terrain = 0;
    if (count == 3) {
        terrain = tokens[2];
        if (!parser_is_terrain(terrain)) {
            query_add_line(&result, "ERR TERRAIN");
            return result;
        }
        has_terrain = 1;
    }
    Province *rows[MAX_PROVINCES];
    int row_count = query_filter(world, owner, 1, terrain, has_terrain, rows);
    for (int index = 0; index < row_count; index += 1) {
        char line[LINE_LEN];
        query_format(rows[index], line);
        query_add_line(&result, line);
    }
    char count_line[LINE_LEN];
    snprintf(count_line, sizeof(count_line), "COUNT %d", row_count);
    query_add_line(&result, count_line);
    result.ok = 1;
    return result;
}

int query_count_by_owner(World *world, const char *owner) {
    int total = 0;
    for (int index = 0; index < world->count; index += 1) {
        if (strcmp(world->items[index].owner, owner) == 0) {
            total += 1;
        }
    }
    return total;
}

Province *query_strongest_owned(World *world, const char *owner) {
    Province *rows[MAX_PROVINCES];
    int count = query_filter(world, owner, 1, "", 0, rows);
    Province *best = NULL;
    for (int index = 0; index < count; index += 1) {
        if (best == NULL ||
            ranking_score(rows[index]) > ranking_score(best)) {
            best = rows[index];
        }
    }
    return best;
}
