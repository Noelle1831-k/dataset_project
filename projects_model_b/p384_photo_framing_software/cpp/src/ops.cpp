#include "common.hpp"

using namespace std;

namespace engine {

namespace {
constexpr int kMaxFrames = 256;
}

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::register_frame(const Frame& frame) {
    if (registry_.count() >= kMaxFrames) throw ProtocolError{Status::Empty, "EMPTY"};
    if (registry_.contains(frame.frame_id)) throw ProtocolError{Status::BadArg, "CONFLICT"};
    journal_.record(registry_.snapshot());
    registry_.add(frame);
    return "OK REGISTER " + frame.frame_id + " rev=" + to_string(journal_.bump());
}

string OperationEngine::update(
    const string& id,
    const vector<pair<string, string>>& changes) {
    Frame candidate = registry_.get(id);
    for (const auto& change : changes) {
        candidate = candidate.with_field(change.first, change.second);
    }
    journal_.record(registry_.snapshot());
    registry_.replace(candidate);
    return "OK UPDATE " + id + " rev=" + to_string(journal_.bump());
}

string OperationEngine::remove(const string& id) {
    registry_.get(id);
    journal_.record(registry_.snapshot());
    registry_.remove(id);
    return "OK REMOVE " + id + " rev=" + to_string(journal_.bump());
}

string OperationEngine::rollback(size_t steps) {
    if (steps < 1 || steps > journal_.depth()) {
        throw ProtocolError{Status::BadArg, "ROLLBACK_RANGE"};
    }
    const FrameMap restored = journal_.rewind(steps);
    registry_.restore(restored);
    return "OK ROLLBACK steps=" + to_string(steps) + " frames="
        + to_string(registry_.count()) + " rev=" + to_string(journal_.bump());
}

string OperationEngine::policy_band(const Frame& frame) const {
    const i64 score = frame.score();
    if (score >= 1200) return "studio";
    if (score >= 600) return "portrait";
    return "casual";
}

}  // namespace engine
