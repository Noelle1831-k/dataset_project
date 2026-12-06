#include "app.hpp"

using namespace std;

Book::Book(const string &book_id, const string &book_title, int book_total,
           const string &book_genre, int book_priority)
    : id(book_id), title(book_title), genre(book_genre), total(book_total),
      priority(book_priority), pages_read(0) {}

int Book::status() const {
    if (pages_read <= 0) {
        return 0;
    }
    if (pages_read >= total) {
        return 2;
    }
    return 1;
}

string Book::status_name() const {
    static const string names[] = {"unread", "reading", "read"};
    return names[status()];
}

long long Book::progress_bps() const {
    if (total <= 0) {
        return 0;
    }
    return (static_cast<long long>(pages_read) * 10000) / total;
}

Store::Store() : goal(0) {}

void Store::add(const Book &book) {
    books.push_back(book);
}

Book *Store::get(const string &book_id) {
    for (Book &book : books) {
        if (book.id == book_id) {
            return &book;
        }
    }
    return nullptr;
}

bool Store::remove(const string &book_id) {
    for (size_t index = 0; index < books.size(); ++index) {
        if (books[index].id == book_id) {
            books.erase(books.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

int Store::count() const {
    return static_cast<int>(books.size());
}

Snapshot Store::snapshot() const {
    Snapshot copy;
    copy.books = books;
    copy.goal = goal;
    return copy;
}

void Store::restore(const Snapshot &snapshot) {
    books = snapshot.books;
    goal = snapshot.goal;
}
