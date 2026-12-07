#include "app.hpp"

namespace dsx {

std::size_t History::size() const {
    return entries.size();
}

void History::push(const Entry &entry) {
    if (entries.size() >= static_cast<std::size_t>(MAX_HISTORY)) {
        entries.erase(entries.begin());
    }
    entries.push_back(entry);
}

bool History::pop(Entry &out) {
    if (entries.empty()) {
        return false;
    }
    out = entries.back();
    entries.pop_back();
    return true;
}

void History::clear() {
    entries.clear();
}

UndoResult undoOnce(Store &store, History &history) {
    Entry entry;
    if (!history.pop(entry)) {
        return UndoResult();
    }
    Dataset *dataset = store.find(entry.ds);
    if (dataset == nullptr) {
        UndoResult missing;
        missing.present = true;
        missing.field = "missing";
        return missing;
    }
    UndoResult result;
    result.present = true;
    result.rid = entry.rid;
    if (entry.kind == "add") {
        int index = store.rowIndex(*dataset, entry.rid);
        Record removed;
        if (index >= 0) {
            store.removeAt(*dataset, index, removed);
        }
        dataset->nextId = entry.prevNextId;
        result.field = "add";
        return result;
    }
    if (entry.kind == "del") {
        store.insertAt(*dataset, entry.record, entry.pos);
        result.field = "del";
        return result;
    }
    int index = store.rowIndex(*dataset, entry.rid);
    if (index >= 0) {
        Record &record = dataset->records[static_cast<std::size_t>(index)];
        if (entry.field == "name") {
            record.name = entry.oldStr;
        } else if (entry.field == "group") {
            record.group = entry.oldStr;
        } else {
            record.value = entry.oldInt;
        }
    }
    result.field = entry.field;
    return result;
}

std::string doUndo(Store &store, const std::vector<std::string> &tokens,
                   History &history) {
    if (tokens.size() != 1 && tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    int count = 1;
    if (tokens.size() == 2) {
        if (!parseUint(tokens[1], count) || count == 0) {
            return "ERR BAD_ARG";
        }
    }
    if (history.size() == 0) {
        return "ERR NO_HISTORY";
    }
    std::vector<std::string> lines;
    int done = 0;
    while (done < count) {
        UndoResult result = undoOnce(store, history);
        if (!result.present) {
            break;
        }
        if (result.field == "missing") {
            continue;
        }
        lines.push_back("UNDO " + std::to_string(result.rid) + " " +
                        result.field);
        done += 1;
    }
    std::string output = "OK UNDO " + std::to_string(done);
    for (std::size_t index = 0; index < lines.size(); index += 1) {
        output += "\n" + lines[index];
    }
    return output;
}

}  // namespace dsx
