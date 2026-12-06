#include "app.hpp"

#include <iostream>
#include <string>

static void emitError(const std::string &code) {
    std::cout << "ERR " << code << "\n";
}

static void handleAdd(Store &store, History &history,
                      const std::vector<std::string> &parts) {
    if (parts.size() != 8) {
        emitError("ARGS");
        return;
    }
    if (!validId(parts[1])) {
        emitError("BAD_ID");
        return;
    }
    if (!validTitle(parts[2])) {
        emitError("BAD_TITLE");
        return;
    }
    if (!validRegion(parts[3])) {
        emitError("BAD_REGION");
        return;
    }
    if (!isKind(parts[4])) {
        emitError("BAD_KIND");
        return;
    }
    IntResult quality = parseQuality(parts[5]);
    if (!quality.ok) {
        emitError(quality.code);
        return;
    }
    IntResult popularity = parseQuality(parts[6]);
    if (!popularity.ok) {
        emitError(popularity.code);
        return;
    }
    IntResult visits = parseVisits(parts[7]);
    if (!visits.ok) {
        emitError(visits.code);
        return;
    }
    Entry entry;
    entry.id = parts[1];
    entry.title = parts[2];
    entry.region = parts[3];
    entry.kind = parts[4];
    entry.quality = quality.value;
    entry.popularity = popularity.value;
    entry.visits = visits.value;
    std::string result = addEntry(store, history, entry);
    if (!result.empty()) {
        emitError(result);
        return;
    }
    std::cout << "OK ADD " << entry.id << "\n";
}

static void handleUpdate(Store &store, History &history,
                         const std::vector<std::string> &parts) {
    if (parts.size() != 4) {
        emitError("ARGS");
        return;
    }
    if (!validId(parts[1])) {
        emitError("BAD_ID");
        return;
    }
    if (!isField(parts[2])) {
        emitError("BAD_FIELD");
        return;
    }
    std::string result = updateEntry(
        store, history, parts[1], parts[2], parts[3]
    );
    if (!result.empty()) {
        emitError(result);
        return;
    }
    std::cout << "OK UPDATE " << parts[1] << "\n";
}

static void handleDelete(Store &store, History &history,
                         const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        emitError("ARGS");
        return;
    }
    if (!validId(parts[1])) {
        emitError("BAD_ID");
        return;
    }
    std::string result = deleteEntry(store, history, parts[1]);
    if (!result.empty()) {
        emitError(result);
        return;
    }
    std::cout << "OK DELETE " << parts[1] << "\n";
}

static void handleUndo(Store &store, History &history,
                       const std::vector<std::string> &parts) {
    if (parts.size() != 1) {
        emitError("ARGS");
        return;
    }
    Action record;
    if (!undoEntry(store, history, record)) {
        emitError("EMPTY_HISTORY");
        return;
    }
    std::cout << "OK UNDO " << record.action << " " << record.id << "\n";
}

static void handleList(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 5) {
        emitError("ARGS");
        return;
    }
    if (parts[1] != "*" && !validRegion(parts[1])) {
        emitError("BAD_REGION");
        return;
    }
    if (parts[2] != "*" && !isKind(parts[2])) {
        emitError("BAD_KIND");
        return;
    }
    IntResult minimum = parseQuality(parts[3]);
    if (!minimum.ok) {
        emitError(minimum.code);
        return;
    }
    IntResult limit = parseCount(parts[4], 1000);
    if (!limit.ok) {
        emitError(limit.code);
        return;
    }
    std::vector<Entry> selected = selectEntries(
        store, parts[1], parts[2], minimum.value, limit.value
    );
    std::cout << "LIST " << selected.size() << "\n";
    for (size_t i = 0; i < selected.size(); i += 1) {
        std::cout << listingRow(selected[i]) << "\n";
    }
}

static void handleRank(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 4) {
        emitError("ARGS");
        return;
    }
    IntResult limit = parseCount(parts[1], 1000);
    if (!limit.ok) {
        emitError(limit.code);
        return;
    }
    if (parts[2] != "*" && !validRegion(parts[2])) {
        emitError("BAD_REGION");
        return;
    }
    if (parts[3] != "*" && !isKind(parts[3])) {
        emitError("BAD_KIND");
        return;
    }
    std::vector<std::string> rows = orderedRank(
        store, limit.value, parts[2], parts[3]
    );
    std::cout << "RANK " << rows.size() << "\n";
    for (size_t i = 0; i < rows.size(); i += 1) {
        std::cout << rows[i] << "\n";
    }
}

static void handleStats(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 3) {
        emitError("ARGS");
        return;
    }
    if (parts[1] != "*" && !validRegion(parts[1])) {
        emitError("BAD_REGION");
        return;
    }
    if (parts[2] != "*" && !isKind(parts[2])) {
        emitError("BAD_KIND");
        return;
    }
    Stats stats = computeStats(store, parts[1], parts[2]);
    std::cout << statsLine(stats) << "\n";
}

static bool dispatch(Store &store, History &history, const std::string &line) {
    std::vector<std::string> parts = tokenize(line);
    if (parts.empty()) {
        return true;
    }
    std::string command = upperCommand(parts[0]);
    if (command == "QUIT") {
        if (parts.size() != 1) {
            emitError("ARGS");
            return true;
        }
        return false;
    }
    if (command == "ADD") {
        handleAdd(store, history, parts);
    } else if (command == "UPDATE") {
        handleUpdate(store, history, parts);
    } else if (command == "DELETE") {
        handleDelete(store, history, parts);
    } else if (command == "UNDO") {
        handleUndo(store, history, parts);
    } else if (command == "LIST") {
        handleList(store, parts);
    } else if (command == "RANK") {
        handleRank(store, parts);
    } else if (command == "STATS") {
        handleStats(store, parts);
    } else {
        emitError("UNKNOWN_COMMAND");
    }
    return true;
}

int main() {
    Store store = newStore();
    History history = newHistory();
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!dispatch(store, history, line)) {
            break;
        }
    }
    return 0;
}
