#include "common.hpp"

using namespace std;

namespace engine {

Operations::Operations() = default;

Registry &Operations::registry() {
    return registry_;
}

Journal &Operations::journal() {
    return journal_;
}

bool Operations::decode_sci(const std::string &token, i64 &value) {
    std::string left;
    std::string right;
    if (!lex_split_pair(token, left, right)) {
        return false;
    }
    i64 mantissa = 0;
    i64 exponent = 0;
    if (!lex_parse_int(left, MANTISSA_LIMIT, mantissa)) {
        return false;
    }
    if (!lex_parse_int(right, 99, exponent)) {
        return false;
    }
    return dom_calc_sci(mantissa, exponent, value);
}

std::vector<std::string> Operations::handle_register(const std::vector<std::string> &tokens) {
    if (tokens.size() < 4) {
        return out_err("SYNTAX");
    }
    const std::string name = tokens[1];
    const std::string kind = tokens[2];
    if (!lex_valid_name(name)) {
        return out_err("BAD_NAME");
    }
    if (!lex_valid_kind(kind)) {
        return out_err("BAD_KIND");
    }
    if (registry_.find(name) != nullptr) {
        return out_err("DUP_NAME");
    }
    i64 value = 0;
    if (kind == "CONV") {
        if (tokens.size() != 5 || tokens[4].compare(0, 5, "unit=") != 0) {
            return out_err("SYNTAX");
        }
        i64 amount = 0;
        if (!lex_parse_int(tokens[3], VALUE_LIMIT, amount)) {
            return out_err("BAD_VALUE");
        }
        if (!dom_calc_unit(amount, tokens[4].substr(5), value)) {
            return out_err("BAD_UNIT");
        }
    } else if (tokens.size() != 4) {
        return out_err("SYNTAX");
    } else if (kind == "SCI") {
        if (!decode_sci(tokens[3], value)) {
            return out_err("BAD_SCI");
        }
    } else if (kind == "PCT") {
        i64 basis = 0;
        if (!lex_parse_uint(tokens[3], BP_LIMIT, basis)) {
            return out_err("BAD_RANGE");
        }
        dom_calc_pct(basis, value);
    } else if (!lex_parse_int(tokens[3], VALUE_LIMIT, value)) {
        return out_err("BAD_VALUE");
    }
    Record record = dom_make_record(registry_.allocate(), name, kind, value);
    registry_.insert(record);
    journal_.push(record.rid, false, record);
    return out_ok({"OK REGISTER " + std::to_string(record.rid) + " " + record.name + " " +
                   record.kind + " " + std::to_string(record.value)});
}

void Operations::apply_field(Record &record, const std::string &field, i64 value,
                             const std::string &text) {
    if (field == "name") {
        registry_.rename(record, text);
    } else if (field == "kind") {
        record.kind = text;
    } else if (field == "status") {
        record.status = text;
    } else {
        record.value = value;
    }
    dom_touch(record);
}

std::vector<std::string> Operations::handle_update(const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return out_err("SYNTAX");
    }
    i64 rid = 0;
    if (!lex_parse_uint(tokens[1], 1000000000LL, rid)) {
        return out_err("BAD_ARG");
    }
    Record *record = registry_.get(rid);
    if (record == nullptr) {
        return out_err("NOT_FOUND");
    }
    if (record->status == STATUS_ARCHIVED) {
        return out_err("ALREADY_ARCHIVED");
    }
    const std::string field = tokens[2];
    bool known = false;
    for (const std::string &candidate : FIELDS) {
        if (field == candidate) {
            known = true;
        }
    }
    if (!known) {
        return out_err("BAD_FIELD");
    }
    std::string text = tokens[3];
    i64 number = 0;
    if (field == "name") {
        if (!lex_valid_name(text)) {
            return out_err("BAD_NAME");
        }
        if (registry_.find(text) != nullptr) {
            return out_err("DUP_NAME");
        }
    } else if (field == "kind") {
        if (!lex_valid_kind(text)) {
            return out_err("BAD_KIND");
        }
    } else if (field == "status") {
        if (!dom_is_status(text)) {
            return out_err("BAD_ARG");
        }
    } else if (text.find(':') != std::string::npos) {
        if (!decode_sci(text, number)) {
            return out_err("BAD_VALUE");
        }
    } else if (!lex_parse_int(text, VALUE_LIMIT, number)) {
        return out_err("BAD_VALUE");
    }
    Record image = dom_snapshot(*record);
    apply_field(*record, field, number, text);
    journal_.push(record->rid, true, image);
    const std::string shown = field == "value" ? std::to_string(number) : text;
    return out_ok({"OK UPDATE " + std::to_string(record->rid) + " " + field + " " + shown +
                   " " + std::to_string(record->ops)});
}

std::vector<std::string> Operations::handle_remove(const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return out_err("SYNTAX");
    }
    i64 rid = 0;
    if (!lex_parse_uint(tokens[1], 1000000000LL, rid)) {
        return out_err("BAD_ARG");
    }
    Record *record = registry_.get(rid);
    if (record == nullptr) {
        return out_err("NOT_FOUND");
    }
    if (record->status == STATUS_ARCHIVED) {
        return out_err("ALREADY_ARCHIVED");
    }
    Record image = dom_snapshot(*record);
    record->status = STATUS_ARCHIVED;
    dom_touch(*record);
    journal_.push(rid, true, image);
    return out_ok({"OK REMOVE " + std::to_string(rid) + " " + record->name});
}

std::vector<std::string> Operations::handle_rollback(const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return out_err("SYNTAX");
    }
    i64 count = 0;
    if (!lex_parse_uint(tokens[1], 64, count) || count < 1) {
        return out_err("BAD_ARG");
    }
    if (static_cast<i64>(journal_.depth()) < count) {
        return out_err("NO_HISTORY");
    }
    for (const JournalEntry &entry : journal_.pop(static_cast<std::size_t>(count))) {
        if (!entry.existed) {
            registry_.drop(entry.rid);
        } else {
            registry_.insert(dom_restore(entry.image));
        }
    }
    return out_ok({"OK ROLLBACK " + std::to_string(count) + " " +
                   std::to_string(static_cast<i64>(journal_.depth()))});
}

}  // namespace engine
