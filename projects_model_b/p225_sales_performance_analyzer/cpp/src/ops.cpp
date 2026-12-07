#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kRegisterFields = {"id", "rep", "region", "amount", "units"};
const vector<string> kIdFields = {"id"};

}  // namespace

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::commit(const string &kind, const string &target,
                                               const Snapshot &snapshot, const string &line) {
    journal_.record(kind, target, snapshot);
    return vector<string>{line};
}

vector<string> OperationEngine::register_deal(const Fields &fields) {
    lex_require(fields, kRegisterFields);
    Deal deal = dom_build(fields);
    Snapshot saved = registry_.snapshot();
    registry_.add(deal);
    return commit("REGISTER", deal.id, saved, "OK REGISTER " + deal.id);
}

vector<string> OperationEngine::close_deal(const Fields &fields) {
    lex_require(fields, kIdFields);
    string deal_id = lex_name(fields.at("id"), "id");
    Deal &deal = registry_.get(deal_id);
    dom_assert_status(deal, "OPEN");
    Snapshot saved = registry_.snapshot();
    deal.status = "CLOSED";
    registry_.credit(deal);
    return commit("CLOSE", deal_id, saved, "OK CLOSE " + deal_id);
}

vector<string> OperationEngine::refund_deal(const Fields &fields) {
    lex_require(fields, kIdFields);
    string deal_id = lex_name(fields.at("id"), "id");
    Deal &deal = registry_.get(deal_id);
    dom_assert_status(deal, "CLOSED");
    Snapshot saved = registry_.snapshot();
    deal.status = "REFUNDED";
    registry_.debit(deal);
    return commit("REFUND", deal_id, saved, "OK REFUND " + deal_id);
}

vector<string> OperationEngine::inspect_deal(const Fields &fields) {
    lex_require(fields, kIdFields);
    string deal_id = lex_name(fields.at("id"), "id");
    Deal *deal = registry_.find(deal_id);
    if (deal == nullptr) {
        throw Err("ERR NOT_FOUND");
    }
    return vector<string>{met_deal(*deal)};
}

vector<string> OperationEngine::rollback_deals(const Fields &fields) {
    int steps = journal_.parse_depth(fields);
    RollResult result = journal_.rollback(steps);
    registry_.restore(result.snapshot);
    return vector<string>{"OK ROLLBACK undone=" + to_string(result.undone) +
                          " seq=" + to_string(result.seq)};
}

std::vector<std::string> engine::ops_register(OperationEngine &engine, const Fields &fields) {
    return engine.register_deal(fields);
}

Registry &OperationEngine::registry() {
    return registry_;
}
