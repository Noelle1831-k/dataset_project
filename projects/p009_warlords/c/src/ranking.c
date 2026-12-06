#include "app.h"

int ranking_score(const Province *province) {
    return province->troops * 10 + province->gold +
           store_score_bonus(province->terrain);
}

static int ranking_compare(const void *left_ptr, const void *right_ptr) {
    const Province *left = *(Province * const *)left_ptr;
    const Province *right = *(Province * const *)right_ptr;
    int left_score = ranking_score(left);
    int right_score = ranking_score(right);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    if (left->id < right->id) {
        return -1;
    } else if (left->id > right->id) {
        return 1;
    }
    return 0;
}

int ranking_collect(World *world, int limit, const char *owner,
                    int has_owner, Province **rows) {
    int count = 0;
    for (int index = 0; index < world->count; index += 1) {
        Province *province = &world->items[index];
        if (has_owner && strcmp(province->owner, owner) != 0) {
            continue;
        }
        rows[count] = province;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(Province *), ranking_compare);
    if (limit < count) {
        count = limit;
    }
    return count;
}

static void ranking_add_line(Lines *result, const char *line) {
    snprintf(result->lines[result->count], LINE_LEN, "%s", line);
    result->count += 1;
}

Lines ranking_command(World *world, char tokens[][TOKEN_LEN], int count) {
    Lines result;
    result.ok = 0;
    result.count = 0;
    if (count < 2 || count > 3) {
        ranking_add_line(&result, "ERR ARGS");
        return result;
    }
    int limit = 0;
    if (!parser_parse_positive(tokens[1], &limit)) {
        ranking_add_line(&result, "ERR TROOPS");
        return result;
    }
    const char *owner = "";
    int has_owner = 0;
    if (count == 3) {
        owner = tokens[2];
        if (!parser_is_ident(owner)) {
            ranking_add_line(&result, "ERR OWNER");
            return result;
        }
        has_owner = 1;
    }
    Province *rows[MAX_PROVINCES];
    int row_count = ranking_collect(world, limit, owner, has_owner, rows);
    for (int index = 0; index < row_count; index += 1) {
        char line[LINE_LEN];
        snprintf(line, sizeof(line), "RANK %d %d %d", index + 1,
                 rows[index]->id, ranking_score(rows[index]));
        ranking_add_line(&result, line);
    }
    char stats[LINE_LEN];
    analytics_stats_line(world, owner, has_owner, stats);
    ranking_add_line(&result, stats);
    result.ok = 1;
    return result;
}
