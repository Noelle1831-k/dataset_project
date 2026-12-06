#include "app.hpp"

using namespace std;

static int count_words(const string &text) {
    int words = 0;
    bool inside = false;
    for (char ch : text) {
        if (ch == ' ' || ch == '\t') {
            inside = false;
        } else if (!inside) {
            inside = true;
            words += 1;
        }
    }
    return words;
}

void score_parts(const Doc &doc, int &chars, int &words, int &indent, int &empty) {
    chars = 0;
    words = 0;
    indent = 0;
    empty = 0;
    for (const string &line : doc.lines) {
        chars += static_cast<int>(line.size());
        words += count_words(line);
        if (line.empty()) {
            empty += 1;
        } else if (line[0] == ' ' || line[0] == '\t') {
            indent += 1;
        }
    }
}

int score_doc(const Doc &doc) {
    int chars = 0;
    int words = 0;
    int indent = 0;
    int empty = 0;
    score_parts(doc, chars, words, indent, empty);
    const int lines = static_cast<int>(doc.lines.size());
    return 5 * chars + 20 * lines + 7 * words + 3 * indent + 11 * empty;
}

int rank_docs(const Workspace &workspace, int limit, vector<RankRow> &rows) {
    rows.clear();
    for (int doc_id : doc_ids(workspace)) {
        const Doc *doc = find_doc(workspace, doc_id);
        RankRow row;
        row.score = score_doc(*doc);
        row.doc_id = doc_id;
        row.title = doc->title;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.doc_id < right.doc_id;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return static_cast<int>(rows.size());
}
