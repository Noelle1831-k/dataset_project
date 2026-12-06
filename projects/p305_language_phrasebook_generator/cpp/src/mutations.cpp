#include "app.hpp"

Lines doAdd(Store &store, Journal &journal, const Lines &args) {
    Lines out;
    if (args.size() != 4) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    const std::string &pid = args[0];
    if (!isIdent(pid)) {
        out.push_back("ERR ID");
        return out;
    }
    int slot = categoryIndex(args[1]);
    if (slot < 0) {
        out.push_back("ERR CAT");
        return out;
    }
    int level = 0;
    if (!parseLevel(args[2], level)) {
        out.push_back("ERR LEVEL");
        return out;
    }
    if (!isTextToken(args[3])) {
        out.push_back("ERR TEXT");
        return out;
    }
    if (store.records.find(pid) != store.records.end()) {
        out.push_back("ERR DUP");
        return out;
    }
    if (storeSize(store) >= MAX_PHRASES) {
        out.push_back("ERR FULL");
        return out;
    }
    journalPush(journal, pid, "ADD", imageOf(NULL));
    putRecord(store, makeRecord(pid, CATEGORIES[slot], level, args[3], 0));
    out.push_back("OK ADD " + pid);
    return out;
}

Lines doUpd(Store &store, Journal &journal, const Lines &args) {
    Lines out;
    if (args.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    const std::string &pid = args[0];
    if (!isIdent(pid)) {
        out.push_back("ERR ID");
        return out;
    }
    int slot = fieldIndex(args[1]);
    if (slot < 0) {
        out.push_back("ERR FIELD");
        return out;
    }
    std::map<std::string, Record>::iterator it = store.records.find(pid);
    if (it == store.records.end()) {
        out.push_back("ERR NOENT");
        return out;
    }
    Record &rec = it->second;
    const std::string &value = args[2];
    int catSlot = -1;
    int level = 0;
    int mastery = 0;
    if (slot == 0) {
        catSlot = categoryIndex(value);
        if (catSlot < 0) {
            out.push_back("ERR CAT");
            return out;
        }
    } else if (slot == 1) {
        if (!parseLevel(value, level)) {
            out.push_back("ERR LEVEL");
            return out;
        }
    } else if (slot == 2) {
        if (!parseMastery(value, mastery)) {
            out.push_back("ERR VALUE");
            return out;
        }
    } else if (!isTextToken(value)) {
        out.push_back("ERR TEXT");
        return out;
    }
    journalPush(journal, pid, "UPD", imageOf(&rec));
    if (slot == 0) {
        rec.cat = CATEGORIES[catSlot];
    } else if (slot == 1) {
        rec.level = level;
    } else if (slot == 2) {
        rec.mastery = mastery;
    } else {
        rec.text = value;
    }
    out.push_back("OK UPD " + pid);
    return out;
}

Lines doDel(Store &store, Journal &journal, const Lines &args) {
    Lines out;
    if (args.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    const std::string &pid = args[0];
    if (!isIdent(pid)) {
        out.push_back("ERR ID");
        return out;
    }
    std::map<std::string, Record>::iterator it = store.records.find(pid);
    if (it == store.records.end()) {
        out.push_back("ERR NOENT");
        return out;
    }
    journalPush(journal, pid, "DEL", imageOf(&it->second));
    store.records.erase(it);
    out.push_back("OK DEL " + pid);
    return out;
}

Lines doQuiz(Store &store, Journal &journal, const Lines &args) {
    Lines out;
    if (args.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    const std::string &pid = args[0];
    if (!isIdent(pid)) {
        out.push_back("ERR ID");
        return out;
    }
    int delta = 0;
    if (!parseIntToken(args[1], delta)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (delta < -QUIZ_LIMIT || delta > QUIZ_LIMIT) {
        out.push_back("ERR ARG");
        return out;
    }
    std::map<std::string, Record>::iterator it = store.records.find(pid);
    if (it == store.records.end()) {
        out.push_back("ERR NOENT");
        return out;
    }
    Record &rec = it->second;
    journalPush(journal, pid, "QUIZ", imageOf(&rec));
    store.attempts += 1;
    int next = rec.mastery + delta;
    if (next > MASTERY_MAX) {
        next = MASTERY_MAX;
    }
    if (next < MASTERY_MIN) {
        next = MASTERY_MIN;
    }
    rec.mastery = next;
    out.push_back("OK QUIZ " + pid + " " + std::to_string(next));
    return out;
}
