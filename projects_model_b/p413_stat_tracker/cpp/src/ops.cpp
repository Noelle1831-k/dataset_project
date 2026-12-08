#include "common.hpp"

using namespace std;

namespace engine {

namespace {

Status requireKeys(const ParsedLine& parsed, initializer_list<const char*> keys) {
    for (const char* key : keys) {
        if (!lexHas(parsed, key)) {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

}  // namespace

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

Status OperationEngine::registerPlayer(const ParsedLine& parsed,
                                       vector<string>* lines) {
    Status status = lexCheckKeys(parsed, {"id", "name", "sport", "role"});
    if (status != Status::Ok) {
        return status;
    }
    status = requireKeys(parsed, {"id", "name", "sport", "role"});
    if (status != Status::Ok) {
        return status;
    }
    string pid;
    string name;
    string sport;
    string role;
    if (lexValidateId(parsed.args.at("id"), &pid) != Status::Ok ||
        lexValidateName(parsed.args.at("name"), &name) != Status::Ok ||
        lexValidateSport(parsed.args.at("sport"), &sport) != Status::Ok ||
        lexValidateRole(parsed.args.at("role"), &role) != Status::Ok) {
        return Status::BadArg;
    }
    if (registry_.get(pid) != nullptr) {
        return Status::Duplicate;
    }
    journal_.record("REGISTER", registry_);
    registry_.add(domainMakePlayer(pid, name, sport, role));
    lines->push_back("OK REGISTER id=" + pid + " name=" + name + " sport=" +
                     sport + " role=" + role + " score=0");
    return Status::Ok;
}

Status OperationEngine::updatePlayer(const ParsedLine& parsed,
                                     vector<string>* lines) {
    Status status = lexCheckKeys(parsed, {"id", "name", "role"});
    if (status != Status::Ok || !lexHas(parsed, "id")) {
        return Status::BadArg;
    }
    if (!lexHas(parsed, "name") && !lexHas(parsed, "role")) {
        return Status::BadArg;
    }
    string pid;
    if (lexValidateId(parsed.args.at("id"), &pid) != Status::Ok) {
        return Status::BadArg;
    }
    Player* player = registry_.get(pid);
    if (player == nullptr) {
        return Status::NotFound;
    }
    string name = player->name;
    string role = player->role;
    if (lexHas(parsed, "name") &&
        lexValidateName(parsed.args.at("name"), &name) != Status::Ok) {
        return Status::BadArg;
    }
    if (lexHas(parsed, "role") &&
        lexValidateRole(parsed.args.at("role"), &role) != Status::Ok) {
        return Status::BadArg;
    }
    journal_.record("UPDATE", registry_);
    player->name = name;
    player->role = role;
    lines->push_back("OK UPDATE id=" + pid + " name=" + name + " role=" + role);
    return Status::Ok;
}

Status OperationEngine::recordStats(const ParsedLine& parsed,
                                    vector<string>* lines) {
    Status status = lexCheckKeys(parsed, {"id", "goals", "assists", "saves"});
    if (status != Status::Ok || !lexHas(parsed, "id")) {
        return Status::BadArg;
    }
    string pid;
    if (lexValidateId(parsed.args.at("id"), &pid) != Status::Ok) {
        return Status::BadArg;
    }
    Player* player = registry_.get(pid);
    if (player == nullptr) {
        return Status::NotFound;
    }
    i64 goals = 0;
    i64 assists = 0;
    i64 saves = 0;
    for (const string& key : {"goals", "assists", "saves"}) {
        if (lexHas(parsed, key)) {
            i64 value = 0;
            if (lexUint(parsed.args.at(key), 1000000, &value) != Status::Ok) {
                return Status::BadArg;
            }
            if (key == "goals") {
                goals = value;
            } else if (key == "assists") {
                assists = value;
            } else {
                saves = value;
            }
        }
    }
    if (goals == 0 && assists == 0 && saves == 0) {
        return Status::BadArg;
    }
    if (player->goals + goals > 1000000 || player->assists + assists > 1000000 ||
        player->saves + saves > 1000000) {
        return Status::Overflow;
    }
    journal_.record("RECORD", registry_);
    player->goals += goals;
    player->assists += assists;
    player->saves += saves;
    lines->push_back("OK RECORD id=" + pid + " goals=" + to_string(player->goals) +
                     " assists=" + to_string(player->assists) + " saves=" +
                     to_string(player->saves) + " score=" + to_string(domainScore(*player)));
    return Status::Ok;
}

Status OperationEngine::removePlayer(const ParsedLine& parsed,
                                     vector<string>* lines) {
    Status status = lexCheckKeys(parsed, {"id"});
    if (status != Status::Ok || !lexHas(parsed, "id")) {
        return Status::BadArg;
    }
    string pid;
    if (lexValidateId(parsed.args.at("id"), &pid) != Status::Ok) {
        return Status::BadArg;
    }
    if (registry_.get(pid) == nullptr) {
        return Status::NotFound;
    }
    journal_.record("REMOVE", registry_);
    registry_.remove(pid);
    lines->push_back("OK REMOVE id=" + pid);
    return Status::Ok;
}

Status OperationEngine::rollback(const ParsedLine& parsed,
                                 vector<string>* lines) {
    Status status = lexCheckKeys(parsed, {"steps"});
    if (status != Status::Ok) {
        return status;
    }
    i64 steps = 1;
    if (lexHas(parsed, "steps") &&
        lexUint(parsed.args.at("steps"), 10000, &steps) != Status::Ok) {
        return Status::BadArg;
    }
    int seq = 0;
    int players = 0;
    if (!journal_.rollback(static_cast<int>(steps), registry_, &seq, &players)) {
        return Status::Range;
    }
    lines->push_back("OK ROLLBACK steps=" + to_string(steps) + " seq=" +
                     to_string(seq) + " players=" + to_string(players));
    return Status::Ok;
}

}  // namespace engine
