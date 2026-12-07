#include "app.hpp"

bool noteIdLess(const Note &left, const Note &right) {
    return left.id < right.id;
}

std::vector<Note> findNotes(const Store &store, const std::string &tag) {
    std::vector<Note> matches;
    for (const Note &note : store.notes) {
        if (note.tag == tag) {
            matches.push_back(note);
        }
    }
    std::sort(matches.begin(), matches.end(), noteIdLess);
    return matches;
}

std::vector<Note> notesInBook(const Store &store, const std::string &book) {
    std::vector<Note> result;
    for (const Note &note : store.notes) {
        if (note.book == book) {
            result.push_back(note);
        }
    }
    std::sort(result.begin(), result.end(), [](const Note &left, const Note &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.id < right.id;
    });
    return result;
}

std::string renderNotes(const std::vector<Note> &notes, int limit) {
    std::string output;
    int count = 0;
    for (const Note &note : notes) {
        if (limit >= 0 && count >= limit) {
            break;
        }
        if (count > 0) {
            output.push_back('\n');
        }
        output += formatNote(note);
        count += 1;
    }
    if (count > 0) {
        output.push_back('\n');
    }
    output += "END " + std::to_string(count);
    return output;
}
