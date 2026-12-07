#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> failure(Status status) {
    return {"ERR " + string(status_code(status))};
}

void check_keys(const map<string, string> &args, initializer_list<const char *> allowed) {
    for (const auto &entry : args) {
        bool known = false;
        for (const char *key : allowed) {
            if (entry.first == key) {
                known = true;
                break;
            }
        }
        if (!known) throw LexError("SYNTAX");
    }
}

void require_keys(const map<string, string> &args, initializer_list<const char *> required) {
    for (const char *key : required) {
        if (args.find(key) == args.end()) throw LexError("BAD_ARG");
    }
}

}  // namespace

vector<string> OperationEngine::create(const map<string, string> &args) {
    try {
        check_keys(args, {"id", "name", "values", "sensitivity"});
        require_keys(args, {"id", "name", "values"});
        const string ident = decode_id(args.at("id"));
        const string name = decode_id(args.at("name"));
        const vector<i64> values = decode_values(args.at("values"));
        const int sensitivity = static_cast<int>(
            decode_int(args.count("sensitivity") ? args.at("sensitivity") : "50", 1, 100));
        if (registry_.contains(ident)) return failure(Status::Duplicate);
        const Dataset dataset = build_dataset(ident, name, values, sensitivity);
        registry_.put(dataset);
        journal_.record_create(ident);
        ostringstream line;
        line << "OK REGISTER id=" << ident << " n=" << values.size();
        return {line.str()};
    } catch (const exception &) {
        return failure(Status::BadArg);
    }
}

vector<string> OperationEngine::update(const map<string, string> &args) {
    try {
        check_keys(args, {"id", "add"});
        require_keys(args, {"id", "add"});
        const string ident = decode_id(args.at("id"));
        const i64 value = decode_int(args.at("add"), 0, 1000000);
        Dataset *dataset = registry_.find(ident);
        if (dataset == nullptr) return failure(Status::NotFound);
        if (dataset->values.size() >= 32) return failure(Status::BadArg);
        journal_.record_update(*dataset);
        dataset->values.push_back(value);
        ostringstream line;
        line << "OK UPDATE id=" << ident << " n=" << dataset->values.size();
        return {line.str()};
    } catch (const exception &) {
        return failure(Status::BadArg);
    }
}

vector<string> OperationEngine::remove(const map<string, string> &args) {
    try {
        check_keys(args, {"id"});
        require_keys(args, {"id"});
        const string ident = decode_id(args.at("id"));
        const Dataset *dataset = registry_.find(ident);
        if (dataset == nullptr) return failure(Status::NotFound);
        journal_.record_remove(*dataset);
        registry_.remove(ident);
        return {"OK REMOVE id=" + ident};
    } catch (const exception &) {
        return failure(Status::BadArg);
    }
}

vector<string> OperationEngine::rollback(const map<string, string> &args) {
    int steps = 0;
    try {
        check_keys(args, {"steps"});
        require_keys(args, {"steps"});
        steps = static_cast<int>(decode_int(args.at("steps"), 1, 64));
    } catch (const exception &) {
        return failure(Status::BadArg);
    }
    if (static_cast<size_t>(steps) > journal_.count()) return failure(Status::Empty);
    const int restored = journal_.rollback(registry_, steps);
    ostringstream line;
    line << "OK ROLLBACK steps=" << steps << " restored=" << restored;
    return {line.str()};
}

Registry &OperationEngine::registry() {
    return registry_;
}

const Registry &OperationEngine::registry() const {
    return registry_;
}
