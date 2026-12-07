#include "common.h"

static const char *const GOALS[] = {"strength", "endurance", "weight_loss", "mobility"};
static const char *const EQUIPMENTS[] = {"bodyweight", "basic", "gym"};
static const char *const SORTS[] = {"id", "adherence", "load", "weekly"};

static bool allowed_keys(const ParsedLine *line, const char *const *allowed, int count) {
    for (int i = 0; i < line->n_args; ++i) {
        bool found = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(line->args[i].key, allowed[j]) == 0) found = true;
        }
        if (!found) return false;
    }
    return true;
}

static const char *state_of(const User *user) {
    if (!user->plan.exists) return "NONE";
    return user->plan.revision == user->revision ? "ACTIVE" : "STALE";
}

static int64_t metric_value(const User *user, const char *metric) {
    if (strcmp(metric, "adherence") == 0) return user->adherence;
    if (!user->plan.exists) return 0;
    if (strcmp(metric, "load") == 0) return user->plan.total_load;
    return user->plan.weekly_minutes;
}

static int id_compare(const User *left, const User *right) {
    return strcmp(left->id, right->id);
}

static bool metric_before(const User *left, const User *right, const char *metric, bool desc) {
    int64_t a = metric_value(left, metric);
    int64_t b = metric_value(right, metric);
    if (a == b) return false;
    return desc ? a > b : a < b;
}

static void stable_metric_sort(const User **items, int n, const char *metric, bool desc) {
    for (int i = 1; i < n; ++i) {
        const User *key = items[i];
        int j = i - 1;
        while (j >= 0 && metric_before(key, items[j], metric, desc)) {
            items[j + 1] = items[j];
            j--;
        }
        items[j + 1] = key;
    }
}

void srch_filter(Registry *registry, const ParsedLine *line, LineSink *sink) {
    const char *const allowed[] = {"level", "goal", "days", "equipment", "min_adherence",
                                   "sort", "order", "limit"};
    if (!allowed_keys(line, allowed, 8)) {
        linebuf_add(sink, "ERR FIELD");
        return;
    }
    bool has_level = false, has_days = false, has_min = false, has_goal = false;
    bool has_equipment = false;
    int64_t level = 0, days = 0, min_adherence = 0, limit = 20;
    char goal[32] = "", equipment[16] = "";
    const char *raw = lex_arg(line, "level");
    if (raw != NULL) {
        if (!lex_parse_int(raw, 1, 5, &level)) { linebuf_add(sink, "ERR VALUE"); return; }
        has_level = true;
    }
    raw = lex_arg(line, "days");
    if (raw != NULL) {
        if (!lex_parse_int(raw, 2, 7, &days)) { linebuf_add(sink, "ERR VALUE"); return; }
        has_days = true;
    }
    raw = lex_arg(line, "min_adherence");
    if (raw != NULL) {
        if (!lex_parse_int(raw, 0, 100, &min_adherence)) { linebuf_add(sink, "ERR VALUE"); return; }
        has_min = true;
    }
    raw = lex_arg(line, "limit");
    if (raw != NULL) {
        if (!lex_parse_int(raw, 1, 20, &limit)) { linebuf_add(sink, "ERR VALUE"); return; }
    }
    raw = lex_arg(line, "goal");
    if (raw != NULL) {
        if (!lex_choice(raw, GOALS, 4, goal, sizeof(goal))) { linebuf_add(sink, "ERR VALUE"); return; }
        has_goal = true;
    }
    raw = lex_arg(line, "equipment");
    if (raw != NULL) {
        if (!lex_choice(raw, EQUIPMENTS, 3, equipment, sizeof(equipment))) { linebuf_add(sink, "ERR VALUE"); return; }
        has_equipment = true;
    }
    char sort_key[32] = "id";
    raw = lex_arg(line, "sort");
    if (raw != NULL && !lex_choice(raw, SORTS, 4, sort_key, sizeof(sort_key))) {
        linebuf_add(sink, "ERR VALUE");
        return;
    }
    char order[16] = "asc";
    raw = lex_arg(line, "order");
    if (raw != NULL) {
        if (!lex_choice(raw, (const char *const[]){"asc", "desc"}, 2, order, sizeof(order))) {
            linebuf_add(sink, "ERR VALUE");
            return;
        }
    }
    bool desc = strcmp(order, "desc") == 0;

    const User *matched[MAX_USERS];
    int n = 0;
    for (int i = 0; i < registry->n_users; ++i) {
        const User *user = &registry->users[i];
        if (!user->used) continue;
        if (has_level && user->level != level) continue;
        if (has_days && user->days != days) continue;
        if (has_min && user->adherence < min_adherence) continue;
        if (has_goal && strcmp(user->goal, goal) != 0) continue;
        if (has_equipment && strcmp(user->equipment, equipment) != 0) continue;
        matched[n++] = user;
    }
    for (int i = 1; i < n; ++i) {
        const User *key = matched[i];
        int j = i - 1;
        while (j >= 0 && id_compare(key, matched[j]) < 0) {
            matched[j + 1] = matched[j];
            j--;
        }
        matched[j + 1] = key;
    }
    if (strcmp(sort_key, "id") != 0) {
        stable_metric_sort(matched, n, sort_key, desc);
    } else if (desc) {
        for (int i = 1; i < n; ++i) {
            const User *key = matched[i];
            int j = i - 1;
            while (j >= 0 && id_compare(key, matched[j]) > 0) {
                matched[j + 1] = matched[j];
                j--;
            }
            matched[j + 1] = key;
        }
    }
    linebuf_add(sink, "OK FILTER count=%d", n);
    int shown = n;
    if (shown > limit) shown = (int)limit;
    for (int i = 0; i < shown; ++i) {
        const User *user = matched[i];
        linebuf_add(sink, "FILTER id=%s level=%d goal=%s days=%d minutes=%d equipment=%s "
                    "adherence=%d plan=%s state=%s",
                    user->id, user->level, user->goal, user->days, user->minutes,
                    user->equipment, user->adherence,
                    user->plan.exists ? user->plan.plan_id : "none", state_of(user));
    }
}

