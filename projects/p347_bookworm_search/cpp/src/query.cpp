#include "app.hpp"

using namespace std;

bool match_text(const string& haystack, const string& needle) {
    string folded = lower_copy(haystack);
    return folded.find(needle) != string::npos;
}

bool book_matches(const Book& book, const string& mode, const string& query) {
    if (mode == "title") {
        return match_text(book.title, query);
    }
    if (mode == "author") {
        return match_text(book.author, query);
    }
    if (mode == "tag") {
        for (size_t index = 0; index < book.tags.size(); index += 1) {
            if (book.tags[index] == query) {
                return true;
            }
        }
        return false;
    }
    if (mode == "any") {
        if (match_text(book.title, query)) {
            return true;
        }
        if (match_text(book.author, query)) {
            return true;
        }
        for (size_t index = 0; index < book.tags.size(); index += 1) {
            if (book.tags[index] == query) {
                return true;
            }
        }
        return false;
    }
    return false;
}

vector<Book> search_books(const Store& lib, const string& mode, const string& query) {
    vector<Book> hits;
    vector<Book> all = store_all(lib);
    for (size_t index = 0; index < all.size(); index += 1) {
        if (book_matches(all[index], mode, query)) {
            hits.push_back(all[index]);
        }
    }
    return hits;
}

vector<Book> filter_by_tag(const Store& lib, const string& tag) {
    vector<Book> hits;
    vector<Book> all = store_all(lib);
    for (size_t index = 0; index < all.size(); index += 1) {
        const Book& book = all[index];
        for (size_t tagIndex = 0; tagIndex < book.tags.size(); tagIndex += 1) {
            if (book.tags[tagIndex] == tag) {
                hits.push_back(book);
                break;
            }
        }
    }
    return hits;
}

bool select_tag(const Store& lib, const string& tag, vector<Book>& out) {
    out.clear();
    if (tag.empty()) {
        out = store_all(lib);
        return true;
    }
    string lowered = lower_copy(tag);
    if (!valid_tag(lowered)) {
        return false;
    }
    out = filter_by_tag(lib, lowered);
    return true;
}
