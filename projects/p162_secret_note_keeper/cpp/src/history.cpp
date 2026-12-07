#include "app.hpp"

void recordUndo(Vault &vault, int kind, const std::string &nid, const std::string &bid,
                int oldPrio, int oldRev, const std::string &oldBody) {
    UndoRec entry;
    entry.kind = kind;
    entry.nid = nid;
    entry.bid = bid;
    entry.oldPrio = oldPrio;
    entry.oldRev = oldRev;
    entry.oldBody = oldBody;
    vault.undoStack.push_back(entry);
}

void pruneUndo(Vault &vault) {
    std::vector<UndoRec> keep;
    for (std::size_t i = 0; i < vault.undoStack.size(); ++i) {
        UndoRec &entry = vault.undoStack[i];
        if (entry.kind == KIND_BOOK) {
            keep.push_back(entry);
            continue;
        }
        if (findNote(vault, entry.nid) != NULL) {
            keep.push_back(entry);
        }
    }
    vault.undoStack.swap(keep);
}

std::string undoLast(Vault &vault) {
    if (vault.undoStack.empty()) {
        return "ERR NOTHING_TO_UNDO";
    }
    UndoRec entry = vault.undoStack.back();
    vault.undoStack.pop_back();
    if (entry.kind == KIND_BOOK) {
        int removed = dropBook(vault, entry.bid);
        pruneUndo(vault);
        return "OK UNDO BOOK " + entry.bid + " " + std::to_string(removed);
    }
    if (entry.kind == KIND_ADD) {
        for (std::size_t i = 0; i < vault.notes.size(); ++i) {
            if (vault.notes[i].nid == entry.nid) {
                vault.notes.erase(vault.notes.begin() + (long)i);
                break;
            }
        }
        pruneUndo(vault);
        return "OK UNDO ADD " + entry.nid;
    }
    Note *note = findNote(vault, entry.nid);
    if (note == NULL) {
        pruneUndo(vault);
        return "ERR NO_NOTE";
    }
    if (entry.kind == KIND_EDIT) {
        note->prio = entry.oldPrio;
        note->rev = entry.oldRev;
        note->body = entry.oldBody;
        return "OK UNDO EDIT " + note->nid + " " + std::to_string(note->rev);
    }
    note->deleted = false;
    return "OK UNDO DEL " + note->nid;
}
