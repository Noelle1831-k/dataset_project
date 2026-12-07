#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine() {
    journal_.reset(payload());
}

Snapshot OperationEngine::payload() const {
    Snapshot snapshot;
    snapshot.registry = registry_;
    snapshot.xp = xp_;
    snapshot.revision = revision_;
    return snapshot;
}

void OperationEngine::commit() {
    if (!journal_.can_checkpoint()) throw EngineError(Status::Full);
    revision_ += 1;
    journal_.checkpoint(payload());
}

vector<string> OperationEngine::register_quest(const string& id, i64 reward,
                                               const vector<i64>& targets) {
    if (registry_.find(id) != nullptr) throw EngineError(Status::Duplicate);
    if (registry_.size() >= MAX_QUESTS) throw EngineError(Status::Full);
    Quest quest = build_quest(id, reward, targets);
    registry_.add(std::move(quest));
    commit();
    return {"OK REGISTER id=" + id + " objectives=" + to_string(targets.size()) +
            " reward=" + to_string(reward)};
}

vector<string> OperationEngine::advance(const string& id, int objective_no, i64 amount) {
    Quest* quest = registry_.find(id);
    if (quest == nullptr) throw EngineError(Status::NotFound);
    if (objective_no < 1 || objective_no > static_cast<int>(quest->targets.size())) {
        throw EngineError(Status::BadArg);
    }
    if (amount < 1 || amount > MAX_AMOUNT) throw EngineError(Status::BadArg);
    QuestState old_status = quest->status;
    int index = objective_no - 1;
    i64 applied = validate_progress(*quest, index, amount);
    quest->progress[static_cast<size_t>(index)] += applied;
    quest->refresh_status();
    commit();
    vector<string> lines;
    lines.push_back("OK ADVANCE id=" + id + " obj=" + to_string(objective_no) +
                    " progress=" + to_string(quest->progress[static_cast<size_t>(index)]) +
                    " target=" + to_string(quest->targets[static_cast<size_t>(index)]) +
                    " percent=" + to_string(quest->percent_bps()) +
                    " status=" + (quest->status == QuestState::Ready ? "READY" : "ACTIVE"));
    if (old_status == QuestState::Active && quest->status == QuestState::Ready) {
        lines.push_back("ALERT READY id=" + id);
    }
    return lines;
}

vector<string> OperationEngine::complete(const string& id) {
    Quest* quest = registry_.find(id);
    if (quest == nullptr) throw EngineError(Status::NotFound);
    if (quest->status != QuestState::Ready) throw EngineError(Status::State);
    quest->status = QuestState::Completed;
    xp_ += quest->reward;
    commit();
    return {"OK COMPLETE id=" + id + " earned=" + to_string(quest->reward) +
            " total=" + to_string(xp_)};
}

vector<string> OperationEngine::rollback(i64 steps) {
    if (steps < 1 || steps > MAX_ROLLBACK) throw EngineError(Status::BadArg);
    if (revision_ == 0) throw EngineError(Status::Empty);
    i64 actual = std::min(steps, revision_);
    i64 target = revision_ - actual;
    Snapshot state = journal_.restore(target);
    registry_ = state.registry;
    xp_ = state.xp;
    revision_ = state.revision;
    journal_.truncate(target);
    return {"OK ROLLBACK rev=" + to_string(revision_) + " undone=" + to_string(actual)};
}
