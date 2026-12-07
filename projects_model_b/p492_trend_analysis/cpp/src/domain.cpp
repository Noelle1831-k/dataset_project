#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::valid_word(const string &text, size_t limit, const string &extra) {
    if (text.empty() || text.size() > limit) return false;
    for (char ch : text) {
        const bool digit = ch >= '0' && ch <= '9';
        const bool upper = ch >= 'A' && ch <= 'Z';
        const bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || extra.find(ch) != string::npos)) return false;
    }
    return true;
}

i64 engine::trend_score(const Entity &entity) {
    return (entity.reach * 7 + entity.engagement * 3) / 10
           + (entity.sentiment + 100) * 50;
}

Status engine::make_trend(const map<string, string> &pairs, Entity &entity) {
    const set<string> required = {"id", "topic", "category", "sentiment",
                                  "reach", "engagement"};
    for (const string &key : required) {
        if (pairs.count(key) == 0) return Status::BadArg;
    }
    if (!valid_word(pairs.at("id"), 16, "_")) return Status::BadArg;
    if (!valid_word(pairs.at("topic"), 32, "_-")) return Status::BadArg;
    Entity built;
    built.id = pairs.at("id");
    built.topic = pairs.at("topic");
    Status status = parse_category(pairs.at("category"), built.category);
    if (status != Status::Ok) return status;
    status = parse_int(pairs.at("sentiment"), -100, 100, built.sentiment);
    if (status != Status::Ok) return status;
    status = parse_int(pairs.at("reach"), 0, 1000000, built.reach);
    if (status != Status::Ok) return status;
    status = parse_int(pairs.at("engagement"), 0, 1000000, built.engagement);
    if (status != Status::Ok) return status;
    entity = built;
    return Status::Ok;
}

Status engine::change_trend(const Entity &current,
                            const map<string, string> &pairs,
                            Entity &revised) {
    Entity next = current;
    for (const auto &item : pairs) {
        const string &key = item.first;
        const string &text = item.second;
        if (key == "id") continue;
        if (key == "topic") {
            if (!valid_word(text, 32, "_-")) return Status::BadArg;
            next.topic = text;
        } else if (key == "category") {
            Status status = parse_category(text, next.category);
            if (status != Status::Ok) return status;
        } else {
            const i64 low = key == "sentiment" ? -100 : 0;
            const i64 high = key == "sentiment" ? 100 : 1000000;
            i64 value = 0;
            Status status = parse_int(text, low, high, value);
            if (status != Status::Ok) return status;
            if (key == "sentiment") next.sentiment = value;
            if (key == "reach") next.reach = value;
            if (key == "engagement") next.engagement = value;
        }
    }
    revised = next;
    return Status::Ok;
}
