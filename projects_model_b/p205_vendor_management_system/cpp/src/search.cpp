#include "common.hpp"

using namespace std;
using namespace engine;
using namespace engine::domain;

namespace {

bool isNumericField(const string &field) {
    return field == "tier" || field == "spend" || field == "risk" || field == "perf";
}

bool isTextField(const string &field) {
    return field == "id" || field == "name" || field == "category";
}

bool isOperator(const string &op) {
    return op == "=" || op == "==" || op == "!=" || op == "<" || op == "<="
        || op == ">" || op == ">=";
}

bool isSortKey(const string &key) {
    return key == "id" || key == "name" || key == "tier" || key == "category"
        || key == "spend" || key == "perf" || key == "risk" || key == "status";
}

string textValue(const Vendor &vendor, const string &key) {
    if (key == "id") {
        return vendor.vid;
    }
    if (key == "name") {
        return vendor.name;
    }
    if (key == "category") {
        return vendor.category;
    }
    return vendor.status;
}

i64 numericValue(const Vendor &vendor, const string &key) {
    if (key == "tier") {
        return static_cast<i64>(vendor.tier);
    }
    if (key == "spend") {
        return vendor.spend;
    }
    if (key == "perf") {
        return vendor.perf();
    }
    if (key == "risk") {
        return vendor.risk();
    }
    return static_cast<i64>(statusRank(vendor.status));
}

bool passes(const Vendor &vendor, const string &field, const string &op,
            const string &targetText, i64 targetNumber) {
    if (isTextField(field) || field == "status") {
        const string actual = textValue(vendor, field);
        if (op == "=" || op == "==") {
            return actual == targetText;
        }
        if (op == "!=") {
            return actual != targetText;
        }
        return false;
    }
    const i64 actual = numericValue(vendor, field);
    if (op == "=" || op == "==") {
        return actual == targetNumber;
    }
    if (op == "!=") {
        return actual != targetNumber;
    }
    if (op == "<") {
        return actual < targetNumber;
    }
    if (op == "<=") {
        return actual <= targetNumber;
    }
    if (op == ">") {
        return actual > targetNumber;
    }
    if (op == ">=") {
        return actual >= targetNumber;
    }
    return false;
}

string renderRow(const Vendor &vendor) {
    return "V id=" + vendor.vid + " name=" + vendor.name + " tier="
        + to_string(vendor.tier) + " category=" + vendor.category + " spend="
        + to_string(vendor.spend) + " perf=" + to_string(vendor.perf()) + " risk="
        + to_string(vendor.risk()) + " status=" + vendor.status;
}

}  // namespace

int engine::compareField(const Vendor &left, const Vendor &right, const string &key) {
    if (isTextField(key)) {
        const string a = textValue(left, key);
        const string b = textValue(right, key);
        if (a < b) {
            return -1;
        }
        if (a > b) {
            return 1;
        }
        return 0;
    }
    const i64 a = numericValue(left, key);
    const i64 b = numericValue(right, key);
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

vector<string> engine::handleFilter(Repository &reg, JournalLog &jrn, const Token &tok) {
    (void)jrn;
    if (tok.pos.size() != 3) {
        return fail("SYNTAX", "filter needs field op value");
    }
    const string &field = tok.pos[0];
    const string &op = tok.pos[1];
    const string &raw = tok.pos[2];
    if (!isNumericField(field) && !isTextField(field) && field != "status") {
        return fail("ARG", "unknown filter field " + field);
    }
    if (!isOperator(op)) {
        return fail("ARG", "unknown operator " + op);
    }
    vector<string> allowed;
    allowed.push_back("sort");
    allowed.push_back("dir");
    allowed.push_back("limit");
    for (const auto &entry : tok.kv) {
        bool found = false;
        for (size_t index = 0; index < allowed.size(); ++index) {
            if (allowed[index] == entry.first) {
                found = true;
                break;
            }
        }
        if (!found) {
            return fail("ARG", "unknown option " + entry.first);
        }
    }
    string targetText = raw;
    i64 targetNumber = 0;
    if (isNumericField(field)) {
        i64 low = 0;
        i64 high = 100;
        if (field == "tier") {
            low = 1;
            high = 4;
        } else if (field == "spend") {
            high = 10000000;
        }
        if (!decodeInt(raw, low, high, targetNumber)) {
            return fail("RANGE", "bad filter value");
        }
    } else if (field == "status") {
        if (!validStatus(raw)) {
            return fail("ARG", "unknown status " + raw);
        }
    } else if (field == "name") {
        if (!validCell(raw, MAX_NAME)) {
            return fail("ARG", "invalid name");
        }
    } else if (field == "category") {
        if (!validCell(raw, MAX_CATEGORY)) {
            return fail("ARG", "invalid category");
        }
    } else if (!validIdent(raw, 20)) {
        return fail("ARG", "invalid id");
    }
    string sortKey = "id";
    if (tok.kv.find("sort") != tok.kv.end()) {
        sortKey = tok.kv.at("sort");
    }
    if (!isSortKey(sortKey)) {
        return fail("ARG", "unknown sort key " + sortKey);
    }
    string direction = "asc";
    if (tok.kv.find("dir") != tok.kv.end()) {
        direction = tok.kv.at("dir");
        for (size_t index = 0; index < direction.size(); ++index) {
            direction[index] = static_cast<char>(tolower(static_cast<unsigned char>(direction[index])));
        }
    }
    if (direction != "asc" && direction != "desc") {
        return fail("ARG", "bad direction " + direction);
    }
    int limit = 500;
    if (tok.kv.find("limit") != tok.kv.end()) {
        i64 value = 0;
        if (!decodeInt(tok.kv.at("limit"), 1, 500, value)) {
            return fail("RANGE", "limit out of range");
        }
        limit = static_cast<int>(value);
    }
    vector<Vendor> rows;
    vector<Vendor> all = reg.ordered();
    for (size_t index = 0; index < all.size(); ++index) {
        if (passes(all[index], field, op, targetText, targetNumber)) {
            rows.push_back(all[index]);
        }
    }
    const int matched = static_cast<int>(rows.size());
    const bool descending = direction == "desc";
    sort(rows.begin(), rows.end(), [&sortKey, descending](const Vendor &left, const Vendor &right) {
        int cmp = compareField(left, right, sortKey);
        if (descending) {
            cmp = -cmp;
        }
        if (cmp != 0) {
            return cmp < 0;
        }
        return left.vid < right.vid;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(rows.size()) + " matched="
                    + to_string(matched));
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back(renderRow(rows[index]));
    }
    return lines;
}