void srch_leaderboard(Registry *registry, const ParsedLine *line, LineSink *sink) {
    const char *const allowed[] = {"metric", "top"};
    if (!allowed_keys(line, allowed, 2)) {
        linebuf_add(sink, "ERR FIELD");
        return;
    }
    const char *raw_metric = lex_arg(line, "metric");
    const char *raw_top = lex_arg(line, "top");
    if (raw_metric == NULL || raw_top == NULL) {
        linebuf_add(sink, "ERR VALUE");
        return;
    }
    char metric[32];
    if (!lex_choice(raw_metric, (const char *const[]){"adherence", "load", "weekly"}, 3,
                    metric, sizeof(metric))) {
        linebuf_add(sink, "ERR VALUE");
        return;
    }
    int64_t top = 0;
    if (!lex_parse_int(raw_top, 1, 20, &top)) {
        linebuf_add(sink, "ERR VALUE");
        return;
    }
    const User *ranked[MAX_USERS];
    int n = 0;
    for (int i = 0; i < registry->n_users; ++i) {
        if (registry->users[i].used) ranked[n++] = &registry->users[i];
    }
    for (int i = 1; i < n; ++i) {
        const User *key = ranked[i];
        int j = i - 1;
        while (j >= 0) {
            int64_t a = metric_value(key, metric);
            int64_t b = metric_value(ranked[j], metric);
            if (a < b || (a == b && id_compare(key, ranked[j]) > 0)) break;
            ranked[j + 1] = ranked[j];
            j--;
        }
        ranked[j + 1] = key;
    }
    int count = n;
    if (count > top) count = (int)top;
    linebuf_add(sink, "OK LEADERBOARD metric=%s count=%d", metric, count);
    for (int i = 0; i < count; ++i) {
        linebuf_add(sink, "RANK %d id=%s value=%" PRId64, i + 1, ranked[i]->id,
                    metric_value(ranked[i], metric));
    }
}
