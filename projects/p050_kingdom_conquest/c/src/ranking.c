#include "app.h"

int target_score(const Target *target) {
    return target->loot * 100 / (target->defense + 1);
}

int collect_rows(Kingdom *k, Target *rows) {
    int count = 0;
    int index;
    for (index = 0; index < TARGET_COUNT; index += 1) {
        if (!k->targets[index].conquered) {
            rows[count] = k->targets[index];
            count += 1;
        }
    }
    return count;
}

void sort_rows(Target *rows, int n) {
    int i;
    int j;
    for (i = 1; i < n; i += 1) {
        Target pivot = rows[i];
        j = i - 1;
        while (j >= 0) {
            int left_score = target_score(&rows[j]);
            int pivot_score = target_score(&pivot);
            int should_shift;
            if (left_score < pivot_score) {
                should_shift = 1;
            } else if (left_score == pivot_score && rows[j].id > pivot.id) {
                should_shift = 1;
            } else {
                should_shift = 0;
            }
            if (!should_shift) {
                break;
            }
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = pivot;
    }
}

void ranking_rank(Kingdom *k, int limit) {
    Target rows[TARGET_COUNT];
    int count = collect_rows(k, rows);
    int position = 1;
    sort_rows(rows, count);
    if (count == 0) {
        printf("RANK EMPTY\n");
        return;
    }
    while (position <= limit && position <= count) {
        Target *row = &rows[position - 1];
        printf("RANK %d id=%d name=%s score=%d loot=%d defense=%d\n",
               position, row->id, row->name,
               target_score(row), row->loot, row->defense);
        position += 1;
    }
}
