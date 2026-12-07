#include "common.h"

static bool rank_before(const Device *left, const Device *right) {
    if (left->risk != right->risk) return left->risk > right->risk;
    if (left->score != right->score) return left->score > right->score;
    return strcmp(left->id, right->id) < 0;
}

static const char *report_options(char tokens[][MAX_TOKEN], int count,
                                  const char **mode, int64_t *top) {
    OptionList options;
    if (lex_options(tokens, count, &options) != ST_OK) return "BAD_OPTION";
    *mode = "summary";
    *top = 5;
    for (int index = 0; index < options.count; index++) {
        const char *key = options.items[index].key;
        if (strcmp(key, "mode") == 0) {
            *mode = options.items[index].value;
        } else if (strcmp(key, "top") == 0) {
            if (lex_parse_int(options.items[index].value, 1, 20, top) != ST_OK)
                return "BAD_OPTION";
        } else {
            return "BAD_OPTION";
        }
    }
    if (strcmp(*mode, "summary") != 0 && strcmp(*mode, "leaderboard") != 0)
        return "BAD_OPTION";
    if (strcmp(*mode, "summary") == 0 && lex_option(&options, "top") != NULL)
        return "BAD_OPTION";
    return NULL;
}

static void print_summary(Registry *registry) {
    int count = reg_size(registry);
    int64_t *scores = NULL;
    int64_t risk_total = 0;
    if (count > 0) {
        scores = malloc((size_t)count * sizeof(int64_t));
        if (scores == NULL) count = 0;
    }
    for (int index = 0; index < count; index++) {
        scores[index] = registry->items[index].score;
        risk_total += registry->items[index].risk;
    }
    for (int index = 1; index < count; index++) {
        const int64_t current = scores[index];
        int move = index - 1;
        while (move >= 0 && scores[move] > current) {
            scores[move + 1] = scores[move];
            move--;
        }
        scores[move + 1] = current;
    }
    int64_t total = 0;
    for (int index = 0; index < count; index++) total += scores[index];
    int64_t avg = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    if (count > 0) {
        avg = total / count;
        if (count % 2 == 1) {
            median = scores[count / 2];
        } else {
            median = (scores[count / 2 - 1] + scores[count / 2]) / 2;
        }
        p90 = scores[((int64_t)(count - 1) * 90) / 100];
    }
    const StatusCounts statuses = reg_status_counts(registry);
    printf("OK REPORT count=%d active=%" PRId64 " quarantined=%" PRId64
           " offline=%" PRId64 " avg=%" PRId64 " median=%" PRId64
           " p90=%" PRId64 " risk=%" PRId64 "\n", count, statuses.active,
           statuses.quarantined, statuses.offline, avg, median, p90, risk_total);
    free(scores);
}

static void print_leaderboard(Registry *registry, int64_t top) {
    const int count = reg_size(registry);
    Device *ranked = NULL;
    if (count > 0) {
        ranked = malloc((size_t)count * sizeof(Device));
        if (ranked == NULL) top = 0;
    }
    for (int index = 0; index < count; index++) ranked[index] = registry->items[index];
    for (int index = 1; index < count; index++) {
        const Device current = ranked[index];
        int move = index - 1;
        while (move >= 0 && rank_before(&current, &ranked[move])) {
            ranked[move + 1] = ranked[move];
            move--;
        }
        ranked[move + 1] = current;
    }
    int64_t shown = top < count ? top : count;
    if (count > 0 && ranked == NULL) shown = 0;
    printf("OK REPORT count=%" PRId64 " mode=leaderboard\n", shown);
    for (int64_t index = 0; index < shown; index++) {
        const Device *device = &ranked[index];
        printf("RANK pos=%" PRId64 " id=%s score=%" PRId64 " risk=%" PRId64
               " status=%s\n", index + 1, device->id, device->score,
               device->risk, device->status);
    }
    free(ranked);
}

const char *met_handle(Registry *registry, char tokens[][MAX_TOKEN], int count) {
    const char *mode = NULL;
    int64_t top = 0;
    const char *error = report_options(tokens, count, &mode, &top);
    if (error != NULL) return error;
    if (strcmp(mode, "summary") == 0) {
        print_summary(registry);
    } else {
        print_leaderboard(registry, top);
    }
    return NULL;
}
