#include "app.hpp"

#include <iostream>
#include <utility>

using namespace std;

static bool parse_id(const string &token, int &value) {
    if (!parse_uint(token, value)) {
        return false;
    }
    return value > 0;
}

string dispatch(Workspace &workspace, History &history, const string &line) {
    vector<string> head;
    string rest;
    if (!split_head(line, 1, head, rest)) {
        return "ERR CMD";
    }
    const string command = head[0];
    if (command == "OPEN") {
        vector<string> fields;
        if (!fixed_fields(line, 3, fields)) {
            return "ERR ARG";
        }
        int doc_id = 0;
        if (!parse_id(fields[1], doc_id)) {
            return "ERR ID";
        }
        return command_open(workspace, history, doc_id, fields[2]);
    }
    if (command == "WRITE") {
        vector<string> fields;
        string text;
        if (!split_head(line, 3, fields, text)) {
            return "ERR ARG";
        }
        int doc_id = 0;
        int pos = 0;
        if (!parse_id(fields[1], doc_id)) {
            return "ERR ID";
        }
        if (!parse_uint(fields[2], pos)) {
            return "ERR ARG";
        }
        return command_write(workspace, history, doc_id, pos, text);
    }
    if (command == "ERASE") {
        vector<string> fields;
        if (!fixed_fields(line, 3, fields)) {
            return "ERR ARG";
        }
        int doc_id = 0;
        int pos = 0;
        if (!parse_id(fields[1], doc_id)) {
            return "ERR ID";
        }
        if (!parse_uint(fields[2], pos)) {
            return "ERR ARG";
        }
        return command_erase(workspace, history, doc_id, pos);
    }
    if (command == "REPLACE") {
        vector<string> fields;
        if (!fixed_fields(line, 6, fields)) {
            return "ERR ARG";
        }
        int doc_id = 0;
        int start = 0;
        int end = 0;
        if (!parse_id(fields[1], doc_id)) {
            return "ERR ID";
        }
        if (!parse_uint(fields[2], start) || !parse_uint(fields[3], end)) {
            return "ERR ARG";
        }
        return command_replace(workspace, history, doc_id, start, end, fields[4], fields[5]);
    }
    if (command == "SEARCH") {
        vector<string> fields;
        if (!fixed_fields(line, 3, fields)) {
            return "ERR ARG";
        }
        int doc_id = 0;
        if (!parse_id(fields[1], doc_id)) {
            return "ERR ID";
        }
        const Doc *doc = find_doc(workspace, doc_id);
        if (doc == nullptr) {
            return "ERR NOENT";
        }
        if (fields[2].empty()) {
            return "ERR EMPTY";
        }
        const SearchResult found = search_doc(*doc, fields[2]);
        return "OK SEARCH " + to_string(doc_id) + " " + to_string(found.total) + " " + to_string(found.line) + " " + to_string(found.col);
    }
    if (command == "STATS") {
        vector<string> fields;
        if (!fixed_fields(line, 2, fields)) {
            return "ERR ARG";
        }
        int doc_id = 0;
        if (!parse_id(fields[1], doc_id)) {
            return "ERR ID";
        }
        const Doc *doc = find_doc(workspace, doc_id);
        if (doc == nullptr) {
            return "ERR NOENT";
        }
        return format_stats(*doc);
    }
    if (command == "RANK") {
        vector<string> fields;
        if (!fixed_fields(line, 2, fields)) {
            return "ERR ARG";
        }
        int limit = 0;
        if (!parse_uint(fields[1], limit) || limit <= 0) {
            return "ERR RANK";
        }
        vector<RankRow> rows;
        rank_docs(workspace, limit, rows);
        string output = "OK RANK " + to_string(rows.size());
        for (const RankRow &row : rows) {
            output += "\n" + to_string(row.doc_id) + " " + to_string(row.score) + " " + row.title;
        }
        return output;
    }
    if (command == "UNDO") {
        vector<string> fields;
        if (!fixed_fields(line, 2, fields)) {
            return "ERR ARG";
        }
        int steps = 0;
        if (!parse_uint(fields[1], steps) || steps <= 0) {
            return "ERR ARG";
        }
        if (history_depth(history) == 0) {
            return "ERR UNDO";
        }
        return "OK UNDO " + to_string(undo(workspace, history, steps));
    }
    return "ERR CMD";
}

int run_engine() {
    Workspace workspace;
    History history;
    string raw;
    while (getline(cin, raw)) {
        const string line = strip_eol(raw);
        if (line_blank(line)) {
            continue;
        }
        vector<string> head;
        string rest;
        split_head(line, 1, head, rest);
        if (!head.empty() && head[0] == "QUIT") {
            vector<string> fields;
            if (!fixed_fields(line, 1, fields)) {
                cout << "ERR ARG\n";
                continue;
            }
            break;
        }
        cout << dispatch(workspace, history, line) << "\n";
    }
    return 0;
}

int main() {
    return run_engine();
}
