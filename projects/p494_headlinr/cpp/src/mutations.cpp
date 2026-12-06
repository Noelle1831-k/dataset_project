#include "app.hpp"

static string fail(const string &code) {
    return "ERR " + code;
}

string addArticle(Store &st, History &hist, const string &aid, const string &topic,
                  const string &source, int score, int words, int marked) {
    if (storeHas(st, aid)) {
        return fail("DUP");
    }
    Article art;
    art.aid = aid;
    art.topic = topic;
    art.source = source;
    art.score = score;
    art.words = words;
    art.bookmarked = marked;
    storeInsert(st, art);
    Record rec;
    rec.kind = "ADD";
    rec.aid = aid;
    historyPush(hist, rec);
    return "OK ADDED " + aid;
}

string updateArticle(Store &st, History &hist, const string &aid, int score, int words) {
    Article *art = storeGet(st, aid);
    if (art == NULL) {
        return fail("NOENT");
    }
    Record rec;
    rec.kind = "UPDATE";
    rec.aid = aid;
    rec.num1 = art->score;
    rec.num2 = art->words;
    historyPush(hist, rec);
    art->score = score;
    art->words = words;
    return "OK UPDATE " + aid + " " + to_string(relevance(st, *art));
}

string deleteArticle(Store &st, History &hist, const string &aid) {
    Article out;
    if (!storeRemove(st, aid, out)) {
        return fail("NOENT");
    }
    Record rec;
    rec.kind = "DEL";
    rec.aid = aid;
    rec.art = out;
    historyPush(hist, rec);
    return "OK DEL " + aid;
}

string setBookmark(Store &st, History &hist, const string &aid, int flag) {
    Article *art = storeGet(st, aid);
    if (art == NULL) {
        return fail("NOENT");
    }
    int old = art->bookmarked;
    if (old != flag) {
        Record rec;
        rec.kind = "BOOK";
        rec.aid = aid;
        rec.num1 = old;
        historyPush(hist, rec);
        art->bookmarked = flag;
        if (flag) {
            st.bookmarkCount += 1;
        } else {
            st.bookmarkCount -= 1;
        }
    }
    return "OK BOOK " + aid + " " + to_string(art->bookmarked);
}

string setPreference(Store &st, History &hist, const string &kind, const string &key, int weight) {
    int old = 0;
    bool had = false;
    if (kind == "T") {
        had = storeSetTopicWeight(st, key, weight, old);
    } else {
        had = storeSetSourceWeight(st, key, weight, old);
    }
    Record rec;
    rec.kind = "PREF";
    rec.key = key;
    rec.num2 = (kind == "T") ? 1 : 2;
    rec.hasOld = had;
    rec.oldVal = old;
    historyPush(hist, rec);
    return "OK PREF " + key + " " + to_string(weight);
}

string dropPreference(Store &st, History &hist, const string &kind, const string &key) {
    int old = 0;
    bool dropped = false;
    if (kind == "T") {
        dropped = storeDropTopicWeight(st, key, old);
    } else {
        dropped = storeDropSourceWeight(st, key, old);
    }
    if (!dropped) {
        return fail("NOENT");
    }
    Record rec;
    rec.kind = "DROP";
    rec.key = key;
    rec.num2 = (kind == "T") ? 1 : 2;
    rec.hasOld = true;
    rec.oldVal = old;
    historyPush(hist, rec);
    return "OK DROP " + key;
}

bool replayRecord(Store &st, const Record &rec) {
    if (rec.kind == "ADD") {
        Article out;
        storeRemove(st, rec.aid, out);
        return true;
    }
    if (rec.kind == "DEL") {
        storeInsert(st, rec.art);
        return true;
    }
    if (rec.kind == "UPDATE") {
        Article *art = storeGet(st, rec.aid);
        if (art == NULL) {
            return false;
        }
        art->score = rec.num1;
        art->words = rec.num2;
        return true;
    }
    if (rec.kind == "BOOK") {
        Article *art = storeGet(st, rec.aid);
        if (art == NULL) {
            return false;
        }
        if (art->bookmarked != rec.num1) {
            art->bookmarked = rec.num1;
            if (rec.num1) {
                st.bookmarkCount += 1;
            } else {
                st.bookmarkCount -= 1;
            }
        }
        return true;
    }
    if (rec.kind == "PREF") {
        if (rec.num2 == 1) {
            if (!rec.hasOld) {
                int dropped = 0;
                storeDropTopicWeight(st, rec.key, dropped);
            } else {
                int old = 0;
                storeSetTopicWeight(st, rec.key, rec.oldVal, old);
            }
        } else if (!rec.hasOld) {
            int dropped = 0;
            storeDropSourceWeight(st, rec.key, dropped);
        } else {
            int old = 0;
            storeSetSourceWeight(st, rec.key, rec.oldVal, old);
        }
        return true;
    }
    if (rec.kind == "DROP") {
        int old = 0;
        if (rec.num2 == 1) {
            storeSetTopicWeight(st, rec.key, rec.oldVal, old);
        } else {
            storeSetSourceWeight(st, rec.key, rec.oldVal, old);
        }
        return true;
    }
    return false;
}

string undoSteps(Store &st, History &hist, int count) {
    if (!historyCanUndo(hist)) {
        return fail("EMPTY");
    }
    vector<Record> taken = historyTake(hist, count);
    int applied = 0;
    for (size_t i = 0; i < taken.size(); i += 1) {
        if (replayRecord(st, taken[i])) {
            applied += 1;
        }
    }
    return "OK UNDO " + to_string(applied);
}
