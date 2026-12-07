#include "common.h"

static int compare_ints(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    return (left > right) - (left < right);
}

StatusCode met_report(Registry *registry, const Parsed *parsed) {
    const char *allowed[] = {"user", "scope"};
    StatusCode status = lex_require(parsed, NULL, 0, allowed, 2);
    if (status != ST_OK) return status;
    Pair *user_pair = lex_pair(parsed, "user");
    if (user_pair != NULL) {
        if (parsed->npairs != 1) return ST_SYNTAX;
        char uid[17];
        status = lex_user(user_pair->value, uid);
        if (status != ST_OK) return status;
        User *user = reg_find(registry, uid);
        if (user == NULL) return ST_NOT_FOUND;
        printf("REPORT user=%s score=%d duration=%d quality=%d advice=%s\n", uid,
               dom_score(user), dom_duration(user->bed, user->wake), user->quality, dom_advice(user));
        return ST_OK;
    }
    Pair *scope = lex_pair(parsed, "scope");
    if (scope == NULL || strcmp(scope->value, "all") != 0) return ST_SYNTAX;
    if (registry->nusers == 0) return ST_EMPTY;
    int scores[MAX_USERS];
    for (int i = 0; i < registry->nusers; ++i) scores[i] = dom_score(&registry->users[i]);
    qsort(scores, (size_t)registry->nusers, sizeof(int), compare_ints);
    int64_t total = 0;
    for (int i = 0; i < registry->nusers; ++i) total += scores[i];
    int mean = (int)(total / registry->nusers);
    int middle = registry->nusers / 2;
    int median = registry->nusers % 2 == 1 ? scores[middle] : (scores[middle - 1] + scores[middle]) / 2;
    int p90 = scores[(registry->nusers - 1) * 90 / 100];
    int outliers = 0;
    for (int i = 0; i < registry->nusers; ++i) {
        if (abs(scores[i] - mean) >= 20) outliers += 1;
    }
    printf("REPORT users=%d logs=%d mean=%d median=%d p90=%d outliers=%d\n", registry->nusers,
           registry->nlogs, mean, median, p90, outliers);
    return ST_OK;
}
