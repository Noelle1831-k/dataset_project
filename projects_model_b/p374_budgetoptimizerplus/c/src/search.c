#include "common.h"

typedef struct {
    const char *id;
    int64_t score;
} RankRow;

static int category_slot(const User *user, const char *category) {
    for (int i = 0; i < user->nb; i++) {
        if (strcmp(user->bcat[i], category) == 0) return i;
    }
    return -1;
}

static int64_t numeric_field(const User *user, const FilterQuery *query) {
    int slot = category_slot(user, query->category);
    if (slot < 0) return 0;
    return query->sort == SORT_SPENT ? user->bspent[slot] : user->blimit[slot];
}

static const char *text_field(const User *user, const FilterQuery *query) {
    return query->sort == SORT_ID ? user->id : user->name;
}

static int compare_filter(const Registry *reg, int left, int right,
                          const FilterQuery *query) {
    const User *a = &reg->users[left];
    const User *b = &reg->users[right];
    if (query->sort == SORT_SPENT || query->sort == SORT_BUDGET) {
        int64_t av = numeric_field(a, query);
        int64_t bv = numeric_field(b, query);
        if (av != bv) {
            if (query->order == ORDER_ASC) return av < bv ? -1 : 1;
            return av > bv ? -1 : 1;
        }
    } else {
        int cmp = strcmp(text_field(a, query), text_field(b, query));
        if (cmp != 0) {
            return query->order == ORDER_ASC ? cmp : -cmp;
        }
    }
    return strcmp(a->id, b->id);
}

StatusCode srch_filter(Registry *reg, const FilterQuery *query, const char **err) {
    int rows[MAX_USERS];
    int count = 0;
    for (int i = 0; i < reg->count; i++) {
        int slot = category_slot(&reg->users[i], query->category);
        if (slot < 0) continue;
        int64_t spent = reg->users[i].bspent[slot];
        if (spent >= query->minimum && spent <= query->maximum) rows[count++] = i;
    }
    for (int i = 1; i < count; i++) {
        int key = rows[i];
        int j = i - 1;
        while (j >= 0 && compare_filter(reg, rows[j], key, query) > 0) {
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = key;
    }
    printf("FILTER count=%d category=%s\n", count, query->category);
    for (int i = 0; i < count; i++) {
        const User *user = &reg->users[rows[i]];
        int slot = category_slot(user, query->category);
        printf("ITEM id=%s name=%s spent=%" PRId64 " limit=%" PRId64 "\n",
               user->id, user->name, user->bspent[slot], user->blimit[slot]);
    }
    (void)err;
    return ST_OK;
}

static int compare_rank(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->score > b->score) return -1;
    if (a->score < b->score) return 1;
    return strcmp(a->id, b->id);
}

StatusCode srch_top(Registry *reg, const TopQuery *query, const char **err) {
    RankRow rows[MAX_USERS];
    int count = 0;
    for (int i = 0; i < reg->count; i++) {
        const User *user = &reg->users[i];
        int slot = -1;
        if (query->has_category) {
            slot = category_slot(user, query->category);
            if (slot < 0) continue;
        }
        int64_t score = query->has_category ? user->bspent[slot] : reg_total_spent(user);
        rows[count].id = user->id;
        rows[count].score = score;
        count++;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rank);
    int take = query->count < count ? query->count : count;
    printf("TOP count=%d requested=%d category=%s\n", take, query->count,
           query->has_category ? query->category : "ALL");
    for (int i = 0; i < take; i++) {
        printf("RANK pos=%d id=%s spent=%" PRId64 "\n",
               i + 1, rows[i].id, rows[i].score);
    }
    (void)err;
    return ST_OK;
}
