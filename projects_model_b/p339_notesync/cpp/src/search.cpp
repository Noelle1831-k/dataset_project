#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
i64 key_value(const Note &note, const string &sort_key) {
    if (sort_key == "id") {
        return 0;
    }
    if (sort_key == "version") {
        return note.version;
    }
    return note.words;
}

bool text_less(const Note &left, const Note &right, const string &sort_key,
               const string &order) {
    if (sort_key == "id") {
        if (left.note_id == right.note_id) {
            return false;
        }
        return order == "asc" ? left.note_id < right.note_id
                              : left.note_id > right.note_id;
    }
    i64 a = key_value(left, sort_key);
    i64 b = key_value(right, sort_key);
    if (a != b) {
        return order == "asc" ? a < b : a > b;
    }
    return left.note_id < right.note_id;
}
}  // namespace

vector<Note> engine::filter_notes(const vector<Note> &notes,
                                  const optional<string> &owner,
                                  const optional<string> &tag,
                                  const optional<i64> &min_words,
                                  const string &sort_key,
                                  const string &order,
                                  const optional<i64> &top) {
    vector<Note> selected;
    for (const Note &note : notes) {
        if (!is_active(note)) {
            continue;
        }
        if (owner.has_value() && note.owner != owner.value()) {
            continue;
        }
        if (tag.has_value() && note.tag != tag.value()) {
            continue;
        }
        if (min_words.has_value() && note.words < min_words.value()) {
            continue;
        }
        selected.push_back(note);
    }
    sort(selected.begin(), selected.end(),
         [&sort_key, &order](const Note &left, const Note &right) {
             return text_less(left, right, sort_key, order);
         });
    if (top.has_value() && static_cast<i64>(selected.size()) > top.value()) {
        selected.resize(static_cast<size_t>(top.value()));
    }
    return selected;
}

vector<OwnerRow> engine::owner_leaderboard(const vector<Note> &notes,
                                           const optional<i64> &top) {
    map<string, OwnerRow> totals;
    for (const Note &note : notes) {
        if (!is_active(note)) {
            continue;
        }
        OwnerRow &row = totals[note.owner];
        row.owner = note.owner;
        row.notes += 1;
        row.words += note.words;
    }
    vector<OwnerRow> rows;
    for (const auto &entry : totals) {
        rows.push_back(entry.second);
    }
    sort(rows.begin(), rows.end(), [](const OwnerRow &left, const OwnerRow &right) {
        if (left.words != right.words) {
            return left.words > right.words;
        }
        if (left.notes != right.notes) {
            return left.notes > right.notes;
        }
        return left.owner < right.owner;
    });
    if (top.has_value() && static_cast<i64>(rows.size()) > top.value()) {
        rows.resize(static_cast<size_t>(top.value()));
    }
    return rows;
}
