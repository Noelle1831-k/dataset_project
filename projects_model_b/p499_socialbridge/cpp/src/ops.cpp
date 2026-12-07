#include "common.hpp"

using namespace std;

namespace engine {
void OperationEngine::commit(const string &label) {
    journal->record(registry->snapshot(), label);
}

string OperationEngine::registerProfile(const Args &args) {
    requireKeys(args, {"id", "name", "role", "field", "city"}, {"yoe", "capacity"});
    const string uid = decodeWord(args.get("id"), 16);
    const string name = decodeWord(args.get("name"), 24);
    const string role = decodeEnum(args.get("role"), {ROLE_STUDENT, ROLE_PRO});
    const string field = decodeWord(args.get("field"), 16);
    const string city = decodeWord(args.get("city"), 16);
    i64 yoe = 0;
    i64 capacity = 0;
    if (role == ROLE_PRO) {
        yoe = parseInt(args.has("yoe") ? args.get("yoe") : "0", 0, MAX_YOE);
        capacity = parseInt(args.has("capacity") ? args.get("capacity") : "1", 0, MAX_CAPACITY);
    } else {
        if (args.has("yoe")) yoe = parseInt(args.get("yoe"), 0, 0);
        if (args.has("capacity")) capacity = parseInt(args.get("capacity"), 0, 0);
    }
    if (registry->findUser(uid) != nullptr) return "ERR EXISTS";
    Profile profile = buildProfile(uid, name, role, field, city, yoe, capacity);
    commit("REGISTER");
    registry->addUser(profile);
    return "OK REGISTER id=" + uid + " role=" + role + " yoe=" + to_string(yoe) +
           " capacity=" + to_string(capacity);
}

string OperationEngine::updateProfile(const Args &args) {
    requireKeys(args, {"id"}, {"field", "city", "yoe", "capacity"});
    const string uid = decodeWord(args.get("id"), 16);
    Profile *current = registry->findUser(uid);
    if (current == nullptr) return "ERR NOTFOUND";
    if (!args.has("field") && !args.has("city") && !args.has("yoe") && !args.has("capacity")) {
        throw CommandError("BAD_ARG");
    }
    Profile candidate = *current;
    if (args.has("field")) candidate.field = decodeWord(args.get("field"), 16);
    if (args.has("city")) candidate.city = decodeWord(args.get("city"), 16);
    if (args.has("yoe")) candidate.yoe = parseInt(args.get("yoe"), 0, MAX_YOE);
    if (args.has("capacity")) candidate.capacity = parseInt(args.get("capacity"), 0, MAX_CAPACITY);
    if (candidate.role == ROLE_STUDENT && (candidate.yoe != 0 || candidate.capacity != 0)) {
        throw CommandError("BAD_ARG");
    }
    commit("UPDATE");
    registry->replaceUser(candidate);
    return "OK UPDATE id=" + uid + " field=" + candidate.field + " city=" + candidate.city +
           " yoe=" + to_string(candidate.yoe) + " capacity=" + to_string(candidate.capacity);
}

string OperationEngine::removeProfile(const Args &args) {
    requireKeys(args, {"id"});
    const string uid = decodeWord(args.get("id"), 16);
    if (registry->findUser(uid) == nullptr) return "ERR NOTFOUND";
    commit("REMOVE");
    const int dropped = registry->removeUser(uid);
    return "OK REMOVE id=" + uid + " requests=" + to_string(dropped);
}

string OperationEngine::requestMentor(const Args &args) {
    const string mentorId = decodeWord(args.get("mentor"), 16);
    const string menteeId = decodeWord(args.get("mentee"), 16);
    Profile *mentor = registry->findUser(mentorId);
    Profile *mentee = registry->findUser(menteeId);
    if (mentor == nullptr || mentee == nullptr) return "ERR NOTFOUND";
    if (mentor->role != ROLE_PRO || mentee->role != ROLE_STUDENT) return "ERR BAD_ARG";
    if (!mentor->active || !mentee->active) return "ERR STATE";
    if (registry->pairRequest(mentorId, menteeId) != nullptr) return "ERR EXISTS";
    if (registry->acceptedFor(mentorId) >= mentor->capacity) return "ERR CAPACITY";
    const string rid = registry->nextRequestId();
    commit("REQUEST");
    registry->addRequest(buildRequest(rid, mentorId, menteeId));
    return "OK REQUEST rid=" + rid + " status=pending mentor=" + mentorId + " mentee=" + menteeId;
}

string OperationEngine::resolveMentor(const Args &args, const string &action) {
    const string rid = decodeWord(args.get("req"), 16);
    Request *request = registry->findRequest(rid);
    if (request == nullptr) return "ERR NOTFOUND";
    if (request->status != REQUEST_PENDING) return "ERR STATE";
    Profile *mentor = registry->findUser(request->mentor);
    Profile *mentee = registry->findUser(request->mentee);
    if (mentor == nullptr || mentee == nullptr) return "ERR STATE";
    string status = REQUEST_DECLINED;
    if (action == "accept") {
        if (!mentor->active || !mentee->active) return "ERR STATE";
        if (registry->acceptedFor(mentor->id) >= mentor->capacity) return "ERR CAPACITY";
        status = REQUEST_ACCEPTED;
    }
    commit("RESOLVE");
    request->status = status;
    return "OK RESOLVE rid=" + rid + " status=" + status + " mentor=" + request->mentor +
           " mentee=" + request->mentee;
}

string OperationEngine::mentor(const Args &args) {
    requireKeys(args, {"action"}, {"mentor", "mentee", "req"});
    const string action = decodeEnum(args.get("action"), {"request", "accept", "decline"});
    if (action == "request") {
        requireKeys(args, {"action", "mentor", "mentee"});
        return requestMentor(args);
    }
    requireKeys(args, {"action", "req"});
    return resolveMentor(args, action);
}

string OperationEngine::rollback(const Args &args) {
    requireKeys(args, {"steps"});
    const i64 steps = parseInt(args.get("steps"), 1, 100000);
    if (journal->size() == 0) return "ERR EMPTY";
    if (!journal->canRewind(steps)) return "ERR RANGE";
    const Snapshot snapshot = journal->rewind(steps);
    registry->restore(snapshot);
    return "OK ROLLBACK steps=" + to_string(steps) + " users=" +
           to_string(registry->users.size()) + " requests=" +
           to_string(registry->requests.size());
}
}  // namespace engine
