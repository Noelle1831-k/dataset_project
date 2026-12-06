#include "app.hpp"

using namespace std;

int Score(const Exercise &exercise, const Member &member) {
    int diff = exercise.intensity - member.level;
    if (diff < 0) {
        diff = -diff;
    }
    int total = 1000 + (300 - 60 * diff);
    int minutes = exercise.minutes;
    if (minutes <= 30) {
        total += 150;
    } else if (minutes <= 60) {
        total += 75;
    } else {
        total += 25;
    }
    int pref = -1;
    for (int i = 0; i < 4; i += 1) {
        if (member.goal == GOALS[i]) {
            pref = i;
            break;
        }
    }
    const char *slots[4][3] = {
        {"push", "pull", "legs"},
        {"cardio", "legs", "core"},
        {"cardio", "core", "legs"},
        {"core", "pull", "legs"},
    };
    if (pref >= 0) {
        for (int j = 0; j < 3; j += 1) {
            if (exercise.muscle == slots[pref][j]) {
                total += 200;
                break;
            }
        }
    }
    if (exercise.equip != "none") {
        total += 250;
    }
    return total;
}

static Exercise *PickBest(vector<Exercise> &pool, const Member &member,
                          const map<string, int> &chosen, int remaining) {
    Exercise *best = NULL;
    int bestScore = -1;
    for (size_t i = 0; i < pool.size(); i += 1) {
        Exercise &candidate = pool[i];
        if (chosen.count(candidate.id) > 0) {
            continue;
        }
        if (candidate.minutes > remaining) {
            continue;
        }
        int current = Score(candidate, member);
        if (current > bestScore) {
            best = &candidate;
            bestScore = current;
        } else if (current == bestScore && best != NULL) {
            if (candidate.id < best->id) {
                best = &candidate;
            }
        }
    }
    return best;
}

vector<Exercise> BuildPlan(const Store &st, const Member &member) {
    int remaining = member.budget;
    vector<Exercise> chosen;
    map<string, int> chosenIds;
    vector<Exercise> pool = CollectEligible(st, member);
    for (int m = 0; m < 5; m += 1) {
        if (static_cast<int>(chosen.size()) >= PLAN_LIMIT) {
            break;
        }
        Exercise *best = NULL;
        int bestScore = -1;
        for (size_t i = 0; i < pool.size(); i += 1) {
            Exercise &candidate = pool[i];
            if (candidate.muscle != MUSCLES[m]) {
                continue;
            }
            if (chosenIds.count(candidate.id) > 0) {
                continue;
            }
            if (candidate.minutes > remaining) {
                continue;
            }
            int current = Score(candidate, member);
            if (current > bestScore) {
                best = &candidate;
                bestScore = current;
            } else if (current == bestScore && best != NULL) {
                if (candidate.id < best->id) {
                    best = &candidate;
                }
            }
        }
        if (best != NULL) {
            chosen.push_back(*best);
            chosenIds[best->id] = 1;
            remaining -= best->minutes;
        }
    }
    while (static_cast<int>(chosen.size()) < PLAN_LIMIT) {
        Exercise *best = PickBest(pool, member, chosenIds, remaining);
        if (best == NULL) {
            break;
        }
        chosen.push_back(*best);
        chosenIds[best->id] = 1;
        remaining -= best->minutes;
    }
    return chosen;
}

vector<string> CmdPlan(Store &st, const vector<string> &toks) {
    if (toks.size() != 2) {
        return vector<string>(1, "ERR BAD_ARGS");
    }
    const string &memberId = toks[1];
    if (memberId.empty() || static_cast<int>(memberId.size()) > ID_LIMIT) {
        return vector<string>(1, "ERR BAD_ID");
    }
    Member *member = FindMember(st, memberId);
    if (member == NULL) {
        return vector<string>(1, "ERR NO_MEMBER");
    }
    if (!member->hasBudget) {
        return vector<string>(1, "ERR NO_BUDGET");
    }
    vector<Exercise> plan = BuildPlan(st, *member);
    if (plan.empty()) {
        return vector<string>(1, "ERR NO_PLAN");
    }
    int total = 0;
    for (size_t i = 0; i < plan.size(); i += 1) {
        total += plan[i].minutes;
    }
    vector<string> lines;
    lines.push_back("PLAN " + memberId + " " + to_string(plan.size()) + " " + to_string(total));
    for (size_t i = 0; i < plan.size(); i += 1) {
        lines.push_back("EX " + plan[i].id + " " + plan[i].muscle + " " + to_string(plan[i].minutes));
    }
    return lines;
}

static bool ParseRankK(const string &token, int *out) {
    if (token.empty() || token.size() > 4) {
        return false;
    }
    int value = 0;
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    *out = value;
    return true;
}

static bool RankLess(const Exercise &left, const Exercise &right, const Member &member) {
    int a = Score(left, member);
    int b = Score(right, member);
    if (a != b) {
        return a > b;
    }
    return left.id < right.id;
}

vector<string> CmdRank(Store &st, const vector<string> &toks) {
    if (toks.size() != 3) {
        return vector<string>(1, "ERR BAD_ARGS");
    }
    const string &memberId = toks[1];
    if (memberId.empty() || static_cast<int>(memberId.size()) > ID_LIMIT) {
        return vector<string>(1, "ERR BAD_ID");
    }
    int k = 0;
    if (!ParseRankK(toks[2], &k)) {
        return vector<string>(1, "ERR BAD_NUM");
    }
    if (k < 1 || k > 20) {
        return vector<string>(1, "ERR RANGE");
    }
    Member *member = FindMember(st, memberId);
    if (member == NULL) {
        return vector<string>(1, "ERR NO_MEMBER");
    }
    vector<Exercise> pool = CollectEligible(st, *member);
    const Member &ref = *member;
    sort(pool.begin(), pool.end(), [&ref](const Exercise &left, const Exercise &right) {
        return RankLess(left, right, ref);
    });
    int shown = static_cast<int>(pool.size());
    if (shown > k) {
        shown = k;
    }
    vector<string> lines;
    lines.push_back("RANK " + memberId + " " + to_string(shown));
    for (int i = 0; i < shown; i += 1) {
        lines.push_back(to_string(i + 1) + " " + pool[i].id + " " + to_string(Score(pool[i], ref)));
    }
    return lines;
}
