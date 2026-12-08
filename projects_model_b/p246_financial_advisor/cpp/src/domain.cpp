#include "common.hpp"

using namespace std;
using namespace engine;

const array<Product, 4> engine::kProducts = {
    Product{"bond", 0, 300},
    Product{"cash", 0, 100},
    Product{"equity", 2, 700},
    Product{"fund", 1, 450},
};

Status engine::dom_build(const FieldMap &fields, Client &client) {
    Client created;
    const auto cid = fields.find("client");
    const auto name = fields.find("name");
    const auto budget = fields.find("budget");
    const auto risk = fields.find("risk");
    if (cid == fields.end() || name == fields.end() || budget == fields.end() ||
        risk == fields.end()) {
        return Status::Syntax;
    }
    Status status = lex_ident(cid->second, kMaxId, false, created.cid);
    if (status != Status::Ok) {
        return status;
    }
    status = lex_ident(name->second, kMaxName, true, created.name);
    if (status != Status::Ok) {
        return status;
    }
    status = lex_parse_int(budget->second, 0, kMaxBudget, created.budget);
    if (status != Status::Ok) {
        return status;
    }
    created.risk = dom_risk_index(risk->second);
    if (created.risk < 0) {
        return Status::BadArg;
    }
    client = created;
    return Status::Ok;
}

i64 engine::dom_invested(const Client &client) {
    i64 total = 0;
    for (int index = 0; index < 4; ++index) {
        total += client.alloc[static_cast<size_t>(index)];
    }
    return total;
}

i64 engine::dom_free(const Client &client) {
    return client.budget - dom_invested(client);
}

i64 engine::dom_gain(const Client &client) {
    i64 total = 0;
    for (int index = 0; index < 4; ++index) {
        total += client.alloc[static_cast<size_t>(index)] * kProducts[static_cast<size_t>(index)].bps / 10000;
    }
    return total;
}

i64 engine::dom_score(const Client &client) {
    return client.budget + dom_gain(client);
}

int engine::dom_risk_index(const string &name) {
    if (name == "low") {
        return 0;
    }
    if (name == "mid") {
        return 1;
    }
    if (name == "high") {
        return 2;
    }
    return -1;
}

int engine::dom_product_index(const string &name) {
    for (int index = 0; index < 4; ++index) {
        if (name == kProducts[static_cast<size_t>(index)].code) {
            return index;
        }
    }
    return -1;
}

bool engine::dom_compatible(int clientRisk, int productIndex) {
    return kProducts[static_cast<size_t>(productIndex)].risk <= clientRisk;
}
