#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool idLess(const string &left, const string &right) {
    return left < right;
}
}  // namespace

vector<string> engine::filterTargets(const Registry &registry, const Args &args) {
    requireKeys(args, {}, {"zone", "min_threat", "sort", "limit"});
    const bool hasZone = args.find("zone") != args.end();
    const string zone = hasZone ? literal(args.at("zone"), {"forest", "desert", "volcano"})
                                : string();
    const i64 minimum =
        args.find("min_threat") != args.end()
            ? parseInteger(args.at("min_threat"), 0, 1000)
            : 0;
    const string order =
        args.find("sort") != args.end()
            ? literal(args.at("sort"), {"threat", "reward", "id"})
            : "id";
    const int limit = args.find("limit") != args.end()
                          ? static_cast<int>(parseInteger(args.at("limit"), 1, 10))
                          : 10;
    vector<const Monster *> targets;
    for (const Monster *monster : registry.allMonsters()) {
        if (hasZone && monster->zone != zone) {
            continue;
        }
        if (monster->threat < minimum) {
            continue;
        }
        targets.push_back(monster);
    }
    stable_sort(targets.begin(), targets.end(),
                [&order](const Monster *left, const Monster *right) {
                    if (order == "threat") {
                        if (left->threat != right->threat) {
                            return left->threat < right->threat;
                        }
                        if (left->reward != right->reward) {
                            return left->reward > right->reward;
                        }
                    } else if (order == "reward") {
                        if (left->reward != right->reward) {
                            return left->reward > right->reward;
                        }
                        if (left->threat != right->threat) {
                            return left->threat < right->threat;
                        }
                    }
                    return idLess(left->id, right->id);
                });
    const size_t shown = min(targets.size(), static_cast<size_t>(limit));
    vector<string> lines{"FILTER count=" + to_string(shown)};
    for (size_t index = 0; index < shown; ++index) {
        const Monster *monster = targets[index];
        lines.push_back(monster->id + " zone=" + monster->zone + " threat=" +
                        to_string(monster->threat) + " reward=" +
                        to_string(monster->reward));
    }
    return lines;
}

vector<string> engine::leaderboard(const Registry &registry, const Args &args) {
    requireKeys(args, {}, {"top"});
    const int top = args.find("top") != args.end()
                        ? static_cast<int>(parseInteger(args.at("top"), 1, 10))
                        : 5;
    vector<Hunter *> hunters = const_cast<Registry &>(registry).allHunters();
    stable_sort(hunters.begin(), hunters.end(),
                [](const Hunter *left, const Hunter *right) {
                    if (left->score != right->score) {
                        return left->score > right->score;
                    }
                    if (left->hunts != right->hunts) {
                        return left->hunts > right->hunts;
                    }
                    return idLess(left->id, right->id);
                });
    const size_t shown = min(hunters.size(), static_cast<size_t>(top));
    vector<string> lines{"LEADERBOARD count=" + to_string(shown)};
    for (size_t index = 0; index < shown; ++index) {
        const Hunter *hunter = hunters[index];
        lines.push_back(to_string(index + 1) + " " + hunter->id + " score=" +
                        to_string(hunter->score) + " hunts=" +
                        to_string(hunter->hunts) + " rank=" +
                        to_string(hunter->rank));
    }
    return lines;
}
