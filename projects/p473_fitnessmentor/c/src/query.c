#include "app.h"

int Compatible(const Member *member, const Exercise *exercise) {
    unsigned bit;
    if (exercise->equip == 0) {
        return 1;
    }
    bit = 1u << ((unsigned)exercise->equip);
    return (member->equip_mask & bit) != 0;
}

int CollectEligible(const Store *st, const Member *member, const Exercise **out, int cap) {
    int count = 0;
    for (int i = 0; i < st->exercise_count; i += 1) {
        if (!Compatible(member, &st->exercises[i])) {
            continue;
        }
        if (count >= cap) {
            break;
        }
        out[count] = &st->exercises[i];
        count += 1;
    }
    return count;
}

int MuscleOf(const Store *st, const char *ex_id) {
    for (int i = 0; i < st->exercise_count; i += 1) {
        if (strcmp(st->exercises[i].id, ex_id) == 0) {
            return st->exercises[i].muscle;
        }
    }
    return -1;
}

int DistinctExercises(const Store *st, const char *member_id) {
    int total = 0;
    for (int i = 0; i < st->session_count; i += 1) {
        int first = 1;
        if (strcmp(st->sessions[i].member, member_id) != 0) {
            continue;
        }
        for (int j = 0; j < i; j += 1) {
            if (strcmp(st->sessions[j].member, member_id) != 0) {
                continue;
            }
            if (strcmp(st->sessions[j].exercise, st->sessions[i].exercise) == 0) {
                first = 0;
                break;
            }
        }
        if (first) {
            total += 1;
        }
    }
    return total;
}
