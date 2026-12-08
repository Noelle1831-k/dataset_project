#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::dom_valid_token(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char ch : text) {
        unsigned char byte = static_cast<unsigned char>(ch);
        if (!isalnum(byte) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

EntityResult engine::dom_make_entity(const string &ident, const string &name,
                                     const string &kind, int risk, int seq) {
    EntityResult result;
    if (!dom_valid_token(ident, kMaxId)) {
        result.code = "BAD_ID";
        return result;
    }
    if (!dom_valid_token(name, kMaxName)) {
        result.code = "BAD_NAME";
        return result;
    }
    if (kind != "process" && kind != "file" && kind != "log") {
        result.code = "BAD_KIND";
        return result;
    }
    if (risk < 0 || risk > 100) {
        result.code = "BAD_RISK";
        return result;
    }
    result.entity.ident = ident;
    result.entity.name = name;
    result.entity.kind = kind;
    result.entity.risk = risk;
    result.entity.status = "active";
    result.entity.seq = seq;
    return result;
}

Entity engine::dom_clone(const Entity &entity) {
    Entity copy;
    copy.ident = entity.ident;
    copy.name = entity.name;
    copy.kind = entity.kind;
    copy.risk = entity.risk;
    copy.status = entity.status;
    copy.seq = entity.seq;
    return copy;
}

bool engine::dom_is_alert(const Entity &entity) {
    return entity.status == "active" && entity.risk >= kHighRisk;
}
