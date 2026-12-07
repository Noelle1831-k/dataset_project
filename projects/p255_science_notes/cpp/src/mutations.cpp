#include "app.hpp"

std::string createBook(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR BAD_ARGS";
    }
    if (!validKey(args[0]) || !validKey(args[1])) {
        return "ERR BAD_KEY";
    }
    if (findBook(store, args[0]) != nullptr) {
        return "ERR DUP_BOOK";
    }
    addBook(store, args[0], args[1]);
    return "OK BOOK " + args[0];
}

std::string createNote(Store &store, const std::vector<std::string> &args) {
    if (args.size() < 5) {
        return "ERR BAD_ARGS";
    }
    if (!validKey(args[0]) || !validKey(args[1]) || !validKey(args[2])) {
        return "ERR BAD_KEY";
    }
    int score = 0;
    std::string error;
    if (!scoreArg(args[3], score, error)) {
        return error;
    }
    if (findBook(store, args[1]) == nullptr) {
        return "ERR NO_BOOK";
    }
    if (findNote(store, args[0]) != nullptr) {
        return "ERR DUP_NOTE";
    }
    addNote(store, args[0], args[1], args[2], score, textArg(args, 4));
    return "OK ADD " + args[0];
}

std::string updateNote(Store &store, const std::vector<std::string> &args) {
    if (args.size() < 4) {
        return "ERR BAD_ARGS";
    }
    Note *note = findNote(store, args[0]);
    if (note == nullptr) {
        return "ERR NO_NOTE";
    }
    if (!validKey(args[2])) {
        return "ERR BAD_KEY";
    }
    int score = 0;
    std::string error;
    if (!scoreArg(args[1], score, error)) {
        return error;
    }
    note->score = score;
    note->tag = args[2];
    note->text = textArg(args, 3);
    return "OK UPD " + note->id;
}

std::string deleteNote(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR BAD_ARGS";
    }
    if (findNote(store, args[0]) == nullptr) {
        return "ERR NO_NOTE";
    }
    removeNote(store, args[0]);
    return "OK DEL " + args[0];
}

std::string toggleMark(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR BAD_ARGS";
    }
    Note *note = findNote(store, args[0]);
    if (note == nullptr) {
        return "ERR NO_NOTE";
    }
    note->marked = 1 - note->marked;
    return "OK MARK " + note->id + " " + std::to_string(note->marked);
}
