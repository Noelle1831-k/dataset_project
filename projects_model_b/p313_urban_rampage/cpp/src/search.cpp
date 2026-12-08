#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::passes(const Vigilante& vig, i64 min_score, i64 max_heat) {
    if (vig.score < min_score) {
        return false;
    }
    if (vig.heat > max_heat) {
        return false;
    }
    return true;
}

vector<Vigilante> engine::filter_roster(const vector<Vigilante>& roster, i64 min_score, i64 max_heat) {
    vector<Vigilante> picked;
    for (const Vigilante& vig : roster) {
        if (passes(vig, min_score, max_heat)) {
            picked.push_back(vig);
        }
    }
    return picked;
}

bool engine::rank_less(const Vigilante& left, const Vigilante& right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.captures != right.captures) {
        return left.captures > right.captures;
    }
    if (left.skill != right.skill) {
        return left.skill > right.skill;
    }
    if (left.stealth != right.stealth) {
        return left.stealth > right.stealth;
    }
    return left.vid < right.vid;
}

vector<Vigilante> engine::order_roster(vector<Vigilante> roster) {
    stable_sort(roster.begin(), roster.end(), rank_less);
    return roster;
}

vector<Vigilante> engine::top_k(const vector<Vigilante>& roster, i64 k, i64 min_score, i64 max_heat) {
    vector<Vigilante> ordered = order_roster(filter_roster(roster, min_score, max_heat));
    if (static_cast<i64>(ordered.size()) > k) {
        ordered.resize(static_cast<size_t>(k));
    }
    return ordered;
}

vector<string> engine::render_ranked(const vector<Vigilante>& roster, i64 k, i64 min_score, i64 max_heat) {
    vector<Vigilante> picked = top_k(roster, k, min_score, max_heat);
    vector<string> lines;
    lines.push_back("OK LEADERBOARD count=" + to_string(static_cast<i64>(picked.size())));
    for (size_t i = 0; i < picked.size(); ++i) {
        const Vigilante& vig = picked[i];
        lines.push_back("RANK i=" + to_string(static_cast<i64>(i + 1)) + " id=" + vig.vid +
                        " score=" + to_string(vig.score) + " captures=" + to_string(vig.captures) +
                        " heat=" + to_string(vig.heat));
    }
    return lines;
}
