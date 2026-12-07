#include "app.hpp"

bool noteMatches(Vault &vault, const Note &note, const std::string &bid,
                 const std::string &token) {
    (void)vault;
    if (note.deleted) {
        return false;
    }
    if (bid != "*" && note.book != bid) {
        return false;
    }
    if (token == "-") {
        return true;
    }
    return contains(unscramble(note.body, note.book, note.nid), token);
}

std::vector<Note *> collectHits(Vault &vault, const std::string &bid,
                                const std::string &token) {
    std::vector<Note *> hits;
    for (std::size_t i = 0; i < vault.notes.size(); ++i) {
        if (noteMatches(vault, vault.notes[i], bid, token)) {
            hits.push_back(&vault.notes[i]);
        }
    }
    sortNotes(vault, hits);
    return hits;
}

std::vector<std::string> opFind(Vault &vault, const std::vector<std::string> &tokens) {
    std::vector<std::string> lines;
    if (tokens.size() != 3) {
        lines.push_back("ERR ARG");
        return lines;
    }
    const std::string &bid = tokens[1];
    const std::string &token = tokens[2];
    if (bid != "*" && !validId(bid)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    if (bid != "*" && findBook(vault, bid) == NULL) {
        lines.push_back("ERR NO_BOOK");
        return lines;
    }
    if (token != "-" && !validText(token)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::vector<Note *> hits = collectHits(vault, bid, token);
    lines.push_back("RESULT " + std::to_string(hits.size()));
    for (std::size_t i = 0; i < hits.size(); ++i) {
        lines.push_back(formatRow(vault, *hits[i]));
    }
    return lines;
}
