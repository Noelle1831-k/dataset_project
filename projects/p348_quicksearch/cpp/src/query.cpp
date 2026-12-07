#include "app.hpp"

std::vector<Match> searchMatches(Store &state, const std::string &term) {
    std::string needle = asciiLower(term);
    std::vector<Match> matches;
    for (std::size_t i = 0; i < state.books.size(); ++i) {
        int relevance = bookRelevance(state.books[i], needle);
        if (relevance > 0) {
            Match entry;
            entry.book = state.books[i];
            entry.relevance = relevance;
            matches.push_back(entry);
        }
    }
    return matches;
}

std::vector<Book> yearRange(Store &state, int low, int high) {
    std::vector<Book> selected;
    for (std::size_t i = 0; i < state.books.size(); ++i) {
        const Book &book = state.books[i];
        if (book.year >= low && book.year <= high) {
            selected.push_back(book);
        }
    }
    return selected;
}
