#include "common.hpp"

using namespace std;
using namespace engine;

static const char *kUpdatable[] = {"flow", "accidents", "quality"};
static const i64 kLimits[3][2] = {{0, 1000}, {0, 100}, {0, 100}};

void OperationEngine::commit() {
    repo_.bump();
    journal_.record(repo_.snapshot());
}

string OperationEngine::registerSegment(const map<string, string> &pairs) {
    string sid = decodeName(pairs, "id", false);
    string a = decodeName(pairs, "a", true);
    string b = decodeName(pairs, "b", true);
    vector<string> classes = {"HWY", "ART", "LOC"};
    string cls = decodeEnum(pairs, "class", classes, true);
    i64 length = decodeInt(pairs, "length", 1, 100000, true);
    i64 quality = decodeInt(pairs, "quality", 0, 100, false, 100);
    if (repo_.has(sid)) {
        fail(Status::Duplicate);
    }
    Segment seg = buildSegment(sid, a, b, cls, length, quality);
    repo_.put(seg);
    commit();
    ostringstream out;
    out << "OK REGISTER id=" << seg.sid << " count=" << repo_.count();
    return out.str();
}

string OperationEngine::updateSegment(const map<string, string> &pairs) {
    string sid = decodeName(pairs, "id", false);
    Segment *seg = repo_.find(sid);
    if (seg == nullptr) {
        fail(Status::NotFound);
    }
    map<string, i64> changes;
    for (int i = 0; i < 3; ++i) {
        if (hasKey(pairs, kUpdatable[i])) {
            changes[kUpdatable[i]] =
                decodeInt(pairs, kUpdatable[i], kLimits[i][0], kLimits[i][1], true);
        }
    }
    if (changes.empty()) {
        fail(Status::BadArg);
    }
    for (const auto &change : changes) {
        if (change.first == "flow") {
            seg->flow = change.second;
        } else if (change.first == "accidents") {
            seg->accidents = change.second;
        } else {
            seg->quality = change.second;
        }
    }
    commit();
    if (seg->congested() &&
        find(alerts_.begin(), alerts_.end(), seg->sid) == alerts_.end()) {
        alerts_.push_back(seg->sid);
    }
    ostringstream out;
    out << "OK UPDATE id=" << seg->sid << " flow=" << seg->flow
        << " accidents=" << seg->accidents << " quality=" << seg->quality
        << " rev=" << repo_.revision();
    return out.str();
}

string OperationEngine::removeSegment(const map<string, string> &pairs) {
    string sid = decodeName(pairs, "id", false);
    if (!repo_.has(sid)) {
        fail(Status::NotFound);
    }
    repo_.drop(sid);
    commit();
    auto it = find(alerts_.begin(), alerts_.end(), sid);
    if (it != alerts_.end()) {
        alerts_.erase(it);
    }
    ostringstream out;
    out << "OK REMOVE id=" << sid << " count=" << repo_.count()
        << " rev=" << repo_.revision();
    return out.str();
}

string OperationEngine::inspectSegment(const map<string, string> &pairs) {
    string sid = decodeName(pairs, "id", false);
    const Segment *seg = repo_.find(sid);
    if (seg == nullptr) {
        fail(Status::NotFound);
    }
    return renderSegment(*seg);
}

string OperationEngine::rollback(const map<string, string> &pairs) {
    i64 steps = decodeInt(pairs, "steps", 1, 50, false, 1);
    if (!journal_.canRewind(steps)) {
        fail(Status::Empty);
    }
    Snapshot snap = journal_.rewind(steps);
    repo_.restore(snap);
    ostringstream out;
    out << "OK ROLLBACK steps=" << steps << " depth=" << journal_.depth()
        << " count=" << repo_.count() << " rev=" << repo_.revision();
    return out.str();
}

Registry &OperationEngine::repo() {
    return repo_;
}

const Registry &OperationEngine::repo() const {
    return repo_;
}

JournalLog &OperationEngine::journal() {
    return journal_;
}
