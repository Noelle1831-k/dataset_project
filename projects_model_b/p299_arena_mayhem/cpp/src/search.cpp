#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

namespace {
i64 optionalInt(const Options& opts, const char* key, i64 low, i64 high, i64 fallback) {
    if (opts.count(key) == 0) {
        return fallback;
    }
    return readInt(opts, key, low, high);
}

bool scoreOrder(const Player* left, const Player* right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->kills != right->kills) {
        return left->kills > right->kills;
    }
    return left->id < right->id;
}
}  // namespace

string engine::renderPlayer(const Player& player) {
    ostringstream out;
    out << "id=" << player.id << " name=" << player.name << " team=" << player.team
        << " weapon=" << player.weapon << " hp=" << player.hp << " atk=" << player.atk
        << " armor=" << player.armor << " status=" << player.status
        << " score=" << player.score << " kills=" << player.kills
        << " credits=" << player.credits;
    return out.str();
}

Search::Search(Registry& target) : registry(target) {}

vector<string> Search::filtered(const Options& opts) {
    ensureOptions(opts, {"team", "weapon", "status", "min_score", "max_score", "sort", "limit"});
    string team = readChoice(opts, "team", {"red", "blue"}, false);
    string weapon = readChoice(opts, "weapon", {"rifle", "shotgun", "sniper"}, false);
    string status = readChoice(opts, "status", {"alive", "down"}, false);
    i64 minimum = optionalInt(opts, "min_score", 0, 999999, 0);
    i64 maximum = optionalInt(opts, "max_score", 0, 999999, 999999);
    string mode = readChoice(opts, "sort", {"score", "id", "name"}, false);
    if (mode.empty()) {
        mode = "score";
    }
    i64 limit = optionalInt(opts, "limit", 1, 48, 48);
    if (minimum > maximum) {
        throw CommandError("RANGE");
    }
    vector<Player*> rows;
    for (Player* player : registry.allPlayers()) {
        if (!team.empty() && player->team != team) {
            continue;
        }
        if (!weapon.empty() && player->weapon != weapon) {
            continue;
        }
        if (!status.empty() && player->status != status) {
            continue;
        }
        if (player->score < minimum || player->score > maximum) {
            continue;
        }
        rows.push_back(player);
    }
    if (mode == "score") {
        sort(rows.begin(), rows.end(), scoreOrder);
    } else if (mode == "id") {
        sort(rows.begin(), rows.end(), [](const Player* left, const Player* right) {
            return left->id < right->id;
        });
    } else {
        sort(rows.begin(), rows.end(), [](const Player* left, const Player* right) {
            if (left->name != right->name) {
                return left->name < right->name;
            }
            return left->id < right->id;
        });
    }
    vector<string> lines;
    int shown = 0;
    for (Player* player : rows) {
        if (static_cast<i64>(shown) >= limit) {
            break;
        }
        lines.push_back(renderPlayer(*player));
        shown += 1;
    }
    ostringstream header;
    header << "FILTER count=" << shown;
    lines.insert(lines.begin(), header.str());
    return lines;
}

vector<string> Search::leaderboard(const Options& opts) {
    ensureOptions(opts, {"k", "team"});
    string team = readChoice(opts, "team", {"red", "blue"}, false);
    i64 k = optionalInt(opts, "k", 1, 20, 5);
    vector<Player*> rows;
    for (Player* player : registry.allPlayers()) {
        if (team.empty() || player->team == team) {
            rows.push_back(player);
        }
    }
    sort(rows.begin(), rows.end(), scoreOrder);
    size_t shown = rows.size();
    if (shown > static_cast<size_t>(k)) {
        shown = static_cast<size_t>(k);
    }
    vector<string> lines;
    ostringstream header;
    header << "LEADERBOARD count=" << shown;
    lines.push_back(header.str());
    for (size_t index = 0; index < shown; ++index) {
        const Player& player = *rows[index];
        ostringstream out;
        out << "rank=" << (index + 1) << " id=" << player.id << " name=" << player.name
            << " team=" << player.team << " score=" << player.score
            << " kills=" << player.kills << " status=" << player.status;
        lines.push_back(out.str());
    }
    return lines;
}
