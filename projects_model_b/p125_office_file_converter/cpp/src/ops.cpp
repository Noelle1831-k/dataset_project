#include "common.hpp"
using namespace std;
using namespace engine;

Status OperationEngine::registerJob(const vector<string>& args, Record& output) {
    if (args.size() != 5 && args.size() != 6) return Status::BadSyntax;
    string id, kind, src, dst;
    if (!lex::decodeId(args[0], id)) return Status::BadId;
    if (!lex::decodeWord(args[1], dom::allKinds(), kind)) return Status::BadKind;
    if (!lex::decodeWord(args[2], dom::formatsFor(kind), src) ||
        !lex::decodeWord(args[3], dom::formatsFor(kind), dst)) return Status::BadFormat;
    i64 size = 0, priority = 0;
    if (!lex::decodeInt(args[4], 1, 1000000, size)) return Status::BadValue;
    if (args.size() == 6 && !lex::decodeInt(args[5], 0, 5, priority)) return Status::BadValue;
    if (registry_.find(id) != nullptr) return Status::Duplicate;
    output = dom::buildRecord(id, kind, src, dst, size, priority);
    registry_.add(output);
    return Status::Ok;
}

Status OperationEngine::update(const vector<string>& args, string& id, i64& changes) {
    if (args.size() < 2) return Status::BadSyntax;
    if (!lex::decodeId(args[0], id)) return Status::BadId;
    Record* record = registry_.find(id);
    if (record == nullptr) return Status::NotFound;
    map<string, string> pending;
    static const vector<string> fields = {"priority", "size", "dst", "status"};
    static const vector<string> statuses = {"queued", "converted", "failed"};
    for (size_t index = 1; index < args.size(); ++index) {
        string key, value, decoded;
        if (!lex::splitAssignment(args[index], key, value) ||
            find(fields.begin(), fields.end(), key) == fields.end()) return Status::BadField;
        if (key == "priority") {
            i64 number = 0;
            if (!lex::decodeInt(value, 0, 5, number)) return Status::BadValue;
            decoded = to_string(number);
        } else if (key == "size") {
            i64 number = 0;
            if (!lex::decodeInt(value, 1, 1000000, number)) return Status::BadValue;
            decoded = to_string(number);
        } else if (key == "dst") {
            if (!lex::decodeWord(value, dom::formatsFor(record->kind), decoded)) {
                return Status::BadValue;
            }
        } else if (!lex::decodeWord(value, statuses, decoded)) {
            return Status::BadValue;
        }
        pending[key] = decoded;
    }
    for (const auto& pair : pending) {
        if (pair.first == "priority") record->priority = stoll(pair.second);
        else if (pair.first == "size") record->size = stoll(pair.second);
        else if (pair.first == "dst") record->dst = pair.second;
        else record->status = pair.second;
    }
    changes = static_cast<i64>(pending.size());
    return Status::Ok;
}

Status OperationEngine::remove(const vector<string>& args, string& id) {
    if (args.size() != 1) return Status::BadSyntax;
    if (!lex::decodeId(args[0], id)) return Status::BadId;
    if (!registry_.remove(id)) return Status::NotFound;
    return Status::Ok;
}

Status OperationEngine::convert(const vector<string>& args, string& id, i64& score) {
    if (args.size() != 1 && args.size() != 2) return Status::BadSyntax;
    if (!lex::decodeId(args[0], id)) return Status::BadId;
    string profile = "balanced";
    if (args.size() == 2 && !lex::decodeWord(args[1], {"fast", "balanced", "quality"}, profile)) {
        return Status::BadValue;
    }
    Record* record = registry_.find(id);
    if (record == nullptr) return Status::NotFound;
    score = dom::computeScore(record->kind, record->size, profile);
    record->score = score;
    record->attempts += 1;
    record->status = "converted";
    return Status::Ok;
}
