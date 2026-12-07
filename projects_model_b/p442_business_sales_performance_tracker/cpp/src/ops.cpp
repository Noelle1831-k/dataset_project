#include "common.hpp"
using namespace std;
using namespace engine;

string engine::ops_register(Registry& registry, Journal& journal, const string& id,
                            const string& rep, const string& region, i64 amount) {
    if (reg_exists(registry, id)) return "ERR EXISTS";
    Sale sale;
    if (!dom_build(id, rep, region, amount, sale)) return "ERR ARG";
    jrn_checkpoint(journal, registry);
    reg_store(registry, sale);
    return "OK REGISTER id=" + id + " status=OPEN amount=" + to_string(amount);
}

string engine::ops_update(Registry& registry, Journal& journal, const string& id, i64 amount) {
    Sale* sale = reg_mutable(registry, id);
    if (sale == nullptr) return "ERR NOT_FOUND";
    if (amount < 0 || amount > kAmountMax) return "ERR RANGE";
    jrn_checkpoint(journal, registry);
    sale->amount = amount;
    return "OK UPDATE id=" + id + " amount=" + to_string(amount);
}

string engine::ops_close(Registry& registry, Journal& journal, const string& id) {
    Sale* sale = reg_mutable(registry, id);
    if (sale == nullptr) return "ERR NOT_FOUND";
    if (sale->closed) return "ERR STATE";
    jrn_checkpoint(journal, registry);
    dom_close(*sale);
    return "OK CLOSE id=" + id + " amount=" + to_string(sale->amount);
}

string engine::ops_remove(Registry& registry, Journal& journal, const string& id) {
    if (!reg_exists(registry, id)) return "ERR NOT_FOUND";
    jrn_checkpoint(journal, registry);
    reg_delete(registry, id);
    return "OK REMOVE id=" + id;
}

string engine::ops_goal(Registry& registry, Journal& journal, const string& rep, i64 target) {
    if (!dom_goal_ok(target)) return "ERR ARG";
    jrn_checkpoint(journal, registry);
    reg_target_set(registry, rep, target);
    return "OK GOAL rep=" + rep + " target=" + to_string(target);
}
