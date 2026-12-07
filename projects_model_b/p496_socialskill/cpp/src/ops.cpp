#include "common.hpp"

namespace engine {

namespace {

std::string resolveSkill(const std::string &raw) {
    for (const auto &skill : skills()) {
        if (skill == raw) return raw;
    }
    throw ProtocolError("VALUE");
}

}  // namespace

OperationEngine::OperationEngine(Registry &registryRef, JournalLog &journal)
    : registry(registryRef), journal_(journal) {}

std::vector<std::string> OperationEngine::registerMember(const PairArgs &args) {
    std::string uid = validId(args.at("id"));
    std::string name = validName(args.at("name"));
    std::string focus = resolveSkill(args.at("focus"));
    if (registry.has(uid)) throw ProtocolError("EXISTS");
    journal_.capture(registry);
    registry.add(createUser(uid, name, focus));
    return {"OK REGISTER " + uid};
}

std::vector<std::string> OperationEngine::practice(const PairArgs &args) {
    std::string uid = validId(args.at("id"));
    std::string skill = resolveSkill(args.at("skill"));
    i64 points = parseInt(args.at("points"));
    if (points < 1 || points > 100) throw ProtocolError("RANGE");
    User &user = registry.get(uid);
    if (totalPoints(user) + points > MAX_TOTAL) throw ProtocolError("LIMIT");
    journal_.capture(registry);
    user.points[skill] += points;
    return {"OK PRACTICE " + uid + " " + skill + " " + std::to_string(points) +
            " total=" + std::to_string(user.points[skill])};
}

std::vector<std::string> OperationEngine::goal(const PairArgs &args) {
    std::string uid = validId(args.at("id"));
    std::string skill = resolveSkill(args.at("skill"));
    i64 target = parseInt(args.at("target"));
    if (target < 1 || target > 1000) throw ProtocolError("RANGE");
    User &user = registry.get(uid);
    journal_.capture(registry);
    user.goals[skill] = target;
    return {"OK GOAL " + uid + " " + skill + " " + std::to_string(target)};
}

std::vector<std::string> OperationEngine::rollback(const PairArgs &args) {
    std::string raw = args.has("steps") ? args.at("steps") : "1";
    i64 steps = parseInt(raw);
    if (steps < 1 || steps > 50) throw ProtocolError("RANGE");
    i64 restored = journal_.rollback(registry, steps);
    return {"OK ROLLBACK " + std::to_string(restored)};
}

}  // namespace engine
