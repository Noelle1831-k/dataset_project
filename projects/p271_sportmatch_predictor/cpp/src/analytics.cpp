#include "app.hpp"

using namespace std;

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

long long form_points(const Store &store, const string &tid) {
    vector<const Fixture *> played;
    vector<string> ids = fixture_ids_sorted(store);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Fixture &fx = store.fixtures.at(ids[i]);
        if (!fx.evaluated) {
            continue;
        }
        if (fx.home != tid && fx.away != tid) {
            continue;
        }
        played.push_back(&fx);
    }
    long long total = 0;
    long long start = static_cast<long long>(played.size()) - 5;
    if (start < 0) {
        start = 0;
    }
    long long idx = start;
    while (idx < static_cast<long long>(played.size())) {
        const Fixture *fx = played[static_cast<size_t>(idx)];
        if (fx->actual == "DRAW") {
            total += 1;
        } else if (fx->actual == "HOME" && fx->home == tid) {
            total += 3;
        } else if (fx->actual == "AWAY" && fx->away == tid) {
            total += 3;
        }
        idx += 1;
    }
    return total;
}

long long team_power(const Store &store, const string &tid, bool at_home) {
    const Team &team = store.teams.at(tid);
    long long games = team.w + team.d + team.l;
    long long den = games > 0 ? games : 1;
    long long attack = (team.gf * 100) / den;
    long long defence = (team.ga * 100) / den;
    long long form = form_points(store, tid);
    long long power = 30 * team.w + 10 * team.d - 15 * team.l;
    power = power + form * 25 + attack - defence;
    if (at_home) {
        power = power + 200;
    }
    return power;
}

void distribution(const Store &store, const string &fid, long long &p_home, long long &p_draw, long long &p_away) {
    const Fixture &fixture = store.fixtures.at(fid);
    long long home_strength = team_power(store, fixture.home, true) + 1200;
    long long away_strength = team_power(store, fixture.away, false) + 1200;
    if (home_strength < 1) {
        home_strength = 1;
    }
    if (away_strength < 1) {
        away_strength = 1;
    }
    long long draw_weight = (home_strength + away_strength) / 3 + 300;
    long long total = home_strength + away_strength + draw_weight;
    p_home = home_strength * 10000 / total;
    p_away = away_strength * 10000 / total;
    p_draw = 10000 - p_home - p_away;
}

string pick_outcome(long long p_home, long long p_draw, long long p_away) {
    if (p_home >= p_draw && p_home >= p_away) {
        return "HOME";
    }
    if (p_draw >= p_away) {
        return "DRAW";
    }
    return "AWAY";
}

long long skill_score(long long p_home, long long p_draw, long long p_away, const string &actual) {
    long long flag_home = actual == "HOME" ? 1 : 0;
    long long flag_draw = actual == "DRAW" ? 1 : 0;
    long long flag_away = actual == "AWAY" ? 1 : 0;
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

string stats_report(const Store &store) {
    long long preds = 0;
    long long evals = 0;
    long long correct = 0;
    long long sum_skill = 0;
    long long sum_conf = 0;
    map<string, Fixture>::const_iterator it = store.fixtures.begin();
    while (it != store.fixtures.end()) {
        const Fixture &fixture = it->second;
        if (fixture.has_pred) {
            preds += 1;
            sum_conf += max3(fixture.ph, fixture.pd, fixture.pa);
        }
        if (fixture.evaluated) {
            evals += 1;
            sum_skill += fixture.skill;
            if (fixture.pick == fixture.actual) {
                correct += 1;
            }
        }
        ++it;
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
    string out = "STATS teams=" + to_string(store.teams.size());
    out += " fixtures=" + to_string(fixture_count(store));
    out += " preds=" + to_string(preds);
    out += " evals=" + to_string(evals);
    out += " correct=" + to_string(correct);
    out += " acc_bp=" + to_string(acc);
    out += " avg_skill=" + to_string(avg_skill);
    out += " avg_conf=" + to_string(avg_conf);
    return out;
}
