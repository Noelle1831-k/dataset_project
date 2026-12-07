#include "app.h"

long long max3(long long a, long long b, long long c) {
    long long best = a;
    if (b > best) {
        best = b;
    }
    if (c > best) {
        best = c;
    }
    return best;
}

long long form_points(const Store *store, const char *tid) {
    int played[MAX_FIXTURES];
    int count = 0;
    for (int i = 0; i < store->fixture_count; i += 1) {
        const Fixture *fixture = &store->fixtures[i];
        if (!fixture->evaluated) {
            continue;
        }
        if (strcmp(fixture->home, tid) != 0 && strcmp(fixture->away, tid) != 0) {
            continue;
        }
        played[count] = i;
        count += 1;
    }
    long long total = 0;
    long long start = (long long)count - 5;
    if (start < 0) {
        start = 0;
    }
    for (long long idx = start; idx < (long long)count; idx += 1) {
        const Fixture *fixture = &store->fixtures[played[idx]];
        if (strcmp(fixture->actual, "DRAW") == 0) {
            total += 1;
        } else if (strcmp(fixture->actual, "HOME") == 0 && strcmp(fixture->home, tid) == 0) {
            total += 3;
        } else if (strcmp(fixture->actual, "AWAY") == 0 && strcmp(fixture->away, tid) == 0) {
            total += 3;
        }
    }
    return total;
}

long long team_power(const Store *store, const char *tid, bool at_home) {
    int idx = find_team(store, tid);
    if (idx < 0) {
        return 0;
    }
    const Team *team = &store->teams[idx];
    long long games = team->w + team->d + team->l;
    long long den = games > 0 ? games : 1;
    long long attack = (team->gf * 100) / den;
    long long defence = (team->ga * 100) / den;
    long long form = form_points(store, tid);
    long long power = 30 * team->w + 10 * team->d - 15 * team->l;
    power = power + form * 25 + attack - defence;
    if (at_home) {
        power = power + 200;
    }
    return power;
}

void distribution(const Store *store, const char *fid, long long *p_home, long long *p_draw, long long *p_away) {
    int idx = find_fixture(store, fid);
    if (idx < 0) {
        *p_home = 0;
        *p_draw = 10000;
        *p_away = 0;
        return;
    }
    const Fixture *fixture = &store->fixtures[idx];
    long long home_strength = team_power(store, fixture->home, true) + 1200;
    long long away_strength = team_power(store, fixture->away, false) + 1200;
    if (home_strength < 1) {
        home_strength = 1;
    }
    if (away_strength < 1) {
        away_strength = 1;
    }
    long long draw_weight = (home_strength + away_strength) / 3 + 300;
    long long total = home_strength + away_strength + draw_weight;
    *p_home = home_strength * 10000 / total;
    *p_away = away_strength * 10000 / total;
    *p_draw = 10000 - *p_home - *p_away;
}

const char *pick_outcome(long long p_home, long long p_draw, long long p_away) {
    if (p_home >= p_draw && p_home >= p_away) {
        return "HOME";
    }
    if (p_draw >= p_away) {
        return "DRAW";
    }
    return "AWAY";
}

long long skill_score(long long p_home, long long p_draw, long long p_away, const char *actual) {
    long long flag_home = strcmp(actual, "HOME") == 0 ? 1 : 0;
    long long flag_draw = strcmp(actual, "DRAW") == 0 ? 1 : 0;
    long long flag_away = strcmp(actual, "AWAY") == 0 ? 1 : 0;
    long long err_home = flag_home * 10000 - p_home;
    long long err_draw = flag_draw * 10000 - p_draw;
    long long err_away = flag_away * 10000 - p_away;
    if (err_home < 0) {
        err_home = -err_home;
    }
    if (err_draw < 0) {
        err_draw = -err_draw;
    }
    if (err_away < 0) {
        err_away = -err_away;
    }
    long long brier = (err_home * err_home + err_draw * err_draw + err_away * err_away) / 10000;
    long long skill = 10000 - brier / 2;
    if (skill < 0) {
        skill = 0;
    }
    return skill;
}

void stats_report(const Store *store, char *out, size_t cap) {
    long long preds = 0;
    long long evals = 0;
    long long correct = 0;
    long long sum_skill = 0;
    long long sum_conf = 0;
    for (int i = 0; i < store->fixture_count; i += 1) {
        const Fixture *fixture = &store->fixtures[i];
        if (fixture->has_pred) {
            preds += 1;
            sum_conf += max3(fixture->ph, fixture->pd, fixture->pa);
        }
        if (fixture->evaluated) {
            evals += 1;
            sum_skill += fixture->skill;
            if (strcmp(fixture->pick, fixture->actual) == 0) {
                correct += 1;
            }
        }
    }
    long long acc = 0;
    if (evals > 0) {
        acc = correct * 10000 / evals;
    }
    long long avg_skill = 0;
    if (evals > 0) {
        avg_skill = sum_skill / evals;
    }
    long long avg_conf = 0;
    if (preds > 0) {
        avg_conf = sum_conf / preds;
    }
    snprintf(out, cap,
        "STATS teams=%d fixtures=%d preds=%lld evals=%lld correct=%lld acc_bp=%lld avg_skill=%lld avg_conf=%lld",
        store->team_count, store->fixture_count, preds, evals, correct, acc, avg_skill, avg_conf);
}
