#include "app.hpp"

int noteScore(Vault &vault, const Note &note) {
    return note.prio * 1000 + note.size() * 2 + note.rev * 11 + seqOfBook(vault, note.book) * 5;
}

void sortNotes(Vault &vault, std::vector<Note *> &items) {
    std::stable_sort(items.begin(), items.end(), [&vault](Note *left, Note *right) {
        int a = noteScore(vault, *left);
        int b = noteScore(vault, *right);
        if (a != b) {
            return a > b;
        }
        return left->nid < right->nid;
    });
}

std::string formatRow(Vault &vault, const Note &note) {
    std::string plain = unscramble(note.body, note.book, note.nid);
    return "N " + note.nid + " " + note.book + " " + std::to_string(note.prio) + " " +
           std::to_string(note.rev) + " " + std::to_string(note.size()) + " " +
           std::to_string(noteScore(vault, note)) + " " + plain;
}

std::vector<std::string> opRank(Vault &vault, const std::vector<std::string> &tokens) {
    std::vector<std::string> lines;
    if (tokens.size() != 2) {
        lines.push_back("ERR ARG");
        return lines;
    }
    int k = 0;
    if (!parseRank(tokens[1], k)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    std::vector<Note *> ranked = activeNotes(vault);
    sortNotes(vault, ranked);
    int taken = k;
    if (taken > (int)ranked.size()) {
        taken = (int)ranked.size();
    }
    lines.push_back("RANKED " + std::to_string(k) + " " + std::to_string(taken));
    int i = 0;
    while (i < taken) {
        lines.push_back(formatRow(vault, *ranked[i]));
        i += 1;
    }
    return lines;
}
