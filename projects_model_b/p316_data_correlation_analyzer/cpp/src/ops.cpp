#include "common.hpp"

using namespace std;

namespace engine {

namespace {

void takeId(const map<string, string> &kv, string &oid,
            map<string, string> &fields) {
    map<string, string>::const_iterator it = kv.find("id");
    if (it == kv.end()) {
        throw CliError("ARG");
    }
    oid = parseId(it->second);
    fields.clear();
    for (map<string, string>::const_iterator entry = kv.begin();
         entry != kv.end(); ++entry) {
        if (entry->first != "id") {
            fields[entry->first] = entry->second;
        }
    }
}

}  // namespace

vector<string> applyRegister(Registry &reg, Journal &journal,
                             const map<string, string> &kv) {
    string oid;
    map<string, string> fields;
    takeId(kv, oid, fields);
    Observation observation = buildObservation(oid, fields);
    Snapshot snapshot = reg.snapshot();
    reg.add(observation);
    journal.push(snapshot);
    ostringstream line;
    line << "OK REGISTER id=" << oid
         << " fields=" << observation.values.size()
         << " total=" << reg.count();
    return vector<string>(1, line.str());
}

vector<string> applyUpdate(Registry &reg, Journal &journal,
                           const map<string, string> &kv) {
    string oid;
    map<string, string> fields;
    takeId(kv, oid, fields);
    reg.require(oid);
    map<string, i64> patch = validatePatch(fields);
    Snapshot snapshot = reg.snapshot();
    int changed = reg.patch(oid, patch);
    journal.push(snapshot);
    const Observation &row = reg.require(oid);
    ostringstream line;
    line << "OK UPDATE id=" << oid << " fields=" << row.values.size()
         << " changed=" << changed << " total=" << reg.count();
    return vector<string>(1, line.str());
}

vector<string> applyRemove(Registry &reg, Journal &journal,
                           const map<string, string> &kv) {
    if (kv.size() != 1 || kv.find("id") == kv.end()) {
        throw CliError("ARG");
    }
    string oid = parseId(kv.find("id")->second);
    reg.require(oid);
    Snapshot snapshot = reg.snapshot();
    reg.remove(oid);
    journal.push(snapshot);
    ostringstream line;
    line << "OK REMOVE id=" << oid << " total=" << reg.count();
    return vector<string>(1, line.str());
}

vector<string> applyRollback(Registry &reg, Journal &journal,
                             const map<string, string> &kv) {
    for (map<string, string>::const_iterator it = kv.begin(); it != kv.end();
         ++it) {
        if (it->first != "n") {
            throw CliError("ARG");
        }
    }
    if (journal.depth() == 0) {
        throw CliError("NO_HISTORY");
    }
    i64 window = 1;
    map<string, string>::const_iterator it = kv.find("n");
    if (it != kv.end()) {
        window = parseBounded(it->second, 1, JOURNAL_LIMIT, "ARG");
    }
    int restored = 0;
    Snapshot snapshot = journal.pop(window, restored);
    if (restored > 0) {
        reg.restore(snapshot);
    }
    ostringstream line;
    line << "OK ROLLBACK restored=" << restored
         << " depth=" << journal.depth();
    return vector<string>(1, line.str());
}

}  // namespace engine
