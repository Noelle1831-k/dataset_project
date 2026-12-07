#include "common.hpp"
using namespace std;
using namespace engine;

i64 Quest::total_target() const {
    i64 total = 0;
    for (i64 target : targets) total += target;
    return total;
}

i64 Quest::total_progress() const {
    i64 total = 0;
    for (i64 value : progress) total += value;
    return total;
}

i64 Quest::percent_bps() const {
    i64 denominator = total_target();
    if (denominator <= 0) return 0;
    return (total_progress() * 10000) / denominator;
}

bool Quest::all_objectives_done() const {
    for (size_t index = 0; index < targets.size(); ++index) {
        if (progress[index] < targets[index]) return false;
    }
    return true;
}

void Quest::refresh_status() {
    if (status == QuestState::Completed) return;
    status = all_objectives_done() ? QuestState::Ready : QuestState::Active;
}

string Quest::snapshot_row() const {
    return "id=" + id + " status=" + status_name(status) + " reward=" + to_string(reward) +
           " progress=" + to_string(total_progress()) + " percent=" + to_string(percent_bps());
}

string engine::status_name(QuestState state) {
    if (state == QuestState::Active) return "ACTIVE";
    if (state == QuestState::Ready) return "READY";
    if (state == QuestState::Completed) return "COMPLETED";
    return "UNKNOWN";
}

QuestState engine::status_value(const string& name) {
    if (name == "ACTIVE") return QuestState::Active;
    if (name == "READY") return QuestState::Ready;
    if (name == "COMPLETED") return QuestState::Completed;
    throw EngineError(Status::BadArg);
}

Quest engine::build_quest(const string& id, i64 reward, const vector<i64>& targets) {
    if (id.empty() || targets.size() < 1 || targets.size() > static_cast<size_t>(MAX_OBJECTIVES)) {
        throw EngineError(Status::BadArg);
    }
    if (reward < 0 || reward > MAX_REWARD) throw EngineError(Status::BadArg);
    for (i64 target : targets) {
        if (target < 1 || target > MAX_TARGET) throw EngineError(Status::BadArg);
    }
    Quest quest;
    quest.id = id;
    quest.reward = reward;
    quest.targets = targets;
    quest.progress.assign(targets.size(), 0);
    quest.status = QuestState::Active;
    return quest;
}

i64 engine::validate_progress(const Quest& quest, int objective_index, i64 amount) {
    if (quest.status != QuestState::Active) throw EngineError(Status::State);
    if (objective_index < 0 || objective_index >= static_cast<int>(quest.targets.size())) {
        throw EngineError(Status::BadArg);
    }
    if (amount < 1 || amount > MAX_AMOUNT) throw EngineError(Status::BadArg);
    if (quest.progress[objective_index] >= quest.targets[objective_index]) {
        throw EngineError(Status::State);
    }
    i64 remaining = quest.targets[objective_index] - quest.progress[objective_index];
    return std::min(amount, remaining);
}
