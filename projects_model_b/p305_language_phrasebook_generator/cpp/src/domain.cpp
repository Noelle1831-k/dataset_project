#include "common.hpp"
using namespace std;
using namespace engine;

Book engine::make_book(const string& id, int level, const string& goal) {
    Book book;
    book.id = id;
    book.level = level;
    book.goal = goal;
    book.next_pid = 1;
    return book;
}

Book engine::copy_book(const Book& book) {
    Book copy = book;
    copy.phrases = book.phrases;
    return copy;
}

bool engine::is_category(const string& value) {
    return value == "greet" || value == "dine" || value == "transit" ||
           value == "shop" || value == "help";
}

bool engine::is_goal(const string& value) {
    return value == "travel" || value == "study" || value == "work" ||
           value == "daily";
}

Phrase* engine::find_phrase(Book& book, int pid) {
    for (Phrase& phrase : book.phrases) {
        if (phrase.pid == pid) return &phrase;
    }
    return nullptr;
}
