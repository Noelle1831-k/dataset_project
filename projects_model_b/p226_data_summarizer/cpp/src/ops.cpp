#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
constexpr i64 kMaxId = 1000000;
constexpr int kMaxRollback = 100;

vector<string> record_args(const vector<string>& args) {
    if (args.size() != 4) throw ProtocolError{Status::Syntax};
    return args;
}
}

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::add(const vector<string>& args) {
    const vector<string> row = record_args(args);
    const Record record = make_record(row[0], row[1], row[2], row[3]);
    if (registry_.get(record.id) != nullptr) throw ProtocolError{Status::Duplicate};
    journal_.capture(registry_);
    registry_.add(record);
    return {"OK ADD id=" + to_string(record.id) + " group=" + record.group +
            " value=" + to_string(record.value) + " tag=" + record.tag +
            " revision=" + to_string(registry_.revision())};
}

vector<string> OperationEngine::update(const vector<string>& args) {
    const vector<string> row = record_args(args);
    const Record record = make_record(row[0], row[1], row[2], row[3]);
    if (registry_.get(record.id) == nullptr) throw ProtocolError{Status::NotFound};
    journal_.capture(registry_);
    registry_.update(record);
    return {"OK UPDATE id=" + to_string(record.id) + " group=" + record.group +
            " value=" + to_string(record.value) + " tag=" + record.tag +
            " revision=" + to_string(registry_.revision())};
}

vector<string> OperationEngine::remove(const vector<string>& args) {
    if (args.size() != 1) throw ProtocolError{Status::Syntax};
    const i64 id = parse_integer(args[0], 1, kMaxId, Status::BadId);
    if (registry_.get(id) == nullptr) throw ProtocolError{Status::NotFound};
    journal_.capture(registry_);
    registry_.remove(id);
    return {"OK REMOVE id=" + to_string(id) +
            " revision=" + to_string(registry_.revision())};
}

vector<string> OperationEngine::rollback(const vector<string>& args) {
    if (args.size() > 1) throw ProtocolError{Status::Syntax};
    const int steps = args.empty() ? 1
        : static_cast<int>(parse_integer(args[0], 1, kMaxRollback, Status::BadArg));
    const int restored = journal_.rollback(registry_, steps);
    if (restored == 0) throw ProtocolError{Status::EmptyHistory};
    return {"OK ROLLBACK restored=" + to_string(restored) +
            " revision=" + to_string(registry_.revision())};
}

vector<string> OperationEngine::handle(const string& command,
                                       const vector<string>& args) {
    if (command == "ADD") return add(args);
    if (command == "UPDATE") return update(args);
    if (command == "REMOVE") return remove(args);
    if (command == "ROLLBACK") return rollback(args);
    throw ProtocolError{Status::UnknownCommand};
}
