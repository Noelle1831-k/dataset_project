#include "app.hpp"

int noteKey(const std::string &bid, const std::string &nid) {
    int total = 0;
    for (std::size_t i = 0; i < bid.size(); ++i) {
        total += (int)bid[i] * 3;
    }
    for (std::size_t i = 0; i < nid.size(); ++i) {
        total += (int)nid[i] * 5;
    }
    return total % PRINT_SPAN;
}

std::string scramble(const std::string &plain, const std::string &bid, const std::string &nid) {
    int base = noteKey(bid, nid);
    std::string out;
    out.reserve(plain.size());
    for (std::size_t i = 0; i < plain.size(); ++i) {
        int delta = (base + (int)i * 7) % PRINT_SPAN;
        int code = ((int)plain[i] - PRINT_BASE + delta) % PRINT_SPAN + PRINT_BASE;
        out.push_back((char)code);
    }
    return out;
}

std::string unscramble(const std::string &cipher, const std::string &bid, const std::string &nid) {
    int base = noteKey(bid, nid);
    std::string out;
    out.reserve(cipher.size());
    for (std::size_t i = 0; i < cipher.size(); ++i) {
        int delta = (base + (int)i * 7) % PRINT_SPAN;
        int code = ((int)cipher[i] - PRINT_BASE - delta) % PRINT_SPAN;
        if (code < 0) {
            code += PRINT_SPAN;
        }
        out.push_back((char)(code + PRINT_BASE));
    }
    return out;
}

Book *findBook(Vault &vault, const std::string &bid) {
    for (std::size_t i = 0; i < vault.books.size(); ++i) {
        if (vault.books[i].bid == bid) {
            return &vault.books[i];
        }
    }
    return NULL;
}

Note *findNote(Vault &vault, const std::string &nid) {
    for (std::size_t i = 0; i < vault.notes.size(); ++i) {
        if (vault.notes[i].nid == nid) {
            return &vault.notes[i];
        }
    }
    return NULL;
}

void addBook(Vault &vault, const std::string &bid, const std::string &name) {
    vault.bookSeq += 1;
    Book book;
    book.bid = bid;
    book.name = name;
    book.seq = vault.bookSeq;
    vault.books.push_back(book);
}

Note *addNote(Vault &vault, const std::string &nid, const std::string &bid, int prio,
              const std::string &plain) {
    vault.noteSeq += 1;
    Note note;
    note.nid = nid;
    note.book = bid;
    note.prio = prio;
    note.body = scramble(plain, bid, nid);
    note.rev = 0;
    note.seq = vault.noteSeq;
    note.deleted = false;
    vault.notes.push_back(note);
    return &vault.notes.back();
}

int dropBook(Vault &vault, const std::string &bid) {
    std::vector<Note> kept;
    int removed = 0;
    for (std::size_t i = 0; i < vault.notes.size(); ++i) {
        if (vault.notes[i].book == bid) {
            removed += 1;
            continue;
        }
        kept.push_back(vault.notes[i]);
    }
    vault.notes.swap(kept);
    for (std::size_t i = 0; i < vault.books.size(); ++i) {
        if (vault.books[i].bid == bid) {
            vault.books.erase(vault.books.begin() + (long)i);
            break;
        }
    }
    return removed;
}

std::vector<Note *> activeNotes(Vault &vault) {
    std::vector<Note *> out;
    for (std::size_t i = 0; i < vault.notes.size(); ++i) {
        if (!vault.notes[i].deleted) {
            out.push_back(&vault.notes[i]);
        }
    }
    return out;
}

int activeCount(Vault &vault) {
    int total = 0;
    for (std::size_t i = 0; i < vault.notes.size(); ++i) {
        if (!vault.notes[i].deleted) {
            total += 1;
        }
    }
    return total;
}

int bookActiveCount(Vault &vault, const std::string &bid) {
    int total = 0;
    for (std::size_t i = 0; i < vault.notes.size(); ++i) {
        if (vault.notes[i].book == bid && !vault.notes[i].deleted) {
            total += 1;
        }
    }
    return total;
}

int seqOfBook(Vault &vault, const std::string &bid) {
    Book *book = findBook(vault, bid);
    if (book == NULL) {
        return 0;
    }
    return book->seq;
}
