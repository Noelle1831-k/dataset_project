#include "app.hpp"

std::string opBook(Vault &vault, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG";
    }
    const std::string &bid = tokens[1];
    const std::string &name = tokens[2];
    if (!validId(bid) || !validText(name)) {
        return "ERR ARG";
    }
    if (findBook(vault, bid) != NULL) {
        return "ERR DUP_BOOK";
    }
    addBook(vault, bid, name);
    recordUndo(vault, KIND_BOOK, "", bid, 0, 0, "");
    return "OK BOOK " + bid + " " + std::to_string(vault.books.size());
}

std::string opAdd(Vault &vault, const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return "ERR ARG";
    }
    const std::string &nid = tokens[1];
    const std::string &bid = tokens[2];
    const std::string &body = tokens[4];
    int prio = 0;
    if (!validId(nid) || !validId(bid)) {
        return "ERR ARG";
    }
    if (!parsePrio(tokens[3], prio)) {
        return "ERR RANGE";
    }
    if (!validText(body)) {
        return "ERR ARG";
    }
    if (findBook(vault, bid) == NULL) {
        return "ERR NO_BOOK";
    }
    if (findNote(vault, nid) != NULL) {
        return "ERR DUP_NOTE";
    }
    Note *note = addNote(vault, nid, bid, prio, body);
    recordUndo(vault, KIND_ADD, nid, bid, 0, 0, "");
    return "OK ADD " + nid + " " + bid + " " + std::to_string(noteScore(vault, *note));
}

std::string opEdit(Vault &vault, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARG";
    }
    const std::string &nid = tokens[1];
    const std::string &body = tokens[3];
    int prio = 0;
    if (!validId(nid)) {
        return "ERR ARG";
    }
    if (!parsePrio(tokens[2], prio)) {
        return "ERR RANGE";
    }
    if (!validText(body)) {
        return "ERR ARG";
    }
    Note *note = findNote(vault, nid);
    if (note == NULL || note->deleted) {
        return "ERR NO_NOTE";
    }
    recordUndo(vault, KIND_EDIT, nid, note->book, note->prio, note->rev, note->body);
    note->prio = prio;
    note->rev += 1;
    note->body = scramble(body, note->book, nid);
    return "OK EDIT " + nid + " " + std::to_string(note->rev) + " " +
           std::to_string(noteScore(vault, *note));
}

std::string opDel(Vault &vault, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARG";
    }
    const std::string &nid = tokens[1];
    if (!validId(nid)) {
        return "ERR ARG";
    }
    Note *note = findNote(vault, nid);
    if (note == NULL || note->deleted) {
        return "ERR NO_NOTE";
    }
    recordUndo(vault, KIND_DEL, nid, note->book, 0, 0, "");
    note->deleted = true;
    return "OK DEL " + nid + " " + std::to_string(activeCount(vault));
}
