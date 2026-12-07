#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::exists(const string &id) const { return docs.count(id) != 0; }

const Document *Registry::find(const string &id) const {
  auto it = docs.find(id);
  if (it == docs.end()) {
    return nullptr;
  }
  return &it->second;
}

void Registry::insert(const Document &doc) { docs[doc.id] = doc; }

void Registry::remove(const string &id) { docs.erase(id); }

size_t Registry::size() const { return docs.size(); }

vector<Document> Registry::all() const {
  vector<Document> out;
  out.reserve(docs.size());
  for (const auto &entry : docs) {
    out.push_back(entry.second);
  }
  sort(out.begin(), out.end(),
       [](const Document &left, const Document &right) { return left.id < right.id; });
  return out;
}

i64 Registry::bump() {
  version += 1;
  return version;
}

string Registry::snapshot() const { return encodeSnapshot(version, all()); }

void Registry::restore(i64 nextVersion,
                       const unordered_map<string, Document> &nextDocs) {
  version = nextVersion;
  docs = nextDocs;
}
