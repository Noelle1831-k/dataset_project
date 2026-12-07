#include "common.hpp"

#include <algorithm>
#include <array>

namespace engine {

const std::array<std::string, 4>& categories() {
    static const std::array<std::string, 4> value = {
        "caterer", "decorator", "entertainment", "photographer"};
    return value;
}

const std::array<std::string, 3>& eventTypes() {
    static const std::array<std::string, 3> value = {
        "conference", "party", "wedding"};
    return value;
}

const std::array<std::string, 3>& sortModes() {
    static const std::array<std::string, 3> value = {"fee", "rating", "id"};
    return value;
}

i64 daysInMonth(i64 year, i64 month) {
    static const i64 lengths[12] = {31, 28, 31, 30, 31, 30,
                                    31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) {
        return 0;
    }
    if (month == 2 &&
        (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))) {
        return 29;
    }
    return lengths[month - 1];
}

Status decodeDate(const std::string& text, i64& out) {
    if (text.size() != 8) {
        return Status::Type;
    }
    for (char ch : text) {
        if (!isAsciiDigit(ch)) {
            return Status::Type;
        }
    }
    i64 year = 0;
    i64 month = 0;
    i64 day = 0;
    for (std::size_t index = 0; index < text.size(); ++index) {
        const i64 digit = text[index] - '0';
        if (index < 4) {
            year = year * 10 + digit;
        } else if (index < 6) {
            month = month * 10 + digit;
        } else {
            day = day * 10 + digit;
        }
    }
    if (year < 2000 || year > 2099 || month < 1 || month > 12) {
        return Status::Range;
    }
    if (day < 1 || day > daysInMonth(year, month)) {
        return Status::Range;
    }
    out = year * 10000 + month * 100 + day;
    return Status::Ok;
}

std::vector<std::string> orderedPrefs(const std::vector<std::string>& prefs) {
    std::vector<std::string> ordered;
    for (const std::string& category : categories()) {
        if (std::find(prefs.begin(), prefs.end(), category) != prefs.end()) {
            ordered.push_back(category);
        }
    }
    return ordered;
}

Status buildEvent(const Values& values, Event& event) {
    Status status = checkKeys(values,
                              {"TYPE", "GUESTS", "BUDGET", "DATE", "VENUE"},
                              {"PREFS"});
    if (status != Status::Ok) {
        return status;
    }
    std::string etype;
    status = decodeEnum(values.at("TYPE"), eventTypes(), etype);
    if (status != Status::Ok) {
        return status;
    }
    i64 guests = 0;
    status = decodeInt(values.at("GUESTS"), 1, 10000, guests);
    if (status != Status::Ok) {
        return status;
    }
    i64 budget = 0;
    status = decodeInt(values.at("BUDGET"), 1, 100000000, budget);
    if (status != Status::Ok) {
        return status;
    }
    i64 date = 0;
    status = decodeDate(values.at("DATE"), date);
    if (status != Status::Ok) {
        return status;
    }
    const std::string& venue = values.at("VENUE");
    if (venue.size() > static_cast<std::size_t>(kVenuesMax)) {
        return Status::Arg;
    }
    std::vector<std::string> prefs;
    const auto prefsIt = values.find("PREFS");
    if (prefsIt != values.end()) {
        std::vector<std::string> picked;
        status = decodeCats(prefsIt->second, categories(), picked);
        if (status != Status::Ok) {
            return status;
        }
        prefs = orderedPrefs(picked);
    }
    event = Event{"", etype, guests, budget, date, venue, prefs};
    return Status::Ok;
}

Status buildVendor(const Values& values, Vendor& vendor) {
    Status status = checkKeys(values, {"CAT", "FEE", "CAP", "RATING"}, {});
    if (status != Status::Ok) {
        return status;
    }
    std::string category;
    status = decodeEnum(values.at("CAT"), categories(), category);
    if (status != Status::Ok) {
        return status;
    }
    i64 fee = 0;
    status = decodeInt(values.at("FEE"), 0, 100000000, fee);
    if (status != Status::Ok) {
        return status;
    }
    i64 capacity = 0;
    status = decodeInt(values.at("CAP"), 0, 10000, capacity);
    if (status != Status::Ok) {
        return status;
    }
    i64 rating = 0;
    status = decodeInt(values.at("RATING"), 0, 100, rating);
    if (status != Status::Ok) {
        return status;
    }
    vendor = Vendor{"", category, fee, capacity, rating};
    return Status::Ok;
}

i64 scoreVendor(const Event& event, const Vendor& vendor) {
    const i64 count = static_cast<i64>(categories().size());
    const i64 allowance = event.budget / count;
    const i64 budgetFit =
        vendor.fee <= allowance
            ? 100
            : (allowance * 100) / std::max<i64>(vendor.fee, 1);
    const i64 capFit = vendor.capacity >= event.guests
                           ? 100
                           : (vendor.capacity * 100) / event.guests;
    return (budgetFit * 30 + capFit * 30 + vendor.rating * 40) / 100;
}

}  // namespace engine
