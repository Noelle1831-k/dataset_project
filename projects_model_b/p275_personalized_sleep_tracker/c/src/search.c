#include "common.h"

static int sort_mode;
static int sort_descending;

static int user_order(const User *left, const User *right) {
    return strcmp(left->uid, right->uid);
}

static int compare_users(const void *left_ptr, const void *right_ptr) {
    const User *left = (const User *)left_ptr;
    const User *right = (const User *)right_ptr;
    int difference;
    if (sort_mode == 3) {
        difference = user_order(left, right);
        return sort_descending ? -difference : difference;
    }
    if (sort_mode == 0) difference = dom_score(left) - dom_score(right);
    else if (sort_mode == 1) difference = left->quality - right->quality;
    else difference = dom_duration(left->bed, left->wake) - dom_duration(right->bed, right->wake);
    if (sort_descending) difference = -difference;
    if (difference != 0) return difference;
    return user_order(left, right);
}

StatusCode srch_query(Registry *registry, const Parsed *parsed) {
    const char *allowed[] = {"user", "scope", "sort", "order", "limit", "min_quality", "max_caffeine"};
    StatusCode status = lex_require(parsed, NULL, 0, allowed, 7);
    if (status != ST_OK) return status;
    Pair *user_pair = lex_pair(parsed, "user");
    if (user_pair != NULL) {
        if (parsed->npairs != 1) return ST_SYNTAX;
        char uid[17];
        status = lex_user(user_pair->value, uid);
        if (status != ST_OK) return status;
        User *user = reg_find(registry, uid);
        if (user == NULL) return ST_NOT_FOUND;
        char bed[5], wake[5];
        dom_hhmm_text(user->bed, bed);
        dom_hhmm_text(user->wake, wake);
        printf("USER user=%s bed=%s wake=%s goal=%d logs=%d score=%d duration=%d "
               "quality=%d caffeine=%d exercise=%d advice=%s\n", uid, bed, wake, user->goal,
               user->logs, dom_score(user), dom_duration(user->bed, user->wake), user->quality,
               user->caffeine, user->exercise, dom_advice(user));
        return ST_OK;
    }
    Pair *scope = lex_pair(parsed, "scope");
    if (scope == NULL || strcmp(scope->value, "all") != 0) return ST_SYNTAX;
    Pair *sort_pair = lex_pair(parsed, "sort");
    Pair *order_pair = lex_pair(parsed, "order");
    const char *sort_key = sort_pair == NULL ? "score" : sort_pair->value;
    const char *order = order_pair == NULL ? "desc" : order_pair->value;
    if (strcmp(sort_key, "score") == 0) sort_mode = 0;
    else if (strcmp(sort_key, "quality") == 0) sort_mode = 1;
    else if (strcmp(sort_key, "duration") == 0) sort_mode = 2;
    else if (strcmp(sort_key, "user") == 0) sort_mode = 3;
    else return ST_FIELD;
    if (strcmp(order, "asc") == 0) sort_descending = 0;
    else if (strcmp(order, "desc") == 0) sort_descending = 1;
    else return ST_FIELD;
    int64_t limit, min_quality, max_caffeine;
    Pair *value = lex_pair(parsed, "limit");
    status = lex_range(value == NULL ? "10" : value->value, 1, 50, &limit);
    if (status != ST_OK) return status;
    value = lex_pair(parsed, "min_quality");
    status = lex_range(value == NULL ? "0" : value->value, 0, 100, &min_quality);
    if (status != ST_OK) return status;
    value = lex_pair(parsed, "max_caffeine");
    status = lex_range(value == NULL ? "10" : value->value, 0, 10, &max_caffeine);
    if (status != ST_OK) return status;
    User selected[MAX_USERS];
    int count = 0;
    for (int i = 0; i < registry->nusers; ++i) {
        User *user = &registry->users[i];
        if (user->quality >= (int)min_quality && user->caffeine <= (int)max_caffeine) {
            selected[count++] = *user;
        }
    }
    if (count == 0) return ST_EMPTY;
    qsort(selected, (size_t)count, sizeof(User), compare_users);
    int shown = count < (int)limit ? count : (int)limit;
    printf("QUERY count=%d\n", shown);
    for (int i = 0; i < shown; ++i) {
        printf("RANK %d user=%s score=%d quality=%d duration=%d\n", i + 1, selected[i].uid,
               dom_score(&selected[i]), selected[i].quality,
               dom_duration(selected[i].bed, selected[i].wake));
    }
    return ST_OK;
}
