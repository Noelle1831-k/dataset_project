#include "common.hpp"

namespace engine {

bool build_challenge(const InitValues &values, Challenge &out) {
    if (values.cid.empty() ||
        std::find(DIFFICULTIES.begin(), DIFFICULTIES.end(), values.difficulty) == DIFFICULTIES.end()) {
        return false;
    }
    if (values.size < 4 || values.size > 12 || values.energy < 0 || values.energy > 100) return false;
    if (values.limit < 1 || values.limit > 200 || values.target < 1 || values.target > 10000) return false;
    out = Challenge{};
    out.cid = values.cid;
    out.difficulty = values.difficulty;
    out.size = values.size;
    out.energy = values.energy;
    out.initial_energy = values.energy;
    out.limit = values.limit;
    out.target = values.target;
    return true;
}

int weight_of(const Challenge &challenge) {
    if (challenge.difficulty == "hard") return 3;
    if (challenge.difficulty == "normal") return 2;
    return 1;
}

int weighted_of(const Challenge &challenge) {
    return challenge.score * weight_of(challenge);
}

int progress_of(const Challenge &challenge) {
    const i64 value = static_cast<i64>(challenge.score) * 10000 / challenge.target;
    return static_cast<int>(std::min<i64>(value, 10000));
}

Snapshot snapshot_of(const Challenge &challenge) {
    return Snapshot{challenge.score, challenge.moves, challenge.energy, challenge.status};
}

void restore_challenge(Challenge &challenge, const Snapshot &snapshot) {
    challenge.score = snapshot.score;
    challenge.moves = snapshot.moves;
    challenge.energy = snapshot.energy;
    challenge.status = snapshot.status;
}

int stars_for(const Challenge &challenge) {
    if (challenge.status != "completed") return 0;
    if (challenge.moves <= challenge.limit / 2 && challenge.energy >= challenge.initial_energy / 2) return 3;
    if (challenge.moves <= challenge.limit) return 2;
    return 1;
}

bool is_finished(const Challenge &challenge) {
    return challenge.status != "active";
}

}  // namespace engine
