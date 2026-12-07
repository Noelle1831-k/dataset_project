#include "app.h"

typedef struct {
    int negskill;
    int load;
    char did[ID_LIMIT + 1];
} Candidate;

static int cmp_candidate(const void *left, const void *right)
{
    const Candidate *a = (const Candidate *)left;
    const Candidate *b = (const Candidate *)right;
    if (a->negskill != b->negskill) {
        return a->negskill < b->negskill ? -1 : 1;
    }
    if (a->load != b->load) {
        return a->load < b->load ? -1 : 1;
    }
    return strcmp(a->did, b->did);
}

static int cmp_top(const void *left, const void *right)
{
    Dev *const *a = (Dev *const *)left;
    Dev *const *b = (Dev *const *)right;
    if ((*a)->commits != (*b)->commits) {
        return (*a)->commits > (*b)->commits ? -1 : 1;
    }
    if ((*a)->lines_changed != (*b)->lines_changed) {
        return (*a)->lines_changed > (*b)->lines_changed ? -1 : 1;
    }
    return strcmp((*a)->did, (*b)->did);
}

void handle_review(Store *store, char **tokens, int ntok)
{
    const char *fid;
    CodeFile *item;
    Candidate pool[MAX_DEVS];
    int npool = 0;
    int idx;
    if (ntok != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    fid = tokens[1];
    if (!valid_id(fid)) {
        printf("ERR ARG\n");
        return;
    }
    item = find_file(store, fid);
    if (item == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    for (idx = 0; idx < store->ndev; idx++) {
        Dev *dev = &store->devs[idx];
        if (strcmp(dev->did, item->owner) == 0) {
            continue;
        }
        if (item->locked && strcmp(dev->did, item->lock) == 0) {
            continue;
        }
        pool[npool].negskill = -dev->skill;
        pool[npool].load = lock_load(store, dev->did);
        strcpy(pool[npool].did, dev->did);
        npool += 1;
    }
    qsort(pool, (size_t)npool, sizeof(Candidate), cmp_candidate);
    if (npool == 0) {
        printf("ERR NOCAND\n");
        return;
    }
    printf("REVIEW %s %s %s\n", fid, pool[0].did,
           npool > 1 ? pool[1].did : "-");
}

void handle_top(Store *store, char **tokens, int ntok)
{
    long long limit;
    Dev *ranked[MAX_DEVS];
    int idx;
    int shown;
    int rank;
    if (ntok != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!in_range(tokens[1], 1, 50, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    for (idx = 0; idx < store->ndev; idx++) {
        ranked[idx] = &store->devs[idx];
    }
    qsort(ranked, (size_t)store->ndev, sizeof(Dev *), cmp_top);
    shown = store->ndev;
    if (limit < shown) {
        shown = (int)limit;
    }
    printf("TOP %d\n", shown);
    for (rank = 0; rank < shown; rank++) {
        Dev *dev = ranked[rank];
        printf("T %d %s %lld %lld %d\n", rank + 1, dev->did,
               dev->commits, dev->lines_changed, dev->skill);
    }
}
