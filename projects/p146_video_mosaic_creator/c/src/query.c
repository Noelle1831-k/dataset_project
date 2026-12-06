#include "app.h"

long long effective_ms(const Clip *clip) {
    long long numerator = clip->duration_ms * 10000LL;
    return (numerator + clip->speed_bp - 1LL) / clip->speed_bp;
}

static int clip_compare(const void *left_value, const void *right_value) {
    const Clip *left = (const Clip *)left_value;
    const Clip *right = (const Clip *)right_value;
    if (left->cell != right->cell) {
        return left->cell < right->cell ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

int query_report(Store *store, const char *pid, const char *field,
                 int low, int high, Err *err) {
    Project *project = find_project(store, pid);
    if (project == NULL) {
        return fail(err, "NOT_FOUND");
    }
    Clip chosen[MAX_CLIPS];
    int total = 0;
    int all_count = 0;
    int index = 0;
    while (index < store->clip_count) {
        Clip *clip = &store->clips[index];
        if (clip->active && strcmp(clip->project_id, pid) == 0) {
            all_count += 1;
            int value = clip->cell;
            if (strcmp(field, "duration") == 0) {
                value = (int)clip->duration_ms;
            } else if (strcmp(field, "speed") == 0) {
                value = (int)clip->speed_bp;
            }
            bool in_range = field[0] == '\0' || (value >= low && value <= high);
            if (in_range) {
                chosen[total] = *clip;
                total += 1;
            }
        }
        index += 1;
    }
    qsort(chosen, (size_t)total, sizeof(Clip), clip_compare);
    int cells = cell_count(project);
    int coverage = all_count * 10000 / cells;
    printf("PROJECT %s %d %d %d %d %d\n", pid, project->rows, project->cols,
           all_count, all_count, coverage);
    index = 0;
    while (index < total) {
        Clip *clip = &chosen[index];
        printf("CLIP %s %d %lld %lld %lld\n", clip->id, clip->cell,
               clip->duration_ms, clip->speed_bp, effective_ms(clip));
        index += 1;
    }
    printf("END %d\n", total);
    return 1;
}
