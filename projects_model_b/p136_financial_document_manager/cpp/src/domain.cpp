#include "common.hpp"

namespace engine {
using namespace std;

optional<Document> dom_build(const string &id, const string &category,
                             i64 amount, i64 retention, i64 security) {
    if (id.empty() || category.empty() || amount < 0 || retention < 0 ||
        security < 1 || security > kMaxSecurity) {
        return nullopt;
    }
    Document doc;
    doc.doc_id = id;
    doc.category = category;
    doc.amount = amount;
    doc.retention = retention;
    doc.security = security;
    doc.version = 1;
    return doc;
}

optional<Document> dom_revise(const Document &doc, i64 amount,
                              i64 retention, i64 security) {
    if (amount < 0 || retention < 0 || security < 1 || security > kMaxSecurity) {
        return nullopt;
    }
    Document revised = doc;
    revised.amount = amount;
    revised.retention = retention;
    revised.security = security;
    revised.version = doc.version + 1;
    return revised;
}

DocState dom_state(const Document &doc, i64 day) {
    if (doc.retention < day) {
        return DocState::Expired;
    }
    if (doc.retention == day) {
        return DocState::Due;
    }
    return DocState::Active;
}

Document dom_clone(const Document &doc) {
    return doc;
}
}
