#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(Registry &registry) : registry_(registry) {}

Status OperationEngine::enlist(const Operative &operative) {
    if (!registry_.insert(operative)) {
        return Status::Duplicate;
    }
    return Status::Ok;
}

Status OperationEngine::reload(Operative *operative,
                               const LoadoutPatch &patch) {
    if (operative == nullptr) {
        return Status::NotFound;
    }
    if (operative->status != STATUS_READY) {
        return Status::Locked;
    }
    if (patch.setRifle) {
        operative->rifle = patch.rifle;
    }
    if (patch.setSkill) {
        operative->skill = patch.skill;
    }
    if (patch.setStealth) {
        operative->stealth = patch.stealth;
    }
    if (patch.setRange) {
        operative->range = patch.range;
    }
    return Status::Ok;
}

Status OperationEngine::engage(Operative *operative, i64 distance, i64 &hit,
                               i64 &points, i64 &total) {
    if (operative == nullptr) {
        return Status::NotFound;
    }
    if (operative->status == STATUS_KIA) {
        return Status::Kia;
    }
    const bool struck = engagementIsHit(operative->skill, operative->stealth,
                                        operative->range, distance);
    points = 0;
    operative->shots += 1;
    if (struck) {
        points = computePoints(operative->skill, operative->range,
                               operative->rifle);
        operative->hits += 1;
        operative->score += points;
    }
    operative->status = STATUS_DEPLOYED;
    hit = struck ? 1 : 0;
    total = operative->score;
    return Status::Ok;
}

Status OperationEngine::standdown(Operative *operative, i64 &shots,
                                  i64 &hits) {
    if (operative == nullptr) {
        return Status::NotFound;
    }
    if (operative->status != STATUS_DEPLOYED) {
        return Status::NotDeployed;
    }
    operative->status = STATUS_READY;
    shots = operative->shots;
    hits = operative->hits;
    return Status::Ok;
}

}  // namespace engine
