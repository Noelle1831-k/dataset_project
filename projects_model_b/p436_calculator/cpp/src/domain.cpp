#include "common.hpp"

using namespace std;

namespace engine {

i64 dom_trunc_div(i64 numerator, i64 denominator) {
    if (denominator == 0) {
        return 0;
    }
    const i64 magnitude = std::abs(numerator) / std::abs(denominator);
    if ((numerator < 0) != (denominator < 0)) {
        return -magnitude;
    }
    return magnitude;
}

bool dom_calc_sci(i64 mantissa, i64 exponent, i64 &value) {
    if (std::abs(mantissa) > MANTISSA_LIMIT) {
        return false;
    }
    if (exponent < -EXP_LIMIT || exponent > EXP_LIMIT) {
        return false;
    }
    i64 result = 0;
    if (exponent >= 0) {
        i64 scale = 1;
        for (i64 step = 0; step < exponent; ++step) {
            scale *= 10;
        }
        if (std::abs(mantissa) > VALUE_LIMIT / scale) {
            return false;
        }
        result = mantissa * scale;
    } else {
        i64 scale = 1;
        for (i64 step = 0; step < -exponent; ++step) {
            scale *= 10;
        }
        result = dom_trunc_div(mantissa, scale);
    }
    if (result > VALUE_LIMIT || result < -VALUE_LIMIT) {
        return false;
    }
    value = result;
    return true;
}

bool dom_calc_pct(i64 basis_points, i64 &value) {
    if (basis_points < 0 || basis_points > BP_LIMIT) {
        return false;
    }
    value = (PCT_BASE * basis_points) / BP_LIMIT;
    return true;
}

bool dom_calc_unit(i64 amount, const std::string &unit, i64 &value) {
    static const std::map<std::string, i64> factors = {
        {"M", 1000000}, {"CM", 10000}, {"MM", 1000},
        {"KM", 1000000000}, {"IN", 25400}, {"FT", 304800}};
    const auto found = factors.find(unit);
    if (found == factors.end()) {
        return false;
    }
    const i64 factor = found->second;
    if (std::abs(amount) > VALUE_LIMIT / factor) {
        return false;
    }
    value = amount * factor;
    return true;
}

Record dom_make_record(i64 rid, const std::string &name, const std::string &kind, i64 value) {
    Record record;
    record.rid = rid;
    record.name = name;
    record.kind = kind;
    record.value = value;
    record.status = STATUS_ACTIVE;
    record.ops = 0;
    record.rev = 1;
    return record;
}

Record dom_snapshot(const Record &record) {
    Record image = record;
    return image;
}

Record dom_restore(const Record &image) {
    Record record = image;
    return record;
}

void dom_touch(Record &record) {
    record.ops += 1;
    record.rev += 1;
}

bool dom_is_status(const std::string &status) {
    for (const std::string &candidate : STATUSES) {
        if (status == candidate) {
            return true;
        }
    }
    return false;
}

std::vector<std::string> out_ok(const std::vector<std::string> &lines) {
    return lines;
}

std::vector<std::string> out_err(const std::string &code) {
    return {"ERR " + code};
}

}  // namespace engine
