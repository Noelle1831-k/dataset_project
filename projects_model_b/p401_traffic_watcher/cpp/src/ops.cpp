#include "common.hpp"

namespace engine {
using namespace std;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::registerSegment(
    const map<string, string> &params) {
    ensureKeys(params, set<string>{"id", "name", "speed", "flow", "occ"});
    string segmentId = decodeId(params, "id");
    string name = decodeName(params);
    i64 speed = decodeInt(params, "speed", 0, true, 0, 200);
    i64 flow = decodeInt(params, "flow", 0, true, 0, 10000);
    i64 occ = decodeInt(params, "occ", 0, true, 0, 10000);
    Segment segment = buildSegment(segmentId, name, speed, flow, occ);
    registry_.add(segment);
    journal_.record("REGISTER", segment);
    return vector<string>{actionLine("REGISTER", segment)};
}

vector<string> OperationEngine::updateSegment(
    const map<string, string> &params) {
    ensureKeys(params, set<string>{"id", "speed", "flow", "occ"});
    string segmentId = decodeId(params, "id");
    i64 speed = decodeInt(params, "speed", 0, true, 0, 200);
    i64 flow = decodeInt(params, "flow", 0, true, 0, 10000);
    i64 occ = decodeInt(params, "occ", 0, true, 0, 10000);
    const Segment *previous = registry_.get(segmentId);
    if (previous == nullptr) {
        throw ProtocolError(Status::NotFound);
    }
    Segment old = *previous;
    Segment fresh = withObservation(old, speed, flow, occ);
    registry_.restore(fresh);
    journal_.record("UPDATE", old);
    return vector<string>{actionLine("UPDATE", fresh)};
}

vector<string> OperationEngine::removeSegment(
    const map<string, string> &params) {
    ensureKeys(params, set<string>{"id"});
    string segmentId = decodeId(params, "id");
    const Segment *previous = registry_.get(segmentId);
    if (previous == nullptr) {
        throw ProtocolError(Status::NotFound);
    }
    Segment old = *previous;
    registry_.remove(segmentId);
    journal_.record("REMOVE", old);
    return vector<string>{"OK REMOVE id=" + segmentId};
}

vector<string> OperationEngine::rollback(
    const map<string, string> &params) {
    ensureKeys(params, set<string>{"steps"});
    i64 steps = decodeInt(params, "steps", 0, true, 1, 8);
    pair<size_t, size_t> result = journal_.replay(registry_, steps);
    string line = "OK ROLLBACK applied=" + to_string(result.first) +
                  " remaining=" + to_string(result.second);
    return vector<string>{line};
}

}  // namespace engine
