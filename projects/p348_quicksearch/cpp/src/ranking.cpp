#include "app.hpp"

#include <algorithm>

std::string asciiLower(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); ++i) {
        char ch = result[i];
        if (ch >= 'A' && ch <= 'Z') {
            result[i] = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return result;
}

int countOccurrences(const std::string &haystack, const std::string &needle) {
    int count = 0;
    std::size_t pos = 0;
    std::size_t step = needle.size();
    while (step > 0) {
        std::size_t found = haystack.find(needle, pos);
        if (found == std::string::npos) {
            break;
        }
        count += 1;
        pos = found + step;
    }
    return count;
}

int bookRelevance(const Book &book, const std::string &needle) {
    int titleHits = countOccurrences(asciiLower(book.title), needle);
    int authorHits = countOccurrences(asciiLower(book.author), needle);
    int summaryHits = countOccurrences(asciiLower(book.summary), needle);
    return titleHits * 5 + authorHits * 3 + summaryHits * 2;
}

void sortSearch(std::vector<Match> &matches) {
    std::sort(matches.begin(), matches.end(), [](const Match &left, const Match &right) {
        if (left.relevance != right.relevance) {
            return left.relevance > right.relevance;
        }
        if (left.book.score != right.book.score) {
            return left.book.score > right.book.score;
        }
        return left.book.id < right.book.id;
    });
}

void sortList(std::vector<Book> &books) {
    std::sort(books.begin(), books.end(), [](const Book &left, const Book &right) {
        if (left.year != right.year) {
            return left.year < right.year;
        }
        return left.id < right.id;
    });
}
