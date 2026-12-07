#include "app.hpp"

namespace app {

CodeFile::CodeFile()
    : loc(0), indent(0), depth(0), docs(0), unused(0) {}

CodeFile::CodeFile(const std::string &id, const std::string &language, int lines, int indent_size,
                   int max_depth, int doc_pct, int unused_count)
    : file_id(id), lang(language), loc(lines), indent(indent_size), depth(max_depth),
      docs(doc_pct), unused(unused_count) {}

CodeState CodeFile::snapshot() const {
    CodeState state;
    state.lang = lang;
    state.loc = loc;
    state.indent = indent;
    state.depth = depth;
    state.docs = docs;
    state.unused = unused;
    return state;
}

void CodeFile::restore(const CodeState &state) {
    lang = state.lang;
    loc = state.loc;
    indent = state.indent;
    depth = state.depth;
    docs = state.docs;
    unused = state.unused;
}

CodeFile CodeFile::copy() const {
    return CodeFile(file_id, lang, loc, indent, depth, docs, unused);
}

Store::Store(int cap) : capacity(cap) {}

int Store::count() const {
    return static_cast<int>(records.size());
}

bool Store::contains(const std::string &file_id) const {
    return records.find(file_id) != records.end();
}

CodeFile *Store::get(const std::string &file_id) {
    std::map<std::string, CodeFile>::iterator it = records.find(file_id);
    if (it == records.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Store::add(const CodeFile &record) {
    if (count() >= capacity || contains(record.file_id)) {
        return false;
    }
    records[record.file_id] = record;
    return true;
}

bool Store::remove(const std::string &file_id) {
    std::map<std::string, CodeFile>::iterator it = records.find(file_id);
    if (it == records.end()) {
        return false;
    }
    records.erase(it);
    return true;
}

bool Store::restore(const CodeFile &record) {
    if (!contains(record.file_id) && count() >= capacity) {
        return false;
    }
    records[record.file_id] = record.copy();
    return true;
}

std::vector<std::string> Store::identifiers() const {
    std::vector<std::string> ids;
    for (const auto &entry : records) {
        ids.push_back(entry.first);
    }
    return ids;
}

std::vector<CodeFile> Store::values() const {
    std::vector<CodeFile> rows;
    for (const auto &entry : records) {
        rows.push_back(entry.second);
    }
    return rows;
}

}  // namespace app
