#include "common.hpp"
using namespace std;
using namespace engine;

Status SearchService::parse(const vector<string>& args, Query& query) const {
    static const vector<string> sortKeys = {
        "id", "kind", "src", "dst", "size", "priority", "status", "score"
    };
    for (const string& token : args) {
        string key, value, decoded;
        if (!lex::splitAssignment(token, key, value)) return Status::BadSyntax;
        if (key == "kind" || key == "src" || key == "dst" || key == "status") {
            vector<string> allowed = key == "kind" ? dom::allKinds() :
                key == "status" ? vector<string>{"queued", "converted", "failed"} : dom::allFormats();
            if (!lex::decodeWord(value, allowed, decoded)) return Status::BadValue;
            if (key == "kind") { query.hasKind = true; query.kind = decoded; }
            else if (key == "src") { query.hasSrc = true; query.src = decoded; }
            else if (key == "dst") { query.hasDst = true; query.dst = decoded; }
            else { query.hasStatus = true; query.status = decoded; }
        } else if (key == "min_size" || key == "max_size") {
            i64 number = 0;
            if (!lex::decodeInt(value, 0, 1000000, number)) return Status::BadValue;
            if (key == "min_size") { query.hasMinSize = true; query.minSize = number; }
            else { query.hasMaxSize = true; query.maxSize = number; }
        } else if (key == "min_score") {
            if (!lex::decodeInt(value, 0, 1000, query.minScore)) return Status::BadValue;
            query.hasMinScore = true;
        } else if (key == "sort") {
            if (!lex::decodeWord(value, sortKeys, query.sortKey)) return Status::BadValue;
        } else if (key == "order") {
            if (!lex::decodeWord(value, {"asc", "desc"}, query.order)) return Status::BadValue;
        } else if (key == "top") {
            if (!lex::decodeInt(value, 0, 100, query.top)) return Status::BadValue;
        } else {
            return Status::BadField;
        }
    }
    return Status::Ok;
}

bool SearchService::matches(const Record& record, const Query& query) {
    if (query.hasKind && record.kind != query.kind) return false;
    if (query.hasSrc && record.src != query.src) return false;
    if (query.hasDst && record.dst != query.dst) return false;
    if (query.hasStatus && record.status != query.status) return false;
    if (query.hasMinSize && record.size < query.minSize) return false;
    if (query.hasMaxSize && record.size > query.maxSize) return false;
    if (query.hasMinScore && record.score < query.minScore) return false;
    return true;
}

Status SearchService::run(const vector<string>& args, vector<Record>& selected,
                          i64& count) const {
    Query query;
    Status code = parse(args, query);
    if (code != Status::Ok) return code;
    vector<Record> chosen;
    for (const Record& record : registry_.all()) {
        if (matches(record, query)) chosen.push_back(record);
    }
    bool descending = query.order == "desc";
    string key = query.sortKey;
    auto value = [&key](const Record& record) -> i64 {
        if (key == "size") return record.size;
        if (key == "priority") return record.priority;
        if (key == "score") return record.score;
        return 0;
    };
    sort(chosen.begin(), chosen.end(), [&](const Record& left, const Record& right) {
        if (key == "id" || key == "kind" || key == "src" || key == "dst" || key == "status") {
            string a = key == "id" ? left.id : key == "kind" ? left.kind :
                       key == "src" ? left.src : key == "dst" ? left.dst : left.status;
            string b = key == "id" ? right.id : key == "kind" ? right.kind :
                       key == "src" ? right.src : key == "dst" ? right.dst : right.status;
            if (a != b) return descending ? a > b : a < b;
        } else if (value(left) != value(right)) {
            return descending ? value(left) > value(right) : value(left) < value(right);
        }
        return left.id < right.id;
    });
    selected.clear();
    for (const Record& record : chosen) {
        if (static_cast<i64>(selected.size()) >= query.top) break;
        selected.push_back(record);
    }
    count = static_cast<i64>(selected.size());
    return Status::Ok;
}
