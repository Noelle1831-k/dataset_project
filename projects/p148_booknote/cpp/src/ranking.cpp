#include "app.hpp"

namespace bn {

std::vector<std::string> rankNotes(const Store &store, const std::string &bid, int k) {
    if (!hasBook(store, bid)) {
        return {"ERR NO_BOOK"};
    }
    std::vector<Note> notes = notesOf(store, bid);
    std::sort(notes.begin(), notes.end(), [](const Note &left, const Note &right) {
        int leftScore = noteScore(left.chapter, left.kind, left.words);
        int rightScore = noteScore(right.chapter, right.kind, right.words);
        if (leftScore != rightScore) {
            return leftScore > rightScore;
        }
        return left.nid < right.nid;
    });
    std::vector<std::string> out;
    int emitted = 0;
    for (std::size_t i = 0; i < notes.size(); i += 1) {
        if (emitted >= k) {
            break;
        }
        emitted += 1;
        int score = noteScore(notes[i].chapter, notes[i].kind, notes[i].words);
        out.push_back("RANK " + std::to_string(emitted) + " " + notes[i].nid + " " +
                      std::to_string(score));
    }
    out.push_back("END " + std::to_string(emitted));
    return out;
}

std::map<std::string, int> bookTotals(const Store &store) {
    std::map<std::string, int> totals;
    for (std::size_t i = 0; i < store.books.size(); i += 1) {
        totals[store.books[i].bid] = 0;
    }
    for (std::size_t i = 0; i < store.notes.size(); i += 1) {
        const Note &note = store.notes[i];
        std::map<std::string, int>::iterator it = totals.find(note.bid);
        if (it != totals.end()) {
            it->second += note.words;
        }
    }
    return totals;
}

std::vector<std::string> topBooks(const Store &store, int k) {
    std::map<std::string, int> totals = bookTotals(store);
    std::vector<std::pair<std::string, int> > rows;
    for (std::size_t i = 0; i < store.books.size(); i += 1) {
        const std::string &bid = store.books[i].bid;
        rows.push_back(std::make_pair(bid, totals[bid]));
    }
    std::sort(rows.begin(), rows.end(),
              [](const std::pair<std::string, int> &left, const std::pair<std::string, int> &right) {
        if (left.second != right.second) {
            return left.second > right.second;
        }
        return left.first < right.first;
    });
    std::vector<std::string> out;
    int emitted = 0;
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        if (emitted >= k) {
            break;
        }
        emitted += 1;
        out.push_back("TOPS " + std::to_string(emitted) + " " + rows[i].first + " " +
                      std::to_string(rows[i].second));
    }
    out.push_back("END " + std::to_string(emitted));
    return out;
}

}  // namespace bn
