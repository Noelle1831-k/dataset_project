#include "app.hpp"

using namespace std;

vector<Book> select_books(const Store &store, const string &status,
                          const string &genre) {
    vector<Book> selected;
    for (const Book &book : store.books) {
        if (status != "all" && book.status_name() != status) {
            continue;
        }
        if (!genre.empty() && book.genre != genre) {
            continue;
        }
        selected.push_back(book);
    }
    return selected;
}

vector<Book> sort_by_id(vector<Book> books) {
    sort(books.begin(), books.end(), [](const Book &left, const Book &right) {
        return left.id < right.id;
    });
    return books;
}

string format_book(const Book &book) {
    return "BOOK " + book.id + " " + book.title + " " + book.genre + " " +
           to_string(book.pages_read) + " " + to_string(book.total) + " " +
           to_string(book.priority) + " " + book.status_name();
}

vector<string> run_list(const Store &store, const vector<string> &tokens) {
    string status = "all";
    string genre;
    int top = 0;
    if (tokens.size() >= 2) {
        string mode = tokens[1];
        transform(mode.begin(), mode.end(), mode.begin(),
                  [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
        if (mode == "STATUS" && tokens.size() == 3) {
            status = parse_status(tokens[2]);
        } else if (mode == "GENRE" && tokens.size() == 3) {
            genre = parse_word(tokens[2]);
        } else if (mode == "TOP" && tokens.size() == 3) {
            top = static_cast<int>(parse_int(tokens[2], 1, 1000));
        } else {
            throw ParseError("ERR SYNTAX");
        }
    }
    vector<Book> books = select_books(store, status, genre);
    if (top > 0) {
        return rank_books(books, top);
    }
    books = sort_by_id(books);
    vector<string> lines;
    for (const Book &book : books) {
        lines.push_back(format_book(book));
    }
    return lines;
}
