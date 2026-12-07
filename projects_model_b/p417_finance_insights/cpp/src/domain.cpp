#include "common.hpp"
using namespace std;
using namespace engine;

Status engine::build_account(const string& id, const string& name, Account& out) {
    if (!valid_ident(id) || !valid_label(name)) return Status::BadArg;
    out.account_id = id;
    out.name = name;
    out.income = 0;
    out.expense = 0;
    return Status::Ok;
}

Status engine::build_transaction(const string& id, const string& account,
                                 const string& amount_text, const string& category,
                                 const string& kind_text, Transaction& out) {
    i64 amount = 0;
    string kind = normalize_kind(kind_text);
    if (!valid_ident(id) || !valid_ident(account)) return Status::BadArg;
    if (!parse_integer(amount_text, 1, 1000000000, amount)) return Status::BadAmount;
    if (!valid_label(category)) return Status::BadArg;
    if (kind.empty()) return Status::BadKind;
    out.txn_id = id;
    out.account_id = account;
    out.amount = amount;
    out.category = category;
    for (char& ch : out.category) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    out.kind = kind;
    return Status::Ok;
}
