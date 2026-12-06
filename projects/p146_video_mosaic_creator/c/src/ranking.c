#include "app.h"

int comes_before(const Clip *left, const Clip *right) {
    long long left_eff = effective_ms(left);
    long long right_eff = effective_ms(right);
    if (left_eff != right_eff) {
        return left_eff > right_eff;
    }
    if (left->cell != right->cell) {
        return left->cell < right->cell;
    }
    return strcmp(left->id, right->id) < 0;
}

int rank_report(Store *store, const char *pid, int limit, Err *err) {
    Project *project = find_project(store, pid);
    if (project == NULL) {
        return fail(err, "NOT_FOUND");
    }
    Clip ordered[MAX_CLIPS];
    int total = 0;
    int index = 0;
    while (index < store->clip_count) {
        Clip *clip = &store->clips[index];
        if (clip->active && strcmp(clip->project_id, pid) == 0) {
            ordered[total] = *clip;
            total += 1;
        }
        index += 1;
    }
    index = 1;
    while (index < total) {
        Clip current = ordered[index];
        int cursor = index - 1;
        while (cursor >= 0 && comes_before(&current, &ordered[cursor])) {
            ordered[cursor + 1] = ordered[cursor];
            cursor -= 1;
        }
        ordered[cursor + 1] = current;
        index += 1;
    }
    int count = limit < total ? limit : total;
    printf("RANK %s %d\n", pid, count);
    index = 0;
    while (index < count) {
        Clip *clip = &ordered[index];
        printf("%d %s %lld %d\n", index + 1, clip->id, effective_ms(clip), clip->cell);
        index += 1;
    }
    printf("END %d\n", count);
    return 1;
}
