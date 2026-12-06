#include "app.hpp"

using namespace std;

string command_open(Workspace &workspace, History &history, int doc_id, const string &title) {
    if (doc_id <= 0) {
        return "ERR ID";
    }
    if (find_doc(workspace, doc_id) != nullptr) {
        return "ERR EXISTS";
    }
    record(workspace, history, doc_id);
    put_doc(workspace, make_doc(doc_id, title));
    return "OK OPEN " + to_string(doc_id) + " " + title;
}

string command_write(Workspace &workspace, History &history, int doc_id, int pos, const string &text) {
    Doc *doc = find_doc(workspace, doc_id);
    if (doc == nullptr) {
        return "ERR NOENT";
    }
    if (pos > static_cast<int>(doc->lines.size())) {
        return "ERR RANGE";
    }
    record(workspace, history, doc_id);
    const int count = write_line(*doc, pos, text);
    return "OK WRITE " + to_string(doc_id) + " " + to_string(pos) + " " + to_string(count);
}

string command_erase(Workspace &workspace, History &history, int doc_id, int pos) {
    Doc *doc = find_doc(workspace, doc_id);
    if (doc == nullptr) {
        return "ERR NOENT";
    }
    if (pos >= static_cast<int>(doc->lines.size())) {
        return "ERR RANGE";
    }
    record(workspace, history, doc_id);
    const int count = delete_line(*doc, pos);
    return "OK ERASE " + to_string(doc_id) + " " + to_string(pos) + " " + to_string(count);
}

string command_replace(Workspace &workspace, History &history, int doc_id, int start, int end, const string &needle, const string &replacement) {
    Doc *doc = find_doc(workspace, doc_id);
    if (doc == nullptr) {
        return "ERR NOENT";
    }
    if (start > end || end >= static_cast<int>(doc->lines.size())) {
        return "ERR RANGE";
    }
    if (needle.empty()) {
        return "ERR EMPTY";
    }
    record(workspace, history, doc_id);
    int total = 0;
    for (int index = start; index <= end; index += 1) {
        pair<string, int> changed = replace_all(doc->lines[static_cast<size_t>(index)], needle, replacement);
        doc->lines[static_cast<size_t>(index)] = changed.first;
        total += changed.second;
    }
    return "OK REPLACE " + to_string(doc_id) + " " + to_string(total);
}
