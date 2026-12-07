#include "app.hpp"

using namespace std;

namespace cse {

Entry make_entry(const string &fid, const string &lang, const string &kind,
                 int loc, int blank, int comment, int cplx) {
    Entry entry;
    entry.id = fid;
    entry.lang = lang;
    entry.kind = kind;
    entry.loc = loc;
    entry.blank = blank;
    entry.comment = comment;
    entry.cplx = cplx;
    return entry;
}

int code_lines(const Entry &entry) {
    return entry.loc - entry.blank - entry.comment;
}

bool valid_entry(const Entry &entry) {
    if (entry.id.empty()) {
        return false;
    }
    if (entry.loc < 1 || entry.blank < 0 || entry.comment < 0) {
        return false;
    }
    if (entry.blank + entry.comment > entry.loc) {
        return false;
    }
    if (entry.cplx < 0) {
        return false;
    }
    return true;
}

int Store::size() const {
    return static_cast<int>(files.size());
}

bool Store::has(const string &fid) const {
    return files.find(fid) != files.end();
}

bool Store::get(const string &fid, Entry &out) const {
    map<string, Entry>::const_iterator it = files.find(fid);
    if (it == files.end()) {
        return false;
    }
    out = it->second;
    return true;
}

bool Store::put(const Entry &entry) {
    if (!has(entry.id) && size() >= MAX_FILES) {
        return false;
    }
    files[entry.id] = entry;
    revision += 1;
    return true;
}

bool Store::remove(const string &fid) {
    map<string, Entry>::iterator it = files.find(fid);
    if (it == files.end()) {
        return false;
    }
    files.erase(it);
    revision += 1;
    return true;
}

vector<Entry> Store::all_entries() const {
    vector<Entry> result;
    for (const auto &pair : files) {
        result.push_back(pair.second);
    }
    return result;
}

Snapshot Store::snapshot() const {
    return files;
}

void Store::restore(const Snapshot &snap) {
    files = snap;
    revision += 1;
}

}  // namespace cse
