#include "app.h"

int cmp_cat_name(const void *a, const void *b) {
    const CategoryStat *ca = *(const CategoryStat *const *)a;
    const CategoryStat *cb = *(const CategoryStat *const *)b;
    return strcmp(ca->category, cb->category);
}

int cmp_cat_top(const void *a, const void *b) {
    const CategoryStat *ca = *(const CategoryStat *const *)a;
    const CategoryStat *cb = *(const CategoryStat *const *)b;
    if (ca->spent != cb->spent) {
        return (ca->spent > cb->spent) ? -1 : 1;
    }
    return strcmp(ca->category, cb->category);
}

void cmd_top_categories(LedgerStore *eng, int64_t k) {
    CategoryStat **ptrs = eng->cat_len ? malloc(eng->cat_len * sizeof(CategoryStat *)) : NULL;
    size_t cnt = 0;
    for (size_t i = 0; i < eng->cat_len; i++) {
        if (eng->cats[i].spent > 0) {
            ptrs[cnt] = &eng->cats[i];
            cnt += 1;
        }
    }
    if (cnt == 0) {
        puts("EMPTY");
        free(ptrs);
        return;
    }
    qsort(ptrs, cnt, sizeof(CategoryStat *), cmp_cat_top);
    size_t lim = ((size_t)k < cnt) ? (size_t)k : cnt;
    for (size_t i = 0; i < lim; i++) {
        printf("TOP %zu %s %" PRId64 "\n", i + 1, ptrs[i]->category, ptrs[i]->spent);
    }
    free(ptrs);
}
