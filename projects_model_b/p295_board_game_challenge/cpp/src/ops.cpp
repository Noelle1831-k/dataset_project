#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Status OperationEngine::init(const std::unordered_map<std::string, std::string> &fields,
                             Challenge *&out) {
    if (!require_fields(fields, INIT_KEYS)) return Status::BadArg;
    std::string cid;
    std::string difficulty;
    i64 size = 0;
    i64 energy = 0;
    i64 limit = 0;
    i64 target = 0;
    if (!decode_id(fields.at("id"), cid) ||
        !decode_choice(fields.at("difficulty"), DIFFICULTIES, difficulty) ||
        !decode_int(fields.at("size"), 4, 12, size) ||
        !decode_int(fields.at("energy"), 0, 100, energy) ||
        !decode_int(fields.at("limit"), 1, 200, limit) ||
        !decode_int(fields.at("target"), 1, 10000, target)) {
        return Status::BadArg;
    }
    InitValues values{cid, difficulty, static_cast<int>(size), static_cast<int>(energy),
                      static_cast<int>(limit), static_cast<int>(target)};
    Challenge challenge;
    if (!build_challenge(values, challenge) || !registry_.add(challenge)) return Status::BadArg;
    out = registry_.get(cid);
    return Status::Ok;
}

Status OperationEngine::move(const std::unordered_map<std::string, std::string> &fields,
                             Challenge *&out) {
    if (!require_fields(fields, {"id", "points", "cost"})) return Status::BadArg;
    std::string cid;
    i64 points = 0;
    i64 cost = 0;
    if (!decode_id(fields.at("id"), cid) ||
        !decode_int(fields.at("points"), 0, 1000, points) ||
        !decode_int(fields.at("cost"), 0, 100, cost)) {
        return Status::BadArg;
    }
    Challenge *challenge = registry_.get(cid);
    if (challenge == nullptr) return Status::NotFound;
    if (is_finished(*challenge)) return Status::State;
    if (static_cast<int>(cost) > challenge->energy) return Status::Energy;
    if (challenge->moves + 1 > challenge->limit) return Status::Limit;
    journal_.record(cid, snapshot_of(*challenge));
    challenge->moves += 1;
    challenge->energy -= static_cast<int>(cost);
    challenge->score += static_cast<int>(points);
    if (challenge->score >= challenge->target) {
        challenge->status = "completed";
    } else if (challenge->energy == 0 || challenge->moves == challenge->limit) {
        challenge->status = "failed";
    }
    out = challenge;
    return Status::Ok;
}

Status OperationEngine::undo(const std::unordered_map<std::string, std::string> &fields,
                             Challenge *&out) {
    if (!require_fields(fields, {"id"})) return Status::BadArg;
    std::string cid;
    if (!decode_id(fields.at("id"), cid)) return Status::BadArg;
    Challenge *challenge = registry_.get(cid);
    if (challenge == nullptr) return Status::NotFound;
    Snapshot snapshot;
    if (!journal_.rollback(cid, snapshot)) return Status::Empty;
    restore_challenge(*challenge, snapshot);
    out = challenge;
    return Status::Ok;
}

Registry &OperationEngine::registry() {
    return registry_;
}

}  // namespace engine
