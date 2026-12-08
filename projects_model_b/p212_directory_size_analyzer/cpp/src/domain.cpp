#include "common.hpp"

using namespace std;

namespace engine {

namespace {

[[noreturn]] void dom_fail(Status code, const string &detail) {
    throw CliError{code, detail};
}

const string &field(const map<string, string> &pairs, const string &key) {
    auto it = pairs.find(key);
    if (it == pairs.end()) {
        dom_fail(Status::ArgRequired, "missing " + key);
    }
    return it->second;
}

}  // namespace

void dom_check(const Entity &entity) {
    bool ok = entity.id.size() >= 1 && entity.id.size() <= 32
              && !entity.path.empty() && entity.path[0] == '/'
              && entity.bytes >= 0 && entity.bytes <= BYTES_MAX
              && entity.files >= 0 && entity.files <= FILES_MAX
              && entity.depth >= 0 && entity.depth <= DEPTH_MAX
              && (entity.status == STATUS_ACTIVE || entity.status == STATUS_ARCHIVED);
    if (!ok) {
        dom_fail(Status::Range, "entity invariant");
    }
}

Entity dom_build(const map<string, string> &pairs) {
    field(pairs, "id");
    field(pairs, "path");
    field(pairs, "bytes");
    field(pairs, "files");
    Entity entity;
    entity.id = lex_id(field(pairs, "id"));
    entity.path = lex_path(field(pairs, "path"));
    auto tier = pairs.find("tier");
    entity.tier = tier == pairs.end() ? string(DEFAULT_TIER) : lex_tier(tier->second);
    entity.bytes = lex_int(field(pairs, "bytes"), "bytes", 0, BYTES_MAX);
    entity.files = lex_int(field(pairs, "files"), "files", 0, FILES_MAX);
    auto depth = pairs.find("depth");
    entity.depth = depth == pairs.end() ? 0 : lex_int(depth->second, "depth", 0, DEPTH_MAX);
    auto status = pairs.find("status");
    entity.status = status == pairs.end() ? string(STATUS_ACTIVE) : lex_status(status->second);
    dom_check(entity);
    return entity;
}

Entity dom_update(const Entity &base, const map<string, string> &pairs) {
    bool touched = false;
    for (const auto &entry : pairs) {
        if (entry.first != "id") {
            touched = true;
        }
    }
    if (!touched) {
        dom_fail(Status::ArgRequired, "nothing to update");
    }
    Entity entity = base;
    auto it = pairs.find("bytes");
    if (it != pairs.end()) {
        entity.bytes = lex_int(it->second, "bytes", 0, BYTES_MAX);
    }
    it = pairs.find("files");
    if (it != pairs.end()) {
        entity.files = lex_int(it->second, "files", 0, FILES_MAX);
    }
    it = pairs.find("depth");
    if (it != pairs.end()) {
        entity.depth = lex_int(it->second, "depth", 0, DEPTH_MAX);
    }
    it = pairs.find("tier");
    if (it != pairs.end()) {
        entity.tier = lex_tier(it->second);
    }
    it = pairs.find("status");
    if (it != pairs.end()) {
        entity.status = lex_status(it->second);
    }
    dom_check(entity);
    return entity;
}

i64 dom_share_bp(i64 bytes, i64 total) {
    if (total <= 0) {
        return 0;
    }
    return (bytes * 10000) / total;
}

bool dom_is_archived(const Entity &entity) {
    return entity.status == STATUS_ARCHIVED;
}

}  // namespace engine
