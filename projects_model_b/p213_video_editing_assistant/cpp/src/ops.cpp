#include "common.hpp"

using namespace std;
using namespace engine;

static vector<string> error_lines(const ProtocolError &error) {
    return {"ERR " + error.code};
}

OperationEngine::OperationEngine(ClipRegistry &registry) : registry_(registry) {}

void OperationEngine::mark() {
    journal_.record(registry_.snapshot());
}

vector<string> OperationEngine::register_clip(const string &cid, i64 duration,
                                              i64 quality, i64 motion, i64 tilt) {
    if (registry_.has(cid)) {
        return {"ERR DUP_ID"};
    }
    try {
        const Clip clip = make_clip(cid, duration, quality, motion, tilt);
        mark();
        registry_.add(clip);
        return {"OK REGISTERED id=" + cid + " score=" + to_string(clip.score)
                + " action=" + clip.action};
    } catch (const ProtocolError &error) {
        return error_lines(error);
    }
}

vector<string> OperationEngine::update(const string &cid, optional<i64> quality,
                                      optional<i64> motion, optional<i64> tilt) {
    if (!registry_.has(cid)) {
        return {"ERR NOT_FOUND"};
    }
    try {
        const Clip clip = update_clip(*registry_.get(cid), quality, motion, tilt);
        mark();
        registry_.replace(clip);
        return {"OK UPDATED id=" + cid + " score=" + to_string(clip.score)
                + " action=" + clip.action};
    } catch (const ProtocolError &error) {
        return error_lines(error);
    }
}

vector<string> OperationEngine::remove(const string &cid) {
    if (!registry_.has(cid)) {
        return {"ERR NOT_FOUND"};
    }
    mark();
    registry_.drop(cid);
    return {"OK REMOVED id=" + cid};
}

vector<string> OperationEngine::rollback(i64 steps) {
    try {
        const vector<Clip> snapshot = journal_.undo(steps);
        registry_.restore(snapshot);
        return {"OK ROLLBACK steps=" + to_string(steps) + " restored="
                + to_string(registry_.size())};
    } catch (const ProtocolError &error) {
        return error_lines(error);
    }
}
