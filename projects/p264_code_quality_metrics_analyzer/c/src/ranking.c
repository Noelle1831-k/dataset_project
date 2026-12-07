#include "app.h"

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const Item *left = *(const Item *const *)left_ptr;
    const Item *right = *(const Item *const *)right_ptr;
    int left_score = calc_score(left);
    int right_score = calc_score(right);
    if (left_score != right_score) {
        return right_score - left_score;
    }
    if (left->cx != right->cx) {
        return left->cx - right->cx;
    }
    return strcmp(left->ident, right->ident);
}

int rank_items(const Item *items[], int count, int limit) {
    qsort((void *)items, (size_t)count, sizeof(Item *), compare_rank);
    if (count > limit) {
        return limit;
    }
    return count;
}

void rank_line(int position, const Item *item, char *out, size_t cap) {
    int score = calc_score(item);
    snprintf(out, cap, "#%d %s score=%d grade=%s", position, item->ident, score, grade_of(score));
}

static int trial_gain(const Item *item, const char *field, int value) {
    Item trial = *item;
    int base = calc_score(item);
    if (strcmp(field, "cx") == 0) {
        trial.cx = value;
    } else if (strcmp(field, "dup") == 0) {
        trial.dup = value;
    } else if (strcmp(field, "cov") == 0) {
        trial.cov = value;
    } else {
        trial.style = value;
    }
    return calc_score(&trial) - base;
}

static int compare_tip(const void *left_ptr, const void *right_ptr) {
    const Tip *left = (const Tip *)left_ptr;
    const Tip *right = (const Tip *)right_ptr;
    if (left->gain != right->gain) {
        return right->gain - left->gain;
    }
    return strcmp(left->action, right->action);
}

int recommendations(const Item *item, Tip *tips, int max) {
    Tip candidates[4];
    int raised = item->cov + 1000;
    if (raised > SCORE_SPAN) {
        raised = SCORE_SPAN;
    }
    snprintf(candidates[0].action, FIELD_LEN, "SPLIT_MODULE");
    candidates[0].gain = trial_gain(item, "cx", item->cx / 2);
    snprintf(candidates[1].action, FIELD_LEN, "DEDUPE");
    candidates[1].gain = trial_gain(item, "dup", item->dup - item->dup / 4);
    snprintf(candidates[2].action, FIELD_LEN, "ADD_TESTS");
    candidates[2].gain = trial_gain(item, "cov", raised);
    snprintf(candidates[3].action, FIELD_LEN, "FIX_STYLE");
    candidates[3].gain = trial_gain(item, "style", 0);
    int used = 0;
    int index = 0;
    while (index < 4 && used < max) {
        if (candidates[index].gain > 0) {
            tips[used] = candidates[index];
            used += 1;
        }
        index += 1;
    }
    if (used == 0 && max > 0) {
        snprintf(tips[0].action, FIELD_LEN, "MAINTAIN");
        tips[0].gain = 0;
        return 1;
    }
    qsort((void *)tips, (size_t)used, sizeof(Tip), compare_tip);
    return used;
}

void print_rank(const Store *store, const Tokens *args) {
    if (args->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int limit = 0;
    if (!parse_bounded(args->tok[0], 1, MAX_MODULES, &limit)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    const Item *all[MAX_MODULES];
    int total = store_all(store, all, MAX_MODULES);
    int shown = rank_items(all, total, limit);
    printf("RANK %d\n", shown);
    int index = 0;
    while (index < shown) {
        char line[128];
        rank_line(index + 1, all[index], line, sizeof(line));
        printf("%s\n", line);
        index += 1;
    }
}

void print_recommend(const Store *store, const Tokens *args) {
    if (args->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *ident = args->tok[0];
    if (!valid_ident(ident)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    const Item *item = store_find(store, ident);
    if (item == NULL) {
        printf("ERR NO_ENTITY\n");
        return;
    }
    Tip tips[4];
    int count = recommendations(item, tips, 4);
    printf("RECOMMEND %s %d\n", ident, count);
    int index = 0;
    while (index < count) {
        printf("- %s gain=%d\n", tips[index].action, tips[index].gain);
        index += 1;
    }
}
