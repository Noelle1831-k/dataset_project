#include "app.hpp"

using namespace std;

vector<string> cmdAdd(Store &st, History &hist, const vector<string> &args) {
    if (args.size() != 5) {
        return {"ERR ARGC"};
    }
    const string &wid = args[0];
    const string &medium = args[1];
    const string &culture = args[2];
    if (!isWord(wid, 24)) {
        return {"ERR ID"};
    }
    if (!isMedium(medium)) {
        return {"ERR MEDIUM"};
    }
    if (!isWord(culture, 32)) {
        return {"ERR CULTURE"};
    }
    int year = 0;
    if (!parseInteger(args[3], year) || !validYear(year)) {
        return {"ERR YEAR"};
    }
    int score = 0;
    if (!parseInteger(args[4], score) || !validScore(score)) {
        return {"ERR SCORE"};
    }
    if (st.has(wid)) {
        return {"ERR DUP_ID"};
    }
    Item rec;
    rec.id = wid;
    rec.medium = medium;
    rec.culture = culture;
    rec.year = year;
    rec.score = score;
    st.put(rec);
    hist.record(HistEntry{0, wid, 0, Item{}});
    return {"OK ADD " + wid + " " + to_string(st.size())};
}

vector<string> cmdUpdate(Store &st, History &hist, const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR ARGC"};
    }
    const string &wid = args[0];
    if (!isWord(wid, 24)) {
        return {"ERR ID"};
    }
    int score = 0;
    if (!parseInteger(args[1], score) || !validScore(score)) {
        return {"ERR SCORE"};
    }
    Item *rec = st.get(wid);
    if (rec == nullptr) {
        return {"ERR NO_ID"};
    }
    int old = rec->score;
    rec->score = score;
    hist.record(HistEntry{1, wid, old, Item{}});
    return {"OK UPDATE " + wid + " " + to_string(old) + " " + to_string(score)};
}

vector<string> cmdDelete(Store &st, History &hist, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGC"};
    }
    const string &wid = args[0];
    if (!isWord(wid, 24)) {
        return {"ERR ID"};
    }
    Item *rec = st.get(wid);
    if (rec == nullptr) {
        return {"ERR NO_ID"};
    }
    Item saved = *rec;
    st.remove(wid);
    hist.record(HistEntry{2, wid, saved.score, saved});
    return {"OK DEL " + wid + " " + to_string(saved.score)};
}
