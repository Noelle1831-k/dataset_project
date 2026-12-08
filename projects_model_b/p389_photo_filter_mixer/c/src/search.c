#include "common.h"

void srch_run(Registry *registry, const char *category, int64_t minimum_bp) {
    const Filter *selected[FILTER_MAX];
    int count = 0;
    for (int i = 0; i < registry->filter_count; ++i) {
        const Filter *preset = &registry->filters[i];
        bool category_ok = strcmp(category, "ALL") == 0
            || strcmp(preset->category, category) == 0;
        if (category_ok && preset->strength_bp >= minimum_bp) {
            selected[count] = preset;
            count += 1;
        }
    }
    for (int i = 1; i < count; ++i) {
        const Filter *key = selected[i];
        int j = i - 1;
        while (j >= 0) {
            bool after = selected[j]->strength_bp < key->strength_bp;
            bool tie_after = selected[j]->strength_bp == key->strength_bp
                && strcmp(selected[j]->filter_id, key->filter_id) > 0;
            if (!after && !tie_after) {
                break;
            }
            selected[j + 1] = selected[j];
            --j;
        }
        selected[j + 1] = key;
    }
    int64_t strengths[FILTER_MAX];
    for (int i = 0; i < count; ++i) {
        strengths[i] = selected[i]->strength_bp;
    }
    met_print_search_header(count, strengths);
    if (count == 0) {
        printf("EMPTY\n");
        return;
    }
    for (int i = 0; i < count; ++i) {
        met_print_filter(selected[i], reg_usage(registry, selected[i]->filter_id));
    }
}
