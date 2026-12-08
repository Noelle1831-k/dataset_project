#include "common.hpp"
using namespace std;
using namespace engine;

string engine::renderEnemy(const Enemy &enemy) {
    ostringstream line;
    line << "ENEMY id=" << enemy.eid << " kind=" << enemy.kind << " hp=" << enemy.hp
         << " max=" << enemy.maxHp << " pos=" << enemy.x << "," << enemy.y
         << " bounty=" << enemy.bounty << " status=" << enemy.status;
    return line.str();
}

Result engine::runQuery(const RunState &state, Registry &registry, const map<string, string> &pairs) {
    if (!state.initialized) return failure(Status::NotInit);
    if (!validateKeys(pairs, {}, {"filter", "sort", "limit", "order"})) return failure(Status::Syntax);
    string mode = lowerCopy(pairs.count("filter") ? pairs.at("filter") : "all");
    string sortKey = lowerCopy(pairs.count("sort") ? pairs.at("sort") : "id");
    string order = lowerCopy(pairs.count("order") ? pairs.at("order") : "asc");
    i64 limit = 0;
    if (!decodeInt(pairs.count("limit") ? pairs.at("limit") : "0", 0, 20, limit)) {
        return failure(Status::Range);
    }
    bool modeOk = mode == "all" || mode == "alive" || mode == "dead" || mode == "elite" ||
                  mode == "boss" || mode == "grunt";
    bool sortOk = sortKey == "id" || sortKey == "hp" || sortKey == "bounty";
    bool orderOk = order == "asc" || order == "desc";
    if (!modeOk || !sortOk || !orderOk) return failure(Status::Range);

    vector<Enemy *> rows;
    if (mode == "all") {
        for (Enemy &enemy : registry.enemies) rows.push_back(&enemy);
    } else {
        vector<Enemy *> base = (mode == "alive") ? registry.alive()
            : (mode == "dead") ? registry.dead() : registry.alive();
        for (Enemy *enemy : base) {
            if (mode == "alive" || mode == "dead" || enemy->kind == mode) rows.push_back(enemy);
        }
    }
    stable_sort(rows.begin(), rows.end(), [](const Enemy *left, const Enemy *right) {
        return left->eid < right->eid;
    });
    if (sortKey == "hp") {
        stable_sort(rows.begin(), rows.end(), [order](const Enemy *left, const Enemy *right) {
            return order == "desc" ? left->hp > right->hp : left->hp < right->hp;
        });
    } else if (sortKey == "bounty") {
        stable_sort(rows.begin(), rows.end(), [order](const Enemy *left, const Enemy *right) {
            return order == "desc" ? left->bounty > right->bounty : left->bounty < right->bounty;
        });
    } else if (order == "desc") {
        stable_sort(rows.begin(), rows.end(), [](const Enemy *left, const Enemy *right) {
            return right->eid < left->eid;
        });
    }
    i64 matched = static_cast<i64>(rows.size());
    size_t shown = limit > 0 ? static_cast<size_t>(min(limit, matched)) : rows.size();
    ostringstream head;
    head << "OK QUERY matched=" << matched << " shown=" << shown;
    vector<string> lines{head.str()};
    for (size_t index = 0; index < shown; ++index) lines.push_back(renderEnemy(*rows[index]));
    lines.push_back("END QUERY");
    return Result{Status::Ok, lines};
}
