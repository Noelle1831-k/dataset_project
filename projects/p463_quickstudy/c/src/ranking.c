#include "app.h"

int ranking_score(const Item *record) {
    int bonus = (600 - record->minutes) / 10;
    return record->rating * 100 + bonus;
}

static int compare_ranked(const void *left, const void *right) {
    const Item *left_item = (const Item *)left;
    const Item *right_item = (const Item *)right;
    int left_score = ranking_score(left_item);
    int right_score = ranking_score(right_item);
    if (left_score != right_score) {
        return right_score - left_score;
    }
    return strcmp(left_item->id, right_item->id);
}

void ranking_top(const char *payload) {
    int limit = 0;
    if (!parse_integer(payload, &limit) || limit < 1 || limit > 100) {
        printf("ERR INVALID_LIMIT\n");
        return;
    }
    int total = store_count();
    int count = limit < total ? limit : total;
    printf("TOP %d\n", count);
    if (total == 0) {
        return;
    }
    Item *records = (Item *)malloc((size_t)total * sizeof(Item));
    if (records == NULL) {
        return;
    }
    for (int index = 0; index < total; index += 1) {
        records[index] = g_store.items[index];
    }
    qsort(records, (size_t)total, sizeof(Item), compare_ranked);
    for (int index = 0; index < count; index += 1) {
        printf("R %d|%s|%d\n", index + 1, records[index].id, ranking_score(&records[index]));
    }
    free(records);
}

int ranking_plan_compare(const void *left, const void *right) {
    const Item *left_item = (const Item *)left;
    const Item *right_item = (const Item *)right;
    int cross_left = left_item->rating * right_item->minutes;
    int cross_right = right_item->rating * left_item->minutes;
    if (cross_left != cross_right) {
        return cross_left > cross_right ? -1 : 1;
    }
    if (left_item->rating != right_item->rating) {
        return left_item->rating > right_item->rating ? -1 : 1;
    }
    if (left_item->minutes != right_item->minutes) {
        return left_item->minutes < right_item->minutes ? -1 : 1;
    }
    return strcmp(left_item->id, right_item->id);
}

void ranking_plan(const char *payload) {
    char buffer[768];
    snprintf(buffer, sizeof(buffer), "%s", payload);
    char *fields[8];
    int field_count = split_fields(buffer, fields, 8);
    if (field_count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_category(fields[0])) {
        printf("ERR INVALID_CATEGORY\n");
        return;
    }
    char category[31];
    size_t index = 0;
    while (fields[0][index] != '\0' && index + 1 < sizeof(category)) {
        category[index] = (char)tolower((unsigned char)fields[0][index]);
        index += 1;
    }
    category[index] = '\0';
    int budget = 0;
    if (!parse_integer(fields[1], &budget) || budget < 1 || budget > 10000) {
        printf("ERR INVALID_BUDGET\n");
        return;
    }
    int total = store_count();
    Item *candidates = NULL;
    if (total > 0) {
        candidates = (Item *)malloc((size_t)total * sizeof(Item));
        if (candidates == NULL) {
            printf("ERR LIMIT\n");
            return;
        }
    }
    int candidate_count = 0;
    for (int item_index = 0; item_index < total; item_index += 1) {
        if (strcmp(g_store.items[item_index].category, category) == 0) {
            candidates[candidate_count] = g_store.items[item_index];
            candidate_count += 1;
        }
    }
    qsort(candidates, (size_t)candidate_count, sizeof(Item), ranking_plan_compare);
    Item *selected = NULL;
    if (candidate_count > 0) {
        selected = (Item *)malloc((size_t)candidate_count * sizeof(Item));
        if (selected == NULL) {
            free(candidates);
            printf("ERR LIMIT\n");
            return;
        }
    }
    int selected_count = 0;
    int remaining = budget;
    int total_minutes = 0;
    int total_rating = 0;
    for (int item_index = 0; item_index < candidate_count; item_index += 1) {
        if (candidates[item_index].minutes <= remaining) {
            selected[selected_count] = candidates[item_index];
            selected_count += 1;
            remaining -= candidates[item_index].minutes;
            total_minutes += candidates[item_index].minutes;
            total_rating += candidates[item_index].rating;
        }
    }
    printf("PLAN %s|%d|%d|%d\n", category, selected_count, total_minutes, total_rating);
    for (int item_index = 0; item_index < selected_count; item_index += 1) {
        printf("P %s|%d|%d\n", selected[item_index].id, selected[item_index].minutes,
               selected[item_index].rating);
    }
    free(selected);
    free(candidates);
}
