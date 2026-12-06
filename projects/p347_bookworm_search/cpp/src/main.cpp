#include "app.hpp"

#include <iostream>

using namespace std;

static string handle_search(Store& lib, const string& rest) {
    vector<string> fields;
    if (!split_fields(rest, 2, fields)) {
        return ERR_ARG_COUNT;
    }
    string mode = lower_copy(fields[0]);
    QueryParse parsed = parse_query(mode, fields[1]);
    if (!parsed.ok) {
        return parsed.error;
    }
    vector<Book> hits = search_books(lib, mode, parsed.text);
    vector<Book> ordered = rank_books(hits);
    string output = "RESULT " + to_string(static_cast<int>(ordered.size()));
    for (size_t index = 0; index < ordered.size(); index += 1) {
        output += "\n" + format_book(ordered[index]);
    }
    return output;
}

static string handle_top(Store& lib, const string& rest) {
    if (rest.empty()) {
        return ERR_ARG_COUNT;
    }
    vector<string> fields;
    if (rest.find('|') != string::npos) {
        if (!split_fields(rest, 2, fields)) {
            return ERR_ARG_COUNT;
        }
    } else {
        fields.push_back(trim(rest));
    }
    ParsedInt parsed = parse_int(fields[0], 0, 100);
    if (parsed.code == BAD_RANGE) {
        return ERR_BAD_RANGE;
    }
    if (parsed.code != OK) {
        return ERR_BAD_VALUE;
    }
    string tag = "";
    if (fields.size() == 2) {
        tag = lower_copy(trim(fields[1]));
        if (!valid_tag(tag)) {
            return ERR_BAD_VALUE;
        }
    }
    vector<Book> candidates;
    if (!select_tag(lib, tag, candidates)) {
        return ERR_BAD_VALUE;
    }
    vector<Book> picked = top_books(candidates, parsed.value);
    string output = "RANK " + to_string(static_cast<int>(picked.size()));
    for (size_t index = 0; index < picked.size(); index += 1) {
        output += "\nRANK " + to_string(static_cast<int>(index) + 1) + "|" +
                  picked[index].id + "|" + to_string(score_book(picked[index]));
    }
    return output;
}

static string handle_stats(Store& lib, const string& rest) {
    vector<Book> books;
    if (rest.empty()) {
        books = store_all(lib);
    } else {
        string tag = lower_copy(trim(rest));
        if (!valid_tag(tag)) {
            return ERR_BAD_VALUE;
        }
        books = filter_by_tag(lib, tag);
    }
    return format_stats(compute_stats(books));
}

static string dispatch(Store& lib, History& hist, const string& line, bool& quit) {
    quit = false;
    Token token = tokenize_line(line);
    if (!token.ok) {
        return "";
    }
    if (token.command == "QUIT") {
        quit = true;
        return "";
    }
    if (token.command == "ADD") {
        return add_book(lib, hist, token.rest).message;
    }
    if (token.command == "UPDATE") {
        return update_book(lib, hist, token.rest).message;
    }
    if (token.command == "DEL") {
        return delete_book(lib, hist, token.rest).message;
    }
    if (token.command == "UNDO") {
        if (!token.rest.empty()) {
            return ERR_ARG_COUNT;
        }
        return perform_undo(lib, hist).message;
    }
    if (token.command == "SEARCH") {
        return handle_search(lib, token.rest);
    }
    if (token.command == "TOP") {
        return handle_top(lib, token.rest);
    }
    if (token.command == "STATS") {
        return handle_stats(lib, token.rest);
    }
    return ERR_SYNTAX;
}

int main(void) {
    Store lib;
    store_init(lib);
    History hist;
    history_init(hist);
    string line;
    while (getline(cin, line)) {
        bool quit = false;
        string output = dispatch(lib, hist, line, quit);
        if (quit) {
            break;
        }
        if (!output.empty()) {
            cout << output << "\n";
        }
    }
    return 0;
}
