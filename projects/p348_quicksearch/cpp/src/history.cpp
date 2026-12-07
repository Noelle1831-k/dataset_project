#include "app.hpp"

void recordSimple(Store &state, const std::string &kind, int bookId) {
    Action action;
    action.kind = kind;
    action.bookId = bookId;
    state.history.push_back(action);
}

void recordBook(Store &state, const std::string &kind, const Book &book, bool wasRead) {
    Action action;
    action.kind = kind;
    action.book = book;
    action.bookId = book.id;
    action.wasRead = wasRead;
    action.hasBook = true;
    state.history.push_back(action);
}

int undoActions(Store &state, int count) {
    int done = 0;
    while (done < count && !state.history.empty()) {
        Action action = state.history.back();
        state.history.pop_back();
        if (action.kind == "ADD") {
            int index = findIndex(state, action.bookId);
            if (index >= 0) {
                removeIndex(state, index);
            }
        } else if (action.kind == "UPDATE") {
            int index = findIndex(state, action.book.id);
            if (index >= 0) {
                state.books[static_cast<std::size_t>(index)] = action.book;
            }
        } else if (action.kind == "DEL") {
            addBook(state, action.book);
            if (action.wasRead) {
                addReading(state, action.book.id);
            }
        } else if (action.kind == "READ") {
            removeReading(state, action.bookId);
        } else if (action.kind == "DROP") {
            addReading(state, action.bookId);
        }
        done += 1;
    }
    return done;
}

void undoCommand(Store &state, const std::vector<std::string> &tokens,
                 std::vector<std::string> &out) {
    if (tokens.size() != 1 && tokens.size() != 2) {
        out.push_back("ERR ARGS");
        return;
    }
    int count = 1;
    if (tokens.size() == 2) {
        if (!parseInteger(tokens[1], count)) {
            out.push_back("ERR INT");
            return;
        }
        if (count < 1 || count > 100) {
            out.push_back("ERR RANGE");
            return;
        }
    }
    if (state.history.empty()) {
        out.push_back("ERR NO_UNDO");
        return;
    }
    int done = undoActions(state, count);
    out.push_back("OK UNDO " + std::to_string(done));
}
