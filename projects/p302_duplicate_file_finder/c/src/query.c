#include "app.h"

static int compare_files(const void *left_ptr, const void *right_ptr) {
    const FileItem *left = (const FileItem *)left_ptr;
    const FileItem *right = (const FileItem *)right_ptr;
    if (left->size < right->size) {
        return 1;
    }
    if (left->size > right->size) {
        return -1;
    }
    int order = strcmp(left->name, right->name);
    if (order != 0) {
        return order;
    }
    if (left->id < right->id) {
        return -1;
    }
    if (left->id > right->id) {
        return 1;
    }
    return 0;
}

void sort_files(FileItem *files, size_t count) {
    if (count > 1) {
        qsort(files, count, sizeof(FileItem), compare_files);
    }
}

void print_list(FileStore *store, long long minimum, long long maximum) {
    if (store->count == 0) {
        printf("FILES 0 bytes=0\n");
        return;
    }
    FileItem *selected = malloc(store->count * sizeof(FileItem));
    if (selected == NULL) {
        return;
    }
    size_t count = 0;
    for (size_t index = 0; index < store->count; index++) {
        FileItem item = store->files[index];
        if (item.size < minimum) {
            continue;
        }
        if (item.size > maximum) {
            continue;
        }
        selected[count] = item;
        count++;
    }
    sort_files(selected, count);
    long long total = 0;
    for (size_t index = 0; index < count; index++) {
        total += selected[index].size;
    }
    printf("FILES %zu bytes=%lld\n", count, total);
    for (size_t index = 0; index < count; index++) {
        FileItem *item = &selected[index];
        printf("FILE %d %s %lld %s %s\n", item->id, item->name, item->size, item->hash, item->dir);
    }
    free(selected);
}
