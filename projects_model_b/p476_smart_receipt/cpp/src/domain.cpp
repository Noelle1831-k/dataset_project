#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Status requireFields(const Fields &fields, const vector<string> &required,
                     const vector<string> &allowed) {
    for (const string &key : required) {
        if (fields.count(key) == 0) {
            return Status::BadArg;
        }
    }
    for (const auto &entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

}  // namespace

Status engine::domBuild(const Fields &fields, Receipt &out) {
    const vector<string> required = {"id", "merchant", "category", "amount", "date"};
    Status status = requireFields(fields, required, required);
    if (status != Status::Ok) {
        return status;
    }
    Receipt receipt;
    status = lexValidateId(fields.at("id"), receipt.id);
    if (status != Status::Ok) {
        return status;
    }
    status = lexValidateMerchant(fields.at("merchant"), receipt.merchant);
    if (status != Status::Ok) {
        return status;
    }
    status = lexCategory(fields.at("category"), receipt.category);
    if (status != Status::Ok) {
        return status;
    }
    status = lexParseInt(fields.at("amount"), 0, MAX_AMOUNT, receipt.amount);
    if (status != Status::Ok) {
        return status;
    }
    status = lexParseInt(fields.at("date"), MIN_DATE, MAX_DATE, receipt.date);
    if (status != Status::Ok || !lexValidDate(receipt.date)) {
        return Status::BadArg;
    }
    out = receipt;
    return Status::Ok;
}

Status engine::domUpdate(const Receipt &base, const Fields &fields, Receipt &out) {
    if (fields.count("id") == 0) {
        return Status::BadArg;
    }
    const vector<string> allowed = {"id", "merchant", "category", "amount", "date"};
    Status status = requireFields(fields, {"id"}, allowed);
    if (status != Status::Ok) {
        return status;
    }
    if (fields.at("id") != base.id) {
        return Status::BadArg;
    }
    if (fields.count("merchant") == 0 && fields.count("category") == 0 &&
        fields.count("amount") == 0 && fields.count("date") == 0) {
        return Status::BadArg;
    }
    Receipt updated = base;
    if (fields.count("merchant") != 0) {
        status = lexValidateMerchant(fields.at("merchant"), updated.merchant);
    }
    if (status != Status::Ok) {
        return status;
    }
    if (fields.count("category") != 0) {
        status = lexCategory(fields.at("category"), updated.category);
    }
    if (status != Status::Ok) {
        return status;
    }
    if (fields.count("amount") != 0) {
        status = lexParseInt(fields.at("amount"), 0, MAX_AMOUNT, updated.amount);
    }
    if (status != Status::Ok) {
        return status;
    }
    if (fields.count("date") != 0) {
        status = lexParseInt(fields.at("date"), MIN_DATE, MAX_DATE, updated.date);
        if (status != Status::Ok || !lexValidDate(updated.date)) {
            return Status::BadArg;
        }
    }
    out = updated;
    return Status::Ok;
}

string engine::domMoney(i64 cents) {
    i64 remainder = cents % 100;
    string fraction = to_string(remainder);
    if (fraction.size() < 2) {
        fraction = "0" + fraction;
    }
    return to_string(cents / 100) + "." + fraction;
}

string engine::domLine(const Receipt &receipt) {
    return "REC id=" + receipt.id + " merchant=" + receipt.merchant +
           " category=" + receipt.category + " amount=" + domMoney(receipt.amount) +
           " date=" + to_string(receipt.date);
}
