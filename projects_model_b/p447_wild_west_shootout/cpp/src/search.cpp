#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::srch_metric(const Combatant& entity, const string& metric) {
    if (metric == "accuracy") return entity.acc;
    if (metric == "hp") return entity.hp;
    if (metric == "bounty") return entity.bounty;
    if (metric == "kills") return entity.kills;
    return entity.score();
}

vector<Combatant> engine::srch_filter(const vector<Combatant>& entities,
                                      const map<string, string>& args) {
    auto roleIt = args.find("role");
    string role = roleIt == args.end() ? "" : dom_lower(roleIt->second);
    auto weaponIt = args.find("weapon");
    string weapon = weaponIt == args.end() ? "" : dom_lower(weaponIt->second);
    auto statusIt = args.find("status");
    string status = statusIt == args.end() ? "" : dom_lower(statusIt->second);
    if (!role.empty() && !dom_is_role(role)) throw DomainError("ROLE");
    if (!weapon.empty() && !dom_is_weapon(weapon)) throw DomainError("WEAPON");
    if (!status.empty() && status != "up" && status != "down") {
        throw DomainError("ARG");
    }
    i64 low = dom_read_int(args, "min_hp", 0, HP_MAX, true, 0);
    i64 high = dom_read_int(args, "max_hp", 0, HP_MAX, true, HP_MAX);
    if (low > high) throw DomainError("RANGE");
    auto sortIt = args.find("sort");
    string sort = sortIt == args.end() ? "id" : dom_lower(sortIt->second);
    auto orderIt = args.find("order");
    string order = orderIt == args.end() ? "asc" : dom_lower(orderIt->second);
    if (sort != "id" && sort != "name" && sort != "hp" && sort != "bounty"
        && sort != "score") {
        throw DomainError("ARG");
    }
    if (order != "asc" && order != "desc") throw DomainError("ARG");
    i64 limit = dom_read_int(args, "limit", 1, 50, true, 20);
    vector<Combatant> selected;
    for (const Combatant& entity : entities) {
        if (!role.empty() && entity.role != role) continue;
        if (!weapon.empty() && entity.weapon != weapon) continue;
        if (!status.empty() && entity.status != status) continue;
        if (entity.hp < low || entity.hp > high) continue;
        selected.push_back(entity);
    }
    stable_sort(selected.begin(), selected.end(),
                [](const Combatant& left, const Combatant& right) {
                    return left.ident < right.ident;
                });
    if (sort != "id") {
        stable_sort(selected.begin(), selected.end(),
                    [&sort, &order](const Combatant& left, const Combatant& right) {
                        bool less = false;
                        bool greater = false;
                        if (sort == "name") {
                            less = left.name < right.name;
                            greater = left.name > right.name;
                        }
                        if (sort == "hp") {
                            less = left.hp < right.hp;
                            greater = left.hp > right.hp;
                        }
                        if (sort == "bounty") {
                            less = left.bounty < right.bounty;
                            greater = left.bounty > right.bounty;
                        }
                        if (sort == "score") {
                            less = left.score() < right.score();
                            greater = left.score() > right.score();
                        }
                        return order == "asc" ? less : greater;
                    });
    } else if (order == "desc") {
        stable_sort(selected.begin(), selected.end(),
                    [](const Combatant& left, const Combatant& right) {
                        return left.ident > right.ident;
                    });
    }
    if (selected.size() > static_cast<size_t>(limit)) {
        selected.resize(static_cast<size_t>(limit));
    }
    return selected;
}

vector<Combatant> engine::srch_leaderboard(const vector<Combatant>& entities,
                                           const string& metric, i64 limit) {
    if (metric != "hp" && metric != "bounty" && metric != "accuracy"
        && metric != "kills" && metric != "score") {
        throw DomainError("METRIC");
    }
    vector<Combatant> rows = entities;
    stable_sort(rows.begin(), rows.end(),
                [&metric](const Combatant& left, const Combatant& right) {
                    i64 first = srch_metric(left, metric);
                    i64 second = srch_metric(right, metric);
                    if (first != second) return first > second;
                    if (left.score() != right.score()) return left.score() > right.score();
                    return left.ident < right.ident;
                });
    if (rows.size() > static_cast<size_t>(limit)) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}
