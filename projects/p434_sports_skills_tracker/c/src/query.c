#include "app.h"

static int id_compare(const void *lhs, const void *rhs) {
    const Skill *left = *(const Skill *const *)lhs;
    const Skill *right = *(const Skill *const *)rhs;
    return strcmp(left->sid, right->sid);
}

void query_list(Store *store, const char *category) {
    Skill *pool[MAX_SKILLS];
    int n = store_collect(store, category, pool, MAX_SKILLS);
    int i;
    qsort(pool, (size_t)n, sizeof(Skill *), id_compare);
    for (i = 0; i < n; i++) {
        printf("L %s %s %d %d %s\n", pool[i]->sid, pool[i]->category, pool[i]->difficulty,
               progress_of(pool[i]), skill_status_name(pool[i]));
    }
    printf("END LIST %d\n", n);
}

void query_search(Store *store, const char *term) {
    Skill *pool[MAX_SKILLS];
    int n = store_collect(store, NULL, pool, MAX_SKILLS);
    int matches = 0;
    int i;
    qsort(pool, (size_t)n, sizeof(Skill *), id_compare);
    for (i = 0; i < n; i++) {
        if (strstr(pool[i]->name, term) != NULL || strstr(pool[i]->category, term) != NULL) {
            printf("S %s %s %s\n", pool[i]->sid, pool[i]->name, pool[i]->category);
            matches += 1;
        }
    }
    printf("END SEARCH %d\n", matches);
}
