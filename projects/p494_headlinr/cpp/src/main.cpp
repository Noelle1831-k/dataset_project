#include "app.hpp"

static bool allDigits(const string &tok) {
    if (tok.empty()) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    return true;
}

static vector<string> doAdd(Engine &eng, const vector<string> &tokens) {
    vector<string> out;
    int n = static_cast<int>(tokens.size());
    if (n < 6 || n > 7) {
        out.push_back("ERR ARG");
        return out;
    }
    const string &aid = tokens[1];
    const string &topic = tokens[2];
    const string &source = tokens[3];
    if (!isIdent(aid) || !isIdent(topic) || !isIdent(source)) {
        out.push_back("ERR ARG");
        return out;
    }
    int score = 0;
    int words = 0;
    if (!parseUint(tokens[4], 0, MAX_SCORE, score)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!parseUint(tokens[5], 1, MAX_WORDS, words)) {
        out.push_back("ERR ARG");
        return out;
    }
    int mark = 0;
    if (n == 7) {
        if (parseUpper(tokens[6]) == "B") {
            mark = 1;
        } else {
            mark = parseFlag(tokens[6]);
        }
        if (mark < 0) {
            out.push_back("ERR ARG");
            return out;
        }
    }
    out.push_back(addArticle(eng.store, eng.hist, aid, topic, source, score, words, mark));
    return out;
}

static vector<string> doPref(Engine &eng, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 4) {
        out.push_back("ERR ARG");
        return out;
    }
    string kind = parseUpper(tokens[1]);
    if (kind != "T" && kind != "S") {
        out.push_back("ERR ARG");
        return out;
    }
    if (!isIdent(tokens[2])) {
        out.push_back("ERR ARG");
        return out;
    }
    int weight = 0;
    if (!parseUint(tokens[3], 1, MAX_WEIGHT, weight)) {
        out.push_back("ERR ARG");
        return out;
    }
    out.push_back(setPreference(eng.store, eng.hist, kind, tokens[2], weight));
    return out;
}

static vector<string> doDrop(Engine &eng, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 3) {
        out.push_back("ERR ARG");
        return out;
    }
    string kind = parseUpper(tokens[1]);
    if (kind != "T" && kind != "S") {
        out.push_back("ERR ARG");
        return out;
    }
    if (!isIdent(tokens[2])) {
        out.push_back("ERR ARG");
        return out;
    }
    out.push_back(dropPreference(eng.store, eng.hist, kind, tokens[2]));
    return out;
}

static vector<string> doUpdate(Engine &eng, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 4) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!isIdent(tokens[1])) {
        out.push_back("ERR ARG");
        return out;
    }
    int score = 0;
    int words = 0;
    if (!parseUint(tokens[2], 0, MAX_SCORE, score)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!parseUint(tokens[3], 1, MAX_WORDS, words)) {
        out.push_back("ERR ARG");
        return out;
    }
    out.push_back(updateArticle(eng.store, eng.hist, tokens[1], score, words));
    return out;
}

static vector<string> doDel(Engine &eng, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 2 || !isIdent(tokens[1])) {
        out.push_back("ERR ARG");
        return out;
    }
    out.push_back(deleteArticle(eng.store, eng.hist, tokens[1]));
    return out;
}

static vector<string> doUndo(Engine &eng, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() < 1 || tokens.size() > 2) {
        out.push_back("ERR ARG");
        return out;
    }
    int steps = 1;
    if (tokens.size() == 2) {
        if (!parseUint(tokens[1], 1, MAX_WORDS, steps)) {
            out.push_back("ERR ARG");
            return out;
        }
    }
    if (!historyCanUndo(eng.hist)) {
        out.push_back("ERR EMPTY");
        return out;
    }
    out.push_back(undoSteps(eng.store, eng.hist, steps));
    return out;
}

