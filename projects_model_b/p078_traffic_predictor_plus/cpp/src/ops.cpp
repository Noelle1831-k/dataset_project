#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<string> OperationEngine::handle_register(const Pairs &pairs) {
    lex_reject_extra(pairs, {"id", "from", "to", "length", "speed",
                             "capacity", "volume", "incidents", "status"});
    Segment segment;
    segment.sid = lex_id(pairs, "id");
    segment.origin = lex_id(pairs, "from");
    segment.dest = lex_id(pairs, "to");
    segment.length_m = lex_int(pairs, "length", 1, 200000, true);
    segment.speed_kph = lex_int(pairs, "speed", 1, 200, true);
    segment.capacity_vph = lex_int(pairs, "capacity", 1, 100000, true);
    segment.volume_vph = lex_int(pairs, "volume", 0, 100000, false, 0);
    segment.incidents = lex_int(pairs, "incidents", 0, 10, false, 0);
    segment.status = lex_status(pairs, OPEN);
    segment.seq = repository_.allocate_seq();
    if (!dom_invariant(segment)) {
        throw EngineError("STATE");
    }
    repository_.add(segment);
    journal_.record("REGISTER", segment.sid, nullptr, &segment);
    return mutation_lines("REGISTER", segment);
}

vector<string> OperationEngine::handle_update(const Pairs &pairs) {
    lex_reject_extra(pairs, {"id", "from", "to", "length", "speed",
                             "capacity", "volume", "incidents", "status"});
    const string sid = lex_id(pairs, "id");
    const vector<string> editable = {"from", "to", "length", "speed",
                                     "capacity", "volume", "incidents", "status"};
    bool changing = false;
    for (const string &key : editable) {
        if (pairs.count(key) != 0) {
            changing = true;
        }
    }
    if (!changing) {
        throw EngineError("SYNTAX");
    }
    const Segment before = repository_.get(sid);
    Segment after = before;
    after.origin = lex_id(pairs, "from", false, before.origin);
    after.dest = lex_id(pairs, "to", false, before.dest);
    after.length_m = lex_int(pairs, "length", 1, 200000, false, before.length_m);
    after.speed_kph = lex_int(pairs, "speed", 1, 200, false, before.speed_kph);
    after.capacity_vph = lex_int(pairs, "capacity", 1, 100000, false, before.capacity_vph);
    after.volume_vph = lex_int(pairs, "volume", 0, 100000, false, before.volume_vph);
    after.incidents = lex_int(pairs, "incidents", 0, 10, false, before.incidents);
    after.status = lex_status(pairs, before.status);
    if (!dom_invariant(after)) {
        throw EngineError("STATE");
    }
    repository_.restore(after);
    journal_.record("UPDATE", sid, &before, &after);
    return mutation_lines("UPDATE", after);
}

vector<string> OperationEngine::handle_remove(const Pairs &pairs) {
    lex_reject_extra(pairs, {"id"});
    const string sid = lex_id(pairs, "id");
    const Segment before = repository_.get(sid);
    repository_.drop(sid);
    journal_.record("REMOVE", sid, &before, nullptr);
    return {"OK REMOVE id=" + sid};
}

vector<string> OperationEngine::handle_rollback(const Pairs &pairs) {
    lex_reject_extra(pairs, {"n"});
    const i64 count = lex_int(pairs, "n", 1, 100, false, 1);
    if (journal_.empty()) {
        throw EngineError("EMPTY");
    }
    const i64 reverted = journal_.rewind(repository_, count);
    return {"OK ROLLBACK reverted=" + to_string(reverted) +
            " remaining=" + to_string(journal_.size())};
}

bool OperationEngine::requires_alert(const Segment &segment) const {
    return segment.status == CLOSED || dom_congestion_bps(segment, 1) >= 8500;
}

vector<string> OperationEngine::mutation_lines(const string &verb,
                                               const Segment &segment) const {
    vector<string> lines = {"OK " + verb + " id=" + segment.sid};
    if (requires_alert(segment)) {
        lines.push_back("ALERT id=" + segment.sid + " congestion_bps=" +
                        to_string(dom_congestion_bps(segment, 1)));
    }
    return lines;
}

}  // namespace engine
