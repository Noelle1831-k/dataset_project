#include "app.hpp"

using namespace std;

Doc make_doc(int doc_id, const string &title) {
    Doc doc;
    doc.doc_id = doc_id;
    doc.title = title;
    return doc;
}

Doc *find_doc(Workspace &workspace, int doc_id) {
    for (Doc &doc : workspace.docs) {
        if (doc.doc_id == doc_id) {
            return &doc;
        }
    }
    return nullptr;
}

const Doc *find_doc(const Workspace &workspace, int doc_id) {
    for (const Doc &doc : workspace.docs) {
        if (doc.doc_id == doc_id) {
            return &doc;
        }
    }
    return nullptr;
}

void put_doc(Workspace &workspace, const Doc &doc) {
    Doc *current = find_doc(workspace, doc.doc_id);
    if (current != nullptr) {
        *current = doc;
    } else {
        workspace.docs.push_back(doc);
    }
}

bool remove_doc(Workspace &workspace, int doc_id) {
    for (size_t index = 0; index < workspace.docs.size(); index += 1) {
        if (workspace.docs[index].doc_id == doc_id) {
            workspace.docs.erase(workspace.docs.begin() + static_cast<int>(index));
            return true;
        }
    }
    return false;
}

Doc clone_doc(const Doc &doc) {
    Doc copy = doc;
    copy.lines = doc.lines;
    return copy;
}

int write_line(Doc &doc, int pos, const string &text) {
    if (pos < static_cast<int>(doc.lines.size())) {
        doc.lines[static_cast<size_t>(pos)] = text;
    } else {
        doc.lines.push_back(text);
    }
    return static_cast<int>(doc.lines.size());
}

int delete_line(Doc &doc, int pos) {
    doc.lines.erase(doc.lines.begin() + pos);
    return static_cast<int>(doc.lines.size());
}

vector<int> doc_ids(const Workspace &workspace) {
    vector<int> ids;
    for (const Doc &doc : workspace.docs) {
        ids.push_back(doc.doc_id);
    }
    return ids;
}
