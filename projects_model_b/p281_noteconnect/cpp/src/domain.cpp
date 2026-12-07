#include "common.hpp"

using namespace std;
using namespace engine;

Status engine::validate_score(i64 score) {
    if (score < kMinScore || score > kMaxScore) {
        return Status::BadArg;
    }
    return Status::Ok;
}

Note engine::make_note(const string& id, const string& title,
                       const string& tag, i64 score) {
    Note note;
    note.id = id;
    note.title = title;
    note.tag = tag;
    note.score = score;
    return note;
}

Status engine::link_notes(NoteMap& notes, const string& source,
                          const string& target) {
    if (source == target) {
        return Status::BadArg;
    }
    auto left = notes.find(source);
    auto right = notes.find(target);
    if (left == notes.end() || right == notes.end()) {
        return Status::NotFound;
    }
    if (left->second.links.count(target) != 0) {
        return Status::Exists;
    }
    left->second.links.insert(target);
    right->second.links.insert(source);
    return Status::Ok;
}

void engine::unlink_all(NoteMap& notes, const string& id) {
    auto center = notes.find(id);
    if (center == notes.end()) {
        return;
    }
    for (const string& neighbor : center->second.links) {
        auto other = notes.find(neighbor);
        if (other != notes.end()) {
            other->second.links.erase(id);
        }
    }
    center->second.links.clear();
}

Snapshot engine::clone_notes(const NoteMap& notes) {
    Snapshot snapshot;
    snapshot.reserve(notes.size());
    for (const auto& entry : notes) {
        snapshot.push_back(entry.second);
    }
    return snapshot;
}

bool engine::should_alert(i64 score) {
    return score >= kAlertScore;
}
