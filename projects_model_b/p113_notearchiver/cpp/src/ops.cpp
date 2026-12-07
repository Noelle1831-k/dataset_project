#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool known(const Request &request, const vector<string> &allowed) {
    for (size_t i = 0; i < request.pairs.size(); ++i) {
        if (find(allowed.begin(), allowed.end(), request.pairs[i].first) == allowed.end()) {
            return false;
        }
    }
    return true;
}

bool ident_field(const Request &request, const char *key, string &out) {
    const string *value = request.find(key);
    if (value == nullptr || !valid_ident(*value)) {
        return false;
    }
    out = *value;
    return true;
}

bool int_field(const Request &request, const char *key, i64 low, i64 high, i64 &out) {
    const string *value = request.find(key);
    if (value == nullptr) {
        return false;
    }
    return decode_int(*value, low, high, out);
}

}  // namespace

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::register_note(const Request &request) {
    static const vector<string> allowed = {"id", "book", "title", "words", "tags"};
    if (!known(request, allowed)) {
        return {"ERR KEY"};
    }
    string nid;
    string book;
    string title;
    i64 words = 0;
    const bool ok = ident_field(request, "id", nid) && ident_field(request, "book", book)
                    && ident_field(request, "title", title)
                    && int_field(request, "words", 0, kMaxWords, words);
    if (!ok) {
        return {"ERR ARG"};
    }
    vector<string> tags;
    if (request.has("tags") && !decode_tags(*request.find("tags"), tags)) {
        return {"ERR ARG"};
    }
    if (registry_.has(nid)) {
        return {"ERR DUP"};
    }
    const Note note = make_note(nid, book, title, words, tags);
    registry_.add(note);
    journal_.record(nullptr, note);
    return {"OK REGISTER id=" + nid + " rev=" + to_string(note.rev)};
}

vector<string> OperationEngine::update(const Request &request) {
    static const vector<string> allowed = {"id", "book", "title", "words", "tags", "tag"};
    if (!known(request, allowed)) {
        return {"ERR KEY"};
    }
    string nid;
    if (!ident_field(request, "id", nid)) {
        return {"ERR ARG"};
    }
    Note *note = registry_.get(nid);
    if (note == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    int fields = 0;
    for (size_t i = 0; i < request.pairs.size(); ++i) {
        if (request.pairs[i].first != "id") {
            fields += 1;
        }
    }
    if (fields == 0) {
        return {"ERR ARG"};
    }
    string book = note->book;
    if (request.has("book") && !ident_field(request, "book", book)) {
        return {"ERR ARG"};
    }
    string title = note->title;
    if (request.has("title") && !ident_field(request, "title", title)) {
        return {"ERR ARG"};
    }
    i64 words = note->words;
    if (request.has("words") && !int_field(request, "words", 0, kMaxWords, words)) {
        return {"ERR ARG"};
    }
    vector<string> tags = note->tags;
    if (request.has("tags") && !decode_tags(*request.find("tags"), tags)) {
        return {"ERR ARG"};
    }
    if (request.has("tag")) {
        vector<string> extra;
        if (!decode_tags(*request.find("tag"), extra)) {
            return {"ERR ARG"};
        }
        for (size_t i = 0; i < extra.size(); ++i) {
            if (find(tags.begin(), tags.end(), extra[i]) == tags.end()) {
                tags.push_back(extra[i]);
            }
        }
    }
    if (static_cast<int>(tags.size()) > kMaxTags) {
        return {"ERR ARG"};
    }
    const Note before = clone_note(*note);
    note->book = book;
    note->title = title;
    note->words = words;
    note->tags = tags;
    note->rev += 1;
    journal_.record(&before, *note);
    return {"OK UPDATE id=" + nid + " rev=" + to_string(note->rev)};
}

vector<string> OperationEngine::transition(const Request &request, const string &target,
                                           const string &verb) {
    static const vector<string> allowed = {"id"};
    if (!known(request, allowed)) {
        return {"ERR KEY"};
    }
    string nid;
    if (!ident_field(request, "id", nid)) {
        return {"ERR ARG"};
    }
    Note *note = registry_.get(nid);
    if (note == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (note->status == target) {
        return {"ERR STATE"};
    }
    const Note before = clone_note(*note);
    note->status = target;
    note->rev += 1;
    journal_.record(&before, *note);
    return {"OK " + verb + " id=" + nid + " status=" + target + " rev=" + to_string(note->rev)};
}

vector<string> OperationEngine::archive(const Request &request) {
    return transition(request, kArchived, "ARCHIVE");
}

vector<string> OperationEngine::restore(const Request &request) {
    return transition(request, kActive, "RESTORE");
}

vector<string> OperationEngine::rollback(const Request &request) {
    static const vector<string> allowed = {"n"};
    if (!known(request, allowed)) {
        return {"ERR KEY"};
    }
    i64 count = 0;
    if (!int_field(request, "n", 1, kMutationLimit, count)) {
        return {"ERR ARG"};
    }
    const int undone = journal_.undo(static_cast<int>(count), registry_);
    if (undone == 0) {
        return {"ERR EMPTY"};
    }
    return {"OK ROLLBACK undone=" + to_string(undone) + " live=" + to_string(registry_.size())};
}
