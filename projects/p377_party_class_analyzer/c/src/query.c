#include "app.h"

int select_by_role(ClassItem *items[], int count, const char *role, ClassItem *out[]) {
    int total = 0;
    for (int index = 0; index < count; index += 1) {
        if (strcmp(items[index]->role, role) == 0) {
            out[total] = items[index];
            total += 1;
        }
    }
    return total;
}

void format_class(const ClassItem *item, char *buffer, size_t size) {
    snprintf(buffer, size, "CLASS %s %s %s %d %d %d %d %d",
             item->cid, item->name, item->role,
             item->atk, item->dfn, item->util, item->cost, class_score(item));
}

void query_role(Store *store, const char *role) {
    ClassItem *items[MAX_CLASSES];
    int count = 0;
    sorted_classes(store, items, &count);
    ClassItem *selected[MAX_CLASSES];
    int selected_count = select_by_role(items, count, role, selected);
    printf("QUERY role=%s count=%d\n", role, selected_count);
    char buffer[256];
    for (int index = 0; index < selected_count; index += 1) {
        format_class(selected[index], buffer, sizeof(buffer));
        printf("%s\n", buffer);
    }
}
