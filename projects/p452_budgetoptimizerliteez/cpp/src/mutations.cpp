#include "app.hpp"

static HistRecord blankRecord(const std::string &tag) {
    HistRecord record;
    record.tag = tag;
    record.eid = 0;
    record.oldCents = 0;
    record.oldDay = 0;
    record.hadGoal = false;
    record.oldLimit = 0;
    record.snapshot.eid = 0;
    record.snapshot.kind = 'E';
    record.snapshot.cents = 0;
    record.snapshot.day = 0;
    return record;
}

std::vector<std::string> handleAdd(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() != 6) {
        return {"ERR SYNTAX"};
    }
    long long eid = parseInteger(tokens[1]);
    if (eid < 0) {
        return {"ERR SYNTAX"};
    }
    if (!validId(eid)) {
        return {"ERR BAD_ID"};
    }
    char kind = parseKind(tokens[2]);
    if (kind == '\0') {
        return {"ERR BAD_KIND"};
    }
    if (!validCat(tokens[3])) {
        return {"ERR BAD_CAT"};
    }
    long long cents = parseInteger(tokens[4]);
    if (cents < 0) {
        return {"ERR SYNTAX"};
    }
    if (!validAmount(cents)) {
        return {"ERR BAD_AMOUNT"};
    }
    long long day = parseInteger(tokens[5]);
    if (day < 0) {
        return {"ERR SYNTAX"};
    }
    if (!validDay(day)) {
        return {"ERR BAD_DAY"};
    }
    if (findEntry(st, static_cast<int>(eid)) != nullptr) {
        return {"ERR ID_EXISTS"};
    }
    if (static_cast<int>(st.items.size()) >= MAX_ITEMS) {
        return {"ERR CAPACITY"};
    }
    HistRecord record = blankRecord("del");
    record.eid = static_cast<int>(eid);
    if (!pushHistory(st, record)) {
        return {"ERR CAPACITY"};
    }
    Entry entry;
    entry.eid = static_cast<int>(eid);
    entry.kind = kind;
    entry.cat = tokens[3];
    entry.cents = cents;
    entry.day = static_cast<int>(day);
    addEntry(st, entry);
    return {"OK ADD " + std::to_string(eid) + " " + std::to_string(st.items.size())};
}

std::vector<std::string> handleUpd(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return {"ERR SYNTAX"};
    }
    long long eid = parseInteger(tokens[1]);
    if (eid < 0) {
        return {"ERR SYNTAX"};
    }
    if (!validId(eid)) {
        return {"ERR BAD_ID"};
    }
    long long cents = parseInteger(tokens[2]);
    if (cents < 0) {
        return {"ERR SYNTAX"};
    }
    if (!validAmount(cents)) {
        return {"ERR BAD_AMOUNT"};
    }
    long long day = parseInteger(tokens[3]);
    if (day < 0) {
        return {"ERR SYNTAX"};
    }
    if (!validDay(day)) {
        return {"ERR BAD_DAY"};
    }
    Entry *entry = findEntry(st, static_cast<int>(eid));
    if (entry == nullptr) {
        return {"ERR ID_MISSING"};
    }
    HistRecord record = blankRecord("upd");
    record.eid = static_cast<int>(eid);
    record.oldCents = entry->cents;
    record.oldDay = entry->day;
    if (!pushHistory(st, record)) {
        return {"ERR CAPACITY"};
    }
    entry->cents = cents;
    entry->day = static_cast<int>(day);
    return {"OK UPD " + std::to_string(eid) + " " + std::to_string(st.items.size())};
}

std::vector<std::string> handleDel(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR SYNTAX"};
    }
    long long eid = parseInteger(tokens[1]);
    if (eid < 0) {
        return {"ERR SYNTAX"};
    }
    if (!validId(eid)) {
        return {"ERR BAD_ID"};
    }
    Entry *entry = findEntry(st, static_cast<int>(eid));
    if (entry == nullptr) {
        return {"ERR ID_MISSING"};
    }
    HistRecord record = blankRecord("add");
    record.snapshot = *entry;
    if (!pushHistory(st, record)) {
        return {"ERR CAPACITY"};
    }
    Entry discarded;
    removeEntry(st, static_cast<int>(eid), &discarded);
    return {"OK DEL " + std::to_string(eid) + " " + std::to_string(st.items.size())};
}

std::vector<std::string> handleGoal(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return {"ERR SYNTAX"};
    }
    if (!validCat(tokens[1])) {
        return {"ERR BAD_CAT"};
    }
    long long limit = parseInteger(tokens[2]);
    if (limit < 0) {
        return {"ERR SYNTAX"};
    }
    if (!validLimit(limit)) {
        return {"ERR BAD_LIMIT"};
    }
    bool existed = hasGoal(st, tokens[1]);
    if (!existed && static_cast<int>(st.goals.size()) >= MAX_GOALS) {
        return {"ERR CAPACITY"};
    }
    HistRecord record = blankRecord("goal");
    record.cat = tokens[1];
    record.hadGoal = existed;
    record.oldLimit = existed ? goalLimit(st, tokens[1]) : 0;
    if (!pushHistory(st, record)) {
        return {"ERR CAPACITY"};
    }
    setGoal(st, tokens[1], limit);
    return {"OK GOAL " + tokens[1] + " " + std::to_string(limit) + " "
            + std::to_string(st.goals.size())};
}
