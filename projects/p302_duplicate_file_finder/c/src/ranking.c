#include "app.h"

static int compare_groups(const void *left_ptr, const void *right_ptr) {
    const DuplicateGroup *left = (const DuplicateGroup *)left_ptr;
    const DuplicateGroup *right = (const DuplicateGroup *)right_ptr;
    if (left->wasted != right->wasted) {
        return left->wasted > right->wasted ? -1 : 1;
    }
    return strcmp(left->key, right->key);
}

static int compare_ids(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static bool group_add_id(DuplicateGroup *group, int id) {
    if (group->count == group->ids_cap) {
        size_t capacity = group->ids_cap == 0 ? 4 : group->ids_cap * 2;
        int *grown = realloc(group->ids, capacity * sizeof(int));
        if (grown == NULL) {
            return false;
        }
        group->ids = grown;
        group->ids_cap = capacity;
    }
    group->ids[group->count] = id;
    group->count++;
    return true;
}

size_t group_duplicates(const FileItem *files, size_t count, const char *kind, DuplicateGroup *groups, size_t capacity) {
    size_t used = 0;
    for (size_t index = 0; index < count; index++) {
        char key[KEY_CAP];
        if (strcmp(kind, "content") == 0) {
            snprintf(key, sizeof(key), "%lld:%s", files[index].size, files[index].hash);
        } else if (strcmp(kind, "name") == 0) {
            snprintf(key, sizeof(key), "%s", files[index].name);
        } else {
            snprintf(key, sizeof(key), "%lld", files[index].size);
        }
        size_t slot = used;
        for (size_t probe = 0; probe < used; probe++) {
            if (strcmp(groups[probe].key, key) == 0) {
                slot = probe;
                break;
            }
        }
        if (slot == used) {
            if (used >= capacity) {
                continue;
            }
            memset(&groups[used], 0, sizeof(DuplicateGroup));
            snprintf(groups[used].key, sizeof(groups[used].key), "%s", key);
            used++;
        }
        DuplicateGroup *group = &groups[slot];
        if (!group_add_id(group, files[index].id)) {
            continue;
        }
        group->total += files[index].size;
        if (files[index].size > group->largest) {
            group->largest = files[index].size;
        }
        group->wasted = group->total - group->largest;
    }
    size_t kept = 0;
    for (size_t index = 0; index < used; index++) {
        if (groups[index].count < 2) {
            free(groups[index].ids);
            groups[index].ids = NULL;
            continue;
        }
        groups[index].wasted = groups[index].total - groups[index].largest;
        if (kept != index) {
            groups[kept] = groups[index];
        }
        kept++;
    }
    if (kept > 1) {
        qsort(groups, kept, sizeof(DuplicateGroup), compare_groups);
    }
    return kept;
}

void print_duplicates(const FileItem *files, size_t count, const char *kind) {
    if (count == 0) {
        printf("GROUPS 0 wasted=0\n");
        return;
    }
    DuplicateGroup *groups = malloc(count * sizeof(DuplicateGroup));
    if (groups == NULL) {
        return;
    }
    size_t used = group_duplicates(files, count, kind, groups, count);
    long long wasted = 0;
    for (size_t index = 0; index < used; index++) {
        wasted += groups[index].wasted;
    }
    printf("GROUPS %zu wasted=%lld\n", used, wasted);
    for (size_t index = 0; index < used; index++) {
        DuplicateGroup *group = &groups[index];
        qsort(group->ids, group->count, sizeof(int), compare_ids);
        printf("GROUP %s files=%zu wasted=%lld\n", group->key, group->count, group->wasted);
        printf("MEMBERS");
        for (size_t member = 0; member < group->count; member++) {
            printf(" %d", group->ids[member]);
        }
        printf("\n");
        free(group->ids);
    }
    free(groups);
}
