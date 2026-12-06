#include "app.hpp"

std::string Document::typeName() const {
    return ::typeName(dtype);
}

std::string Document::status() const {
    return due >= AS_OF_DATE ? "ACTIVE" : "EXPIRED";
}

std::string Document::line() const {
    return "DOC " + id + " " + typeName() + " " + std::to_string(amount) + " " +
           std::to_string(due) + " " + tag + " " + status();
}

int Store::find(const std::string &docId) const {
    for (int index = 0; index < static_cast<int>(docs.size()); index += 1) {
        if (docs[index].id == docId) {
            return index;
        }
    }
    return -1;
}

Document *Store::get(const std::string &docId) {
    int index = find(docId);
    if (index < 0) {
        return nullptr;
    }
    return &docs[index];
}

bool Store::contains(const std::string &docId) const {
    return find(docId) >= 0;
}

void Store::add(const Document &doc) {
    docs.push_back(doc);
}

void Store::removeAt(int index) {
    docs.erase(docs.begin() + index);
}

std::vector<Document> Store::snapshot() const {
    return docs;
}

void Store::restore(const std::vector<Document> &snapshot) {
    docs = snapshot;
}
