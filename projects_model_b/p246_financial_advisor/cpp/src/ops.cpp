#include "common.hpp"

using namespace std;
using namespace engine;

Result engine::ops_register(Registry &registry, Journal &journal, const FieldMap &fields) {
    Client client;
    const Status status = dom_build(fields, client);
    if (status != Status::Ok) {
        return {status, {}};
    }
    if (reg_find(registry, client.cid) != nullptr) {
        return {Status::Dup, {}};
    }
    jrn_record(journal, reg_snapshot(registry));
    reg_add(registry, client);
    return {Status::Ok, {"OK REGISTER client=" + client.cid + " budget=" +
                             to_string(client.budget) + " risk=" + fields.at("risk")}};
}

Result engine::ops_advise(Registry &registry, Journal &journal, const FieldMap &fields) {
    const auto clientField = fields.find("client");
    const auto productField = fields.find("product");
    const auto amountField = fields.find("amount");
    if (clientField == fields.end() || productField == fields.end() ||
        amountField == fields.end()) {
        return {Status::Syntax, {}};
    }
    string cid;
    Status status = lex_ident(clientField->second, kMaxId, false, cid);
    if (status != Status::Ok) {
        return {status, {}};
    }
    const int product = dom_product_index(productField->second);
    if (product < 0) {
        return {Status::Product, {}};
    }
    i64 amount = 0;
    status = lex_parse_int(amountField->second, 1, kMaxAmount, amount);
    if (status != Status::Ok) {
        return {status, {}};
    }
    Client *client = reg_find(registry, cid);
    if (client == nullptr) {
        return {Status::NotFound, {}};
    }
    if (!dom_compatible(client->risk, product)) {
        return {Status::Policy, {}};
    }
    if (amount > dom_free(*client)) {
        return {Status::Budget, {}};
    }
    jrn_record(journal, reg_snapshot(registry));
    client->alloc[static_cast<size_t>(product)] += amount;
    const i64 total = dom_invested(*client);
    const i64 free = client->budget - total;
    vector<string> lines = {"OK ADVISE client=" + client->cid + " product=" +
                            productField->second + " amount=" + to_string(amount) +
                            " free=" + to_string(free) + " score=" + to_string(dom_score(*client))};
    if (client->budget > 0 && total * 100 / client->budget >= 80) {
        lines.push_back("ALERT CONCENTRATION pct=" + to_string(total * 100 / client->budget));
    }
    return {Status::Ok, lines};
}
