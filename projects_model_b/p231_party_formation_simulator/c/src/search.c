#include "common.h"

static int compare_rows(const void *left_raw, const void *right_raw) {
    const RankRow *left = (const RankRow *)left_raw;
    const RankRow *right = (const RankRow *)right_raw;
    int name_order = 0;
    if (left->score != right->score) {
        return left->score < right->score ? 1 : -1;
    }
    if (left->formed_step != right->formed_step) {
        return left->formed_step < right->formed_step ? -1 : 1;
    }
    name_order = strcmp(left->party_id, right->party_id);
    if (name_order < 0) {
        return -1;
    }
    if (name_order > 0) {
        return 1;
    }
    return 0;
}

void srch_rank(const PartyMap *parties, const Registry *reg, int limit,
               RankRow *rows, int *row_count) {
    int party_index = 0;
    int count = 0;
    for (party_index = 0; party_index < parties->party_count; ++party_index) {
        const Party *party = &parties->parties[party_index];
        Hero heroes[MAX_PARTY_MEMBERS];
        ScoreParts parts;
        bool valid = true;
        int member = 0;
        for (member = 0; member < party->member_count; ++member) {
            if (reg_find_const(reg, party->members[member]) == NULL) {
                valid = false;
                break;
            }
            heroes[member] = *reg_find_const(reg, party->members[member]);
        }
        if (!valid) {
            continue;
        }
        met_score_components(heroes, party->member_count, &parts);
        strcpy(rows[count].party_id, party->id);
        rows[count].score = parts.score;
        rows[count].formed_step = party->formed_step;
        rows[count].rank = 0;
        ++count;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rows);
    if (count > limit) {
        count = limit;
    }
    for (party_index = 0; party_index < count; ++party_index) {
        rows[party_index].rank = party_index + 1;
    }
    *row_count = count;
}