static vector<string> doTop(Engine &eng, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 2) {
        out.push_back("ERR ARG");
        return out;
    }
    const string &raw = tokens[1];
    if (!allDigits(raw)) {
        out.push_back("ERR ARG");
        return out;
    }
    int k = 0;
    if (!parseUint(raw, 0, 1000000000, k)) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (k < 1 || k > 100) {
        out.push_back("ERR RANGE");
        return out;
    }
    vector<Article> picked = topK(eng.store, k);
    out.push_back("OK TOP " + to_string(k));
    int place = 1;
    for (size_t i = 0; i < picked.size(); i += 1) {
        out.push_back(to_string(place) + " " + picked[i].aid + " " +
                      to_string(relevance(eng.store, picked[i])));
        place += 1;
    }
    out.push_back("END");
    return out;
}

static vector<string> doList(Engine &eng, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() < 1 || tokens.size() > 3) {
        out.push_back("ERR ARG");
        return out;
    }
    string topic;
    string source;
    const string *topicPtr = NULL;
    const string *sourcePtr = NULL;
    if (tokens.size() >= 2 && tokens[1] != "*") {
        if (!isIdent(tokens[1])) {
            out.push_back("ERR ARG");
            return out;
        }
        topic = tokens[1];
        topicPtr = &topic;
    }
    if (tokens.size() == 3 && tokens[2] != "*") {
        if (!isIdent(tokens[2])) {
            out.push_back("ERR ARG");
            return out;
        }
        source = tokens[2];
        sourcePtr = &source;
    }
    vector<Row> rows = listRows(eng.store, topicPtr, sourcePtr);
    out.push_back("OK LIST " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(rows[i].id + " " + to_string(rows[i].rel));
    }
    out.push_back("END");
    return out;
}

static vector<string> doGet(Engine &eng, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 2 || !isIdent(tokens[1])) {
        out.push_back("ERR ARG");
        return out;
    }
    Article *art = findById(eng.store, tokens[1]);
    if (art == NULL) {
        out.push_back("ERR NOENT");
        return out;
    }
    out.push_back("OK GET " + art->aid);
    vector<string> detail = detailLines(eng.store, *art);
    for (size_t i = 0; i < detail.size(); i += 1) {
        out.push_back(detail[i]);
    }
    out.push_back("END");
    return out;
}

static vector<string> doBook(Engine &eng, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 3 || !isIdent(tokens[1])) {
        out.push_back("ERR ARG");
        return out;
    }
    int flag = parseFlag(tokens[2]);
    if (flag < 0) {
        out.push_back("ERR ARG");
        return out;
    }
    out.push_back(setBookmark(eng.store, eng.hist, tokens[1], flag));
    return out;
}

static vector<string> doStats(Engine &eng, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 1) {
        out.push_back("ERR ARG");
        return out;
    }
    out.push_back("OK STATS");
    vector<string> rows = formatStats(eng.store);
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(rows[i]);
    }
    out.push_back("END");
    return out;
}

static vector<string> dispatch(Engine &eng, const vector<string> &tokens) {
    if (tokens.empty()) {
        return vector<string>();
    }
    string cmd = parseUpper(tokens[0]);
    if (cmd == "ADD") {
        return doAdd(eng, tokens);
    }
    if (cmd == "PREF") {
        return doPref(eng, tokens);
    }
    if (cmd == "DROP") {
        return doDrop(eng, tokens);
    }
    if (cmd == "UPDATE") {
        return doUpdate(eng, tokens);
    }
    if (cmd == "DEL") {
        return doDel(eng, tokens);
    }
    if (cmd == "UNDO") {
        return doUndo(eng, tokens);
    }
    if (cmd == "TOP") {
        return doTop(eng, tokens);
    }
    if (cmd == "LIST") {
        return doList(eng, tokens);
    }
    if (cmd == "GET") {
        return doGet(eng, tokens);
    }
    if (cmd == "BOOK") {
        return doBook(eng, tokens);
    }
    if (cmd == "STATS") {
        return doStats(eng, tokens);
    }
    vector<string> out;
    out.push_back("ERR CMD");
    return out;
}

int main(void) {
    Engine eng;
    storeInit(eng.store);
    historyClear(eng.hist);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        string head = parseUpper(tokens[0]);
        if (head == "QUIT" || head == "EOF") {
            break;
        }
        vector<string> rows = dispatch(eng, tokens);
        for (size_t i = 0; i < rows.size(); i += 1) {
            cout << rows[i] << "\n";
        }
    }
    return 0;
}
