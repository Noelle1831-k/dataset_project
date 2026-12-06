#include "app.hpp"

namespace bn {

std::vector<std::string> listNotes(const Store &store, const std::string &bid) {
    if (!hasBook(store, bid)) {
        return {"ERR NO_BOOK"};
    }
    std::vector<Note> notes = notesOf(store, bid);
    std::sort(notes.begin(), notes.end(), [](const Note &left, const Note &right) {
        if (left.chapter != right.chapter) {
            return left.chapter < right.chapter;
        }
        return left.nid < right.nid;
    });
    std::vector<std::string> out;
    for (std::size_t i = 0; i < notes.size(); i += 1) {
        const Note &note = notes[i];
        out.push_back("NOTE " + note.nid + " " + std::to_string(note.chapter) + " " + note.kind +
                      " " + std::to_string(note.words) + " " + note.tag);
    }
    out.push_back("END " + std::to_string(notes.size()));
    return out;
}

bool matchPrefix(const std::string &tag, const std::string &prefix) {
    if (prefix.size() > tag.size()) {
        return false;
    }
    std::size_t index = 0;
    while (index < prefix.size()) {
        if (tag[index] != prefix[index]) {
            return false;
        }
        index += 1;
    }
    return true;
}

std::vector<std::string> searchNotes(const Store &store, const std::string &bid,
                                     const std::string &prefix) {
    if (!hasBook(store, bid)) {
        return {"ERR NO_BOOK"};
    }
    std::vector<Note> hits;
    std::vector<Note> notes = notesOf(store, bid);
    for (std::size_t i = 0; i < notes.size(); i += 1) {
        if (matchPrefix(notes[i].tag, prefix)) {
            hits.push_back(notes[i]);
        }
    }
    std::sort(hits.begin(), hits.end(), [](const Note &left, const Note &right) {
        int leftScore = noteScore(left.chapter, left.kind, left.words);
        int rightScore = noteScore(right.chapter, right.kind, right.words);
        if (leftScore != rightScore) {
            return leftScore > rightScore;
        }
        return left.nid < right.nid;
    });
    std::vector<std::string> out;
    for (std::size_t i = 0; i < hits.size(); i += 1) {
        int score = noteScore(hits[i].chapter, hits[i].kind, hits[i].words);
        out.push_back("MATCH " + hits[i].nid + " " + std::to_string(score));
    }
    out.push_back("END " + std::to_string(hits.size()));
    return out;
}

int distinctTags(const std::vector<Note> &notes) {
    std::set<std::string> seen;
    for (std::size_t i = 0; i < notes.size(); i += 1) {
        seen.insert(notes[i].tag);
    }
    return static_cast<int>(seen.size());
}

int chapterSpan(const std::vector<Note> &notes) {
    int top = 0;
    for (std::size_t i = 0; i < notes.size(); i += 1) {
        if (notes[i].chapter > top) {
            top = notes[i].chapter;
        }
    }
    return top;
}

}  // namespace bn
