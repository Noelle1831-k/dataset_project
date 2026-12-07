#include "app.h"

int performance_score(const Match *record) {
    int bonus = record->minutes >= 90 ? 50 : record->minutes / 2;
    return record->goals * 300 + record->assists * 180 +
           record->rating * 4 + bonus;
}

static bool comes_first(const Match *left, const Match *right) {
    int left_score = performance_score(left);
    int right_score = performance_score(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    return strcmp(left->id, right->id) < 0;
}

bool rank_matches(const MatchList *matches, int limit, MatchList *ranked) {
    match_list_init(ranked);
    for (size_t index = 0; index < matches->count; ++index) {
        if (!match_list_push(ranked, &matches->items[index])) {
            match_list_free(ranked);
            return false;
        }
    }
    for (size_t index = 1; index < ranked->count; ++index) {
        Match key = ranked->items[index];
        size_t place = index;
        while (place > 0 && comes_first(&key, &ranked->items[place - 1])) {
            ranked->items[place] = ranked->items[place - 1];
            place -= 1;
        }
        ranked->items[place] = key;
    }
    if (limit >= 0 && (size_t)limit < ranked->count) {
        ranked->count = (size_t)limit;
    }
    return true;
}

void best_match(const MatchList *matches, BestMatch *best) {
    memset(best, 0, sizeof(*best));
    for (size_t index = 0; index < matches->count; ++index) {
        int score = performance_score(&matches->items[index]);
        if (!best->found || score > best->score) {
            best->found = true;
            best->record = matches->items[index];
            best->score = score;
        } else if (score == best->score &&
                   strcmp(matches->items[index].id, best->record.id) < 0) {
            best->record = matches->items[index];
        }
    }
}
