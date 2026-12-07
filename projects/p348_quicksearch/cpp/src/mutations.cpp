#include "app.hpp"

static bool validateBookArgs(const std::vector<std::string> &tokens, Book &book,
                             std::string &error) {
    if (tokens.size() != 7) {
        error = "ERR ARGS";
        return false;
    }
    int bookId = 0;
    int year = 0;
    int score = 0;
    if (!parseInteger(tokens[1], bookId) || !parseInteger(tokens[2], year) ||
        !parseInteger(tokens[3], score)) {
        error = "ERR INT";
        return false;
    }
    if (bookId < 1 || bookId > 999999 || year < 0 || year > 2100 ||
        score < 0 || score > 10000) {
        error = "ERR RANGE";
        return false;
    }
    std::string title;
    std::string author;
    std::string summary;
    if (!textField(tokens[4], 80, title) || !textField(tokens[5], 60, author) ||
        !textField(tokens[6], 200, summary)) {
        error = "ERR FIELD";
        return false;
    }
    book = makeBook(bookId, year, score, title, author, summary);
    return true;
}

bool addBookCommand(Store &state, const std::vector<std::string> &tokens,
                    std::vector<std::string> &out) {
    Book book;
    std::string error;
    if (!validateBookArgs(tokens, book, error)) {
        out.push_back(error);
        return false;
    }
    if (findBook(state, book.id) != NULL) {
        out.push_back("ERR EXISTS");
        return false;
    }
    if (!addBook(state, book)) {
        out.push_back("ERR CAPACITY");
        return false;
    }
    recordSimple(state, "ADD", book.id);
    out.push_back("OK ADD " + std::to_string(book.id));
    return true;
}

bool updateBookCommand(Store &state, const std::vector<std::string> &tokens,
                       std::vector<std::string> &out) {
    Book book;
    std::string error;
    if (!validateBookArgs(tokens, book, error)) {
        out.push_back(error);
        return false;
    }
    int index = findIndex(state, book.id);
    if (index < 0) {
        out.push_back("ERR NOT_FOUND");
        return false;
    }
    Book oldBook = state.books[static_cast<std::size_t>(index)];
    state.books[static_cast<std::size_t>(index)] = book;
    recordBook(state, "UPDATE", oldBook, false);
    out.push_back("OK UPDATE " + std::to_string(book.id));
    return true;
}

bool deleteBookCommand(Store &state, const std::vector<std::string> &tokens,
                       std::vector<std::string> &out) {
    if (tokens.size() != 2) {
        out.push_back("ERR ARGS");
        return false;
    }
    int bookId = 0;
    if (!parseInteger(tokens[1], bookId)) {
        out.push_back("ERR INT");
        return false;
    }
    if (bookId < 1 || bookId > 999999) {
        out.push_back("ERR RANGE");
        return false;
    }
    int index = findIndex(state, bookId);
    if (index < 0) {
        out.push_back("ERR NOT_FOUND");
        return false;
    }
    Book oldBook = state.books[static_cast<std::size_t>(index)];
    bool wasRead = isReading(state, bookId);
    removeIndex(state, index);
    if (wasRead) {
        removeReading(state, bookId);
    }
    recordBook(state, "DEL", oldBook, wasRead);
    out.push_back("OK DEL " + std::to_string(bookId));
    return true;
}

bool readBookCommand(Store &state, const std::vector<std::string> &tokens,
                     std::vector<std::string> &out) {
    if (tokens.size() != 2) {
        out.push_back("ERR ARGS");
        return false;
    }
    int bookId = 0;
    if (!parseInteger(tokens[1], bookId)) {
        out.push_back("ERR INT");
        return false;
    }
    if (findBook(state, bookId) == NULL) {
        out.push_back("ERR NOT_FOUND");
        return false;
    }
    if (isReading(state, bookId)) {
        out.push_back("ERR DUP_READ");
        return false;
    }
    addReading(state, bookId);
    recordSimple(state, "READ", bookId);
    out.push_back("OK READ " + std::to_string(bookId));
    return true;
}

bool dropBookCommand(Store &state, const std::vector<std::string> &tokens,
                     std::vector<std::string> &out) {
    if (tokens.size() != 2) {
        out.push_back("ERR ARGS");
        return false;
    }
    int bookId = 0;
    if (!parseInteger(tokens[1], bookId)) {
        out.push_back("ERR INT");
        return false;
    }
    if (!removeReading(state, bookId)) {
        out.push_back("ERR NOT_READ");
        return false;
    }
    recordSimple(state, "DROP", bookId);
    out.push_back("OK DROP " + std::to_string(bookId));
    return true;
}
