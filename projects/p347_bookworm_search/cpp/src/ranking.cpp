#include "app.hpp"

using namespace std;

int score_book(const Book& book) {
    int total = book.rating * 2;
    if (book.year >= 2000) {
        total += (book.year - 2000) * 5;
    }
    if (book.pages >= 300) {
        total += 20;
    } else {
        total += book.pages / 15;
    }
    return total;
}

bool book_less(const Book& left, const Book& right) {
    int leftScore = score_book(left);
    int rightScore = score_book(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    return left.id < right.id;
}

vector<Book> rank_books(vector<Book> books) {
    sort(books.begin(), books.end(), book_less);
    return books;
}

vector<Book> top_books(vector<Book> books, int limit) {
    vector<Book> ordered = rank_books(books);
    if (limit > static_cast<int>(ordered.size())) {
        limit = static_cast<int>(ordered.size());
    }
    if (limit < 0) {
        limit = 0;
    }
    ordered.resize(static_cast<size_t>(limit));
    return ordered;
}
