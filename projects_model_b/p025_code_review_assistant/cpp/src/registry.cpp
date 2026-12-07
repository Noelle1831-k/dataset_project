#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

void reg_add_file(Registry &registry, const FileRec &record) {
    if (registry.files.count(record.id)) throw EngineError("DUP");
    registry.files.emplace(record.id, record);
}

void reg_add_issue(Registry &registry, const IssueRec &record) {
    if (registry.issues.count(record.id)) throw EngineError("DUP");
    registry.issues.emplace(record.id, record);
}

const FileRec &reg_file(const Registry &registry, const string &id) {
    auto it = registry.files.find(id);
    if (it == registry.files.end()) throw EngineError("NOTFOUND");
    return it->second;
}

const IssueRec &reg_issue(const Registry &registry, const string &id) {
    auto it = registry.issues.find(id);
    if (it == registry.issues.end()) throw EngineError("NOTFOUND");
    return it->second;
}

IssueRec &reg_issue(Registry &registry, const string &id) {
    auto it = registry.issues.find(id);
    if (it == registry.issues.end()) throw EngineError("NOTFOUND");
    return it->second;
}

void reg_drop_issue(Registry &registry, const string &id) {
    if (!registry.issues.count(id)) throw EngineError("NOTFOUND");
    registry.issues.erase(id);
}

Registry reg_clone(const Registry &registry) {
    Registry copy = registry;
    return copy;
}
} // namespace engine
