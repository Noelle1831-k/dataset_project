#include "common.hpp"
using namespace std;
using namespace engine;

static string status_code(Status status) {
    if (status == Status::BadAmount) return "BAD_AMOUNT";
    if (status == Status::BadKind) return "BAD_KIND";
    return "BAD_ARG";
}

vector<string> OperationEngine::account(const vector<string>& args) {
    if (!command_arity("ACCOUNT", args.size())) return {"ERR SYNTAX"};
    Account built;
    Status status = build_account(args[0], args[1], built);
    if (status != Status::Ok) return {"ERR " + status_code(status)};
    if (!registry_.add_account(built)) return {"ERR ACCOUNT_DUP"};
    journal_.record_account(built.account_id);
    return {"OK ACCOUNT " + built.account_id + " " + built.name};
}

vector<string> OperationEngine::record(const vector<string>& args) {
    if (!command_arity("RECORD", args.size())) return {"ERR SYNTAX"};
    Transaction txn;
    Status status = build_transaction(args[0], args[1], args[2], args[3], args[4], txn);
    if (status != Status::Ok) return {"ERR " + status_code(status)};
    Account* owner = registry_.account(txn.account_id);
    if (owner == nullptr) return {"ERR ACCOUNT_NOT_FOUND"};
    if (!registry_.add_transaction(txn)) return {"ERR TXN_DUP"};
    journal_.record_record(txn.txn_id);
    return {"OK RECORD " + txn.txn_id + " " + to_string(txn.delta()) + " " + to_string(owner->net())};
}

vector<string> OperationEngine::update(const vector<string>& args) {
    if (!command_arity("UPDATE", args.size())) return {"ERR SYNTAX"};
    i64 amount = 0;
    if (!parse_integer(args[1], 1, 1000000000, amount)) return {"ERR BAD_AMOUNT"};
    if (!valid_label(args[2])) return {"ERR BAD_ARG"};
    Transaction* txn = registry_.transaction(args[0]);
    if (txn == nullptr) return {"ERR TXN_NOT_FOUND"};
    journal_.record_update(txn->txn_id, txn->amount, txn->category);
    registry_.revise_transaction(txn->txn_id, amount, args[2]);
    Account* owner = registry_.account(txn->account_id);
    return {"OK UPDATE " + txn->txn_id + " " + to_string(txn->delta()) + " " + to_string(owner->net())};
}

vector<string> OperationEngine::remove(const vector<string>& args) {
    if (!command_arity("REMOVE", args.size())) return {"ERR SYNTAX"};
    Transaction* txn = registry_.transaction(args[0]);
    if (txn == nullptr) return {"ERR TXN_NOT_FOUND"};
    Transaction saved = *txn;
    journal_.record_remove(saved);
    Transaction removed;
    registry_.remove_transaction(saved.txn_id, removed);
    Account* owner = registry_.account(saved.account_id);
    return {"OK REMOVE " + saved.txn_id + " " + to_string(owner->net())};
}

vector<string> OperationEngine::rollback(const vector<string>& args) {
    if (!command_arity("ROLLBACK", args.size())) return {"ERR SYNTAX"};
    i64 steps = 0;
    if (!parse_integer(args[0], 1, 1000000000, steps)) return {"ERR BAD_ARG"};
    if (journal_.depth() == 0) return {"ERR EMPTY_JOURNAL"};
    if (steps > journal_.depth()) return {"ERR BAD_ARG"};
    int remaining = journal_.rollback(registry_, static_cast<int>(steps));
    return {"OK ROLLBACK " + to_string(steps) + " " + to_string(remaining)};
}

vector<string> OperationEngine::filter(const vector<string>& args) {
    if (!command_arity("FILTER", args.size())) return {"ERR SYNTAX"};
    Account* owner = registry_.account(args[0]);
    if (owner == nullptr) return {"ERR ACCOUNT_NOT_FOUND"};
    string kind = args[1];
    for (char& ch : kind) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (kind != "all") {
        kind = normalize_kind(kind);
        if (kind.empty()) return {"ERR BAD_KIND"};
    }
    i64 low = 0;
    i64 high = 0;
    if (!parse_integer(args[2], 0, 1000000000, low) ||
        !parse_integer(args[3], 0, 1000000000, high) || low > high) {
        return {"ERR BAD_RANGE"};
    }
    auto rows = filter_transactions(registry_.txns_for(owner->account_id), kind, low, high);
    return render_filter(rows);
}

vector<string> OperationEngine::report(const vector<string>& args) {
    string mode = args.size() == 2 ? args[0] : "";
    for (char& ch : mode) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (args.size() == 2 && mode == "top") {
        i64 limit = 0;
        if (!parse_integer(args[1], 1, 20, limit)) return {"ERR BAD_ARG"};
        auto leaders = rank_accounts(registry_.all_accounts(), static_cast<size_t>(limit));
        return render_rankings(leaders);
    }
    if (args.size() != 1) return {"ERR SYNTAX"};
    Account* owner = registry_.account(args[0]);
    if (owner == nullptr) return {"ERR ACCOUNT_NOT_FOUND"};
    return {render_report(*owner, registry_.txns_for(owner->account_id))};
}
