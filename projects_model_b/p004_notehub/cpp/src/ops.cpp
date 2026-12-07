#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Reply OperationEngine::registerNote(const Request &request) {
    static const set<string> allowed = {
        "title", "lang", "topic", "score", "status", "tag"};
    if (!checkKeys(request, allowed)) return failureReply(Status::BadArg);
    string title, topic, lang, tag, status;
    i64 score = 0;
    Status failure = Status::BadArg;
    if (!textField(request, "title", true, "", title, failure)) return failureReply(failure);
    if (!textField(request, "topic", true, "", topic, failure)) return failureReply(failure);
    if (!textField(request, "lang", true, "", lang, failure)) return failureReply(failure);
    if (!textField(request, "tag", false, "general", tag, failure)) return failureReply(failure);
    if (!textField(request, "status", false, "draft", status, failure)) return failureReply(failure);
    if (!intField(request, "score", 0, 100, true, 0, score, failure)) return failureReply(failure);
    if (!isLang(lang) || !isStatus(status)) return failureReply(Status::BadArg);
    RegistrySnapshot state = registry_.snapshot();
    journal_.record(state);
    i64 noteId = registry_.allocateId();
    Note note;
    note.id = noteId;
    note.title = title;
    note.lang = lang;
    note.topic = topic;
    note.score = static_cast<int>(score);
    note.status = status;
    note.tag = tag;
    note.rev = 1;
    registry_.add(note);
    return successReply({"OK id=" + to_string(noteId)});
}

Reply OperationEngine::updateNote(const Request &request) {
    static const set<string> allowed = {
        "id", "title", "lang", "topic", "score", "status", "tag"};
    if (!checkKeys(request, allowed)) return failureReply(Status::BadArg);
    i64 noteId = 0;
    Status failure = Status::BadArg;
    if (!intField(request, "id", 1, MAX_SAFE_INTEGER, true, 0, noteId, failure)) {
        return failureReply(failure);
    }
    const Note *note = registry_.get(noteId);
    if (note == nullptr) return failureReply(Status::NotFound);
    bool mutableField = false;
    for (const string &key : {"title", "lang", "topic", "score", "status", "tag"}) {
        if (request.fields.count(key) != 0) mutableField = true;
    }
    if (!mutableField) return failureReply(Status::BadArg);
    string title, topic, lang, tag, status;
    i64 score = 0;
    if (!textField(request, "title", false, note->title, title, failure)) return failureReply(failure);
    if (!textField(request, "topic", false, note->topic, topic, failure)) return failureReply(failure);
    if (!textField(request, "lang", false, note->lang, lang, failure)) return failureReply(failure);
    if (!textField(request, "tag", false, note->tag, tag, failure)) return failureReply(failure);
    if (!textField(request, "status", false, note->status, status, failure)) return failureReply(failure);
    if (!intField(request, "score", 0, 100, false, note->score, score, failure)) return failureReply(failure);
    if (!isLang(lang) || !isStatus(status)) return failureReply(Status::BadArg);
    if (!canTransition(note->status, status)) return failureReply(Status::State);
    RegistrySnapshot state = registry_.snapshot();
    journal_.record(state);
    Note candidate = *note;
    candidate.title = title;
    candidate.topic = topic;
    candidate.lang = lang;
    candidate.tag = tag;
    candidate.status = status;
    candidate.score = static_cast<int>(score);
    candidate.rev += 1;
    registry_.replace(candidate);
    return successReply({"OK id=" + to_string(candidate.id)
                         + " rev=" + to_string(candidate.rev)});
}

Reply OperationEngine::removeNote(const Request &request) {
    static const set<string> allowed = {"id"};
    if (!checkKeys(request, allowed)) return failureReply(Status::BadArg);
    i64 noteId = 0;
    Status failure = Status::BadArg;
    if (!intField(request, "id", 1, MAX_SAFE_INTEGER, true, 0, noteId, failure)) {
        return failureReply(failure);
    }
    const Note *note = registry_.get(noteId);
    if (note == nullptr) return failureReply(Status::NotFound);
    i64 removedId = note->id;
    RegistrySnapshot state = registry_.snapshot();
    journal_.record(state);
    registry_.remove(removedId);
    return successReply({"OK removed=" + to_string(removedId)});
}

Reply OperationEngine::rollback(const Request &request) {
    static const set<string> allowed = {"steps"};
    if (!checkKeys(request, allowed)) return failureReply(Status::BadArg);
    i64 steps = 0;
    Status failure = Status::BadArg;
    if (!intField(request, "steps", 1, 64, false, 1, steps, failure)) {
        return failureReply(failure);
    }
    Replay replay = journal_.rollback(static_cast<int>(steps), registry_);
    if (replay.status != Status::Ok) return failureReply(replay.status);
    return successReply({"OK rolled=" + to_string(replay.steps)
                         + " history=" + to_string(replay.history)});
}
