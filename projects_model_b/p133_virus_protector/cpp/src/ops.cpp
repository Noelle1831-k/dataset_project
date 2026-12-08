#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
constexpr i64 MAX_RISK = 10000;
constexpr i64 RELEASE_LIMIT = 7000;
const string ERR_ARG = "ERR ARG";
const string ERR_EXISTS = "ERR EXISTS";
const string ERR_NOT_FOUND = "ERR NOT_FOUND";
const string ERR_STATE = "ERR STATE";
const string ERR_POLICY = "ERR POLICY";
const string ERR_EMPTY = "ERR EMPTY";
}  // namespace

Engine::Engine(Registry &repo, Journal &journal)
    : repo_(repo), journal_(journal) {}

string Engine::register_item(const vector<string> &args) {
    if (args.size() != 3) return ERR_ARG;
    const string &id = args[0];
    const string &zone = args[1];
    if (!valid_id(id) || !valid_zone(zone)) return ERR_ARG;
    i64 risk = 0;
    if (!parse_bounded(args[2], 0, MAX_RISK, risk)) return ERR_ARG;
    if (repo_.find(id) != nullptr) return ERR_EXISTS;
    repo_.add(make_threat(id, zone, risk));
    journal_.push("REGISTER", id, Snapshot{false, Threat{}});
    return "OK REGISTER " + id + " zone=" + zone +
           " risk=" + to_string(risk);
}

string Engine::scan(const vector<string> &args) {
    if (args.size() != 2 || !valid_id(args[0])) return ERR_ARG;
    const string &id = args[0];
    Threat *item = repo_.find(id);
    if (item == nullptr) return ERR_NOT_FOUND;
    i64 delta = 0;
    if (!parse_bounded(args[1], 1, 5000, delta)) return ERR_ARG;
    const Snapshot before{true, clone_threat(*item)};
    item->risk = min(MAX_RISK, item->risk + delta);
    item->threats += delta / 500;
    item->scans += 1;
    if (quarantine_trigger(item->risk)) item->quarantined = true;
    journal_.push("SCAN", id, before);
    const int alert = alert_trigger(item->risk) ? 1 : 0;
    return "OK SCAN " + id + " risk=" + to_string(item->risk) +
           " threats=" + to_string(item->threats) +
           " scans=" + to_string(item->scans) +
           " status=" + status_token(*item) +
           " alert=" + to_string(alert);
}

string Engine::quarantine(const vector<string> &args) {
    if (args.size() != 2 || !valid_id(args[0])) return ERR_ARG;
    const string &id = args[0];
    string mode = args[1];
    for (char &ch : mode) ch = static_cast<char>(toupper(ch));
    if (mode != "ON" && mode != "OFF") return ERR_ARG;
    Threat *item = repo_.find(id);
    if (item == nullptr) return ERR_NOT_FOUND;
    if ((mode == "ON" && item->quarantined) ||
        (mode == "OFF" && !item->quarantined)) {
        return ERR_STATE;
    }
    if (mode == "OFF" && item->risk > RELEASE_LIMIT) return ERR_POLICY;
    const Snapshot before{true, clone_threat(*item)};
    item->quarantined = mode == "ON";
    journal_.push("QUARANTINE", id, before);
    return "OK QUARANTINE " + id + " state=" + mode +
           " risk=" + to_string(item->risk);
}

string Engine::rollback(const vector<string> &args) {
    if (args.size() != 1) return ERR_ARG;
    i64 requested = 0;
    if (!parse_bounded(args[0], 1, 50, requested)) return ERR_ARG;
    if (journal_.depth() == 0) return ERR_EMPTY;
    const int applied = journal_.rollback(repo_, static_cast<int>(requested));
    return "OK ROLLBACK applied=" + to_string(applied) +
           " remaining=" + to_string(journal_.depth());
}
