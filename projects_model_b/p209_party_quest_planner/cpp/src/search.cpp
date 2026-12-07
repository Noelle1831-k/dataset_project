#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool idLess(const string &left, const string &right) {
    return left < right;
}

}  // namespace

vector<QuestRow> engine::filterQuests(
    const vector<QuestRow> &rows,
    const unordered_map<string, string> &roleMap,
    const string &status, const string &role, int minDifficulty) {
    vector<QuestRow> selected;
    for (const QuestRow &row : rows) {
        if (!status.empty() && row.status != status) {
            continue;
        }
        if (minDifficulty >= 0 && row.difficulty < minDifficulty) {
            continue;
        }
        if (!role.empty()) {
            bool matched = false;
            for (const string &memberId : row.team) {
                auto found = roleMap.find(memberId);
                if (found != roleMap.end() && found->second == role) {
                    matched = true;
                    break;
                }
            }
            if (!matched) {
                continue;
            }
        }
        selected.push_back(row);
    }
    return selected;
}

vector<MemberRow> engine::filterMembers(const vector<MemberRow> &rows,
                                        const string &role, i64 minPoints) {
    vector<MemberRow> selected;
    for (const MemberRow &row : rows) {
        if (!role.empty() && row.role != role) {
            continue;
        }
        if (minPoints >= 0 && row.points < minPoints) {
            continue;
        }
        selected.push_back(row);
    }
    return selected;
}

vector<QuestRow> engine::sortQuests(const vector<QuestRow> &rows,
                                    const string &mode) {
    vector<QuestRow> copy = rows;
    stable_sort(copy.begin(), copy.end(), [&mode](const QuestRow &left, const QuestRow &right) {
        if (mode == "reward" && left.reward != right.reward) {
            return left.reward > right.reward;
        }
        if (mode == "progress" && left.pct != right.pct) {
            return left.pct > right.pct;
        }
        if (mode == "difficulty" && left.difficulty != right.difficulty) {
            return left.difficulty > right.difficulty;
        }
        if (mode == "status" && left.rank != right.rank) {
            return left.rank < right.rank;
        }
        return idLess(left.id, right.id);
    });
    return copy;
}

vector<MemberRow> engine::sortMembers(const vector<MemberRow> &rows,
                                      const string &mode) {
    vector<MemberRow> copy = rows;
    stable_sort(copy.begin(), copy.end(), [&mode](const MemberRow &left, const MemberRow &right) {
        if (mode == "points" && left.points != right.points) {
            return left.points > right.points;
        }
        if (mode == "completed" && left.completed != right.completed) {
            return left.completed > right.completed;
        }
        if (mode == "active" && left.active != right.active) {
            return left.active > right.active;
        }
        return idLess(left.id, right.id);
    });
    return copy;
}

vector<QuestRow> engine::boundedQuests(const vector<QuestRow> &rows, int limit) {
    if (limit <= 0 || static_cast<size_t>(limit) >= rows.size()) {
        return rows;
    }
    return vector<QuestRow>(rows.begin(), rows.begin() + limit);
}

vector<MemberRow> engine::boundedMembers(const vector<MemberRow> &rows, int limit) {
    if (limit <= 0 || static_cast<size_t>(limit) >= rows.size()) {
        return rows;
    }
    return vector<MemberRow>(rows.begin(), rows.begin() + limit);
}
