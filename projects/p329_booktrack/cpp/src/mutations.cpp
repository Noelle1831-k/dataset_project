#include "app.hpp"

using namespace std;

vector<string> add_book(Store &store, History &history,
                        const vector<string> &tokens) {
    require_count(tokens, 6);
    string book_id = parse_word(tokens[1]);
    string title = parse_word(tokens[2]);
    int total = static_cast<int>(parse_int(tokens[3], 1, 1000000));
    string genre = parse_word(tokens[4]);
    int priority = static_cast<int>(parse_int(tokens[5], 0, 100));
    if (store.get(book_id) != nullptr) {
        throw ParseError("ERR DUP");
    }
    history.record(store.snapshot());
    store.add(Book(book_id, title, total, genre, priority));
    return vector<string>{"OK ADD " + book_id};
}

vector<string> log_progress(Store &store, History &history,
                            const vector<string> &tokens) {
    require_count(tokens, 3);
    Book *book = store.get(parse_word(tokens[1]));
    if (book == nullptr) {
        throw ParseError("ERR NOT_FOUND");
    }
    long long pages = parse_int(tokens[2], 1, 1000000);
    if (book->status() == 2) {
        throw ParseError("ERR STATE");
    }
    history.record(store.snapshot());
    long long updated = static_cast<long long>(book->pages_read) + pages;
    book->pages_read = updated >= book->total ? book->total
                                              : static_cast<int>(updated);
    return vector<string>{"OK LOG " + book->id + " " +
                          to_string(book->pages_read) + " " +
                          book->status_name()};
}

vector<string> edit_book(Store &store, History &history,
                         const vector<string> &tokens) {
    require_count(tokens, 4);
    Book *book = store.get(parse_word(tokens[1]));
    if (book == nullptr) {
        throw ParseError("ERR NOT_FOUND");
    }
    string field = parse_field(tokens[2]);
    string text_value;
    int number_value = 0;
    if (field == "TITLE" || field == "GENRE") {
        text_value = parse_word(tokens[3]);
    } else if (field == "TOTAL") {
        number_value = static_cast<int>(parse_int(tokens[3], 1, 1000000));
    } else {
        number_value = static_cast<int>(parse_int(tokens[3], 0, 100));
    }
    history.record(store.snapshot());
    string output_value;
    if (field == "TITLE") {
        book->title = text_value;
        output_value = text_value;
    } else if (field == "GENRE") {
        book->genre = text_value;
        output_value = text_value;
    } else if (field == "PRIORITY") {
        book->priority = number_value;
        output_value = to_string(number_value);
    } else {
        book->total = number_value;
        if (book->pages_read > number_value) {
            book->pages_read = number_value;
        }
        output_value = to_string(number_value);
    }
    return vector<string>{"OK EDIT " + book->id + " " + field + " " +
                          output_value};
}

vector<string> delete_book(Store &store, History &history,
                           const vector<string> &tokens) {
    require_count(tokens, 2);
    string book_id = parse_word(tokens[1]);
    if (store.get(book_id) == nullptr) {
        throw ParseError("ERR NOT_FOUND");
    }
    history.record(store.snapshot());
    store.remove(book_id);
    return vector<string>{"OK DEL " + book_id};
}

long long set_goal(Store &store, History &history,
                   const vector<string> &tokens) {
    require_count(tokens, 2);
    long long goal = parse_int(tokens[1], 0, 10000000);
    history.record(store.snapshot());
    store.goal = goal;
    return goal;
}
