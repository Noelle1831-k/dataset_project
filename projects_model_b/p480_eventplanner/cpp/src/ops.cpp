#include "common.hpp"

#include <utility>

namespace engine {
namespace {

Outcome failure(Status status) {
    Outcome outcome;
    outcome.status = status;
    return outcome;
}

Outcome success(std::vector<std::string> lines) {
    Outcome outcome;
    outcome.lines = std::move(lines);
    return outcome;
}

}  // namespace

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

Status OperationEngine::entityArgs(const std::vector<std::string>& args,
                                   const std::vector<std::string>& required,
                                   const std::vector<std::string>& optional,
                                   std::string& id,
                                   Values& values) {
    if (args.empty()) {
        return Status::Arg;
    }
    Status status = decodeId(args.front(), id);
    if (status != Status::Ok) {
        return status;
    }
    const std::vector<std::string> payload(args.begin() + 1, args.end());
    status = parseKeyValues(payload, values);
    if (status != Status::Ok) {
        return status;
    }
    return checkKeys(values, required, optional);
}

Outcome OperationEngine::registerEvent(const std::vector<std::string>& args) {
    std::string eid;
    Values values;
    Status status = entityArgs(
        args, {"TYPE", "GUESTS", "BUDGET", "DATE", "VENUE"}, {"PREFS"}, eid,
        values);
    if (status != Status::Ok) {
        return failure(status);
    }
    Event event;
    status = buildEvent(values, event);
    if (status != Status::Ok) {
        return failure(status);
    }
    event.eid = eid;
    if (registry_.getEvent(eid) != nullptr) {
        return failure(Status::Dup);
    }
    journal_.record(registry_.snapshot());
    status = registry_.addEvent(event);
    if (status != Status::Ok) {
        return failure(status);
    }
    return success({"OK REGISTER " + eid});
}

Outcome OperationEngine::vendor(const std::vector<std::string>& args) {
    std::string vid;
    Values values;
    Status status =
        entityArgs(args, {"CAT", "FEE", "CAP", "RATING"}, {}, vid, values);
    if (status != Status::Ok) {
        return failure(status);
    }
    Vendor vendor;
    status = buildVendor(values, vendor);
    if (status != Status::Ok) {
        return failure(status);
    }
    vendor.vid = vid;
    if (registry_.getVendor(vid) != nullptr) {
        return failure(Status::Dup);
    }
    journal_.record(registry_.snapshot());
    status = registry_.addVendor(vendor);
    if (status != Status::Ok) {
        return failure(status);
    }
    return success({"OK VENDOR " + vid});
}

Outcome OperationEngine::recommend(const std::vector<std::string>& args) {
    std::string eid;
    Values values;
    Status status = entityArgs(args, {}, {"CAT"}, eid, values);
    if (status != Status::Ok) {
        return failure(status);
    }
    const Event* stored = registry_.getEvent(eid);
    if (stored == nullptr) {
        return failure(Status::NotFound);
    }
    const Event event = *stored;
    std::vector<std::string> chosen;
    const auto categoryIt = values.find("CAT");
    if (categoryIt != values.end()) {
        std::string category;
        status = decodeEnum(categoryIt->second, categories(), category);
        if (status != Status::Ok) {
            return failure(status);
        }
        chosen.push_back(category);
    } else if (!event.prefs.empty()) {
        chosen = event.prefs;
    } else {
        for (const std::string& category : categories()) {
            chosen.push_back(category);
        }
    }
    std::vector<std::string> lines;
    i64 matched = 0;
    for (const std::string& category : chosen) {
        const Vendor* best = pickBest(registry_, event, category);
        if (best == nullptr) {
            lines.push_back(renderRec(category, std::nullopt, 0, 0));
        } else {
            matched += 1;
            lines.push_back(
                renderRec(category, std::optional<std::string>(best->vid),
                          scoreVendor(event, *best), best->fee));
        }
    }
    lines.push_back("OK RECOMMEND " + std::to_string(matched) + " " +
                    std::to_string(static_cast<i64>(chosen.size())));
    return success(std::move(lines));
}

Outcome OperationEngine::book(const std::vector<std::string>& args) {
    std::string eid;
    Values values;
    Status status = entityArgs(args, {"VENDOR"}, {}, eid, values);
    if (status != Status::Ok) {
        return failure(status);
    }
    const Event* storedEvent = registry_.getEvent(eid);
    if (storedEvent == nullptr) {
        return failure(Status::NotFound);
    }
    const Event event = *storedEvent;
    const Vendor* storedVendor = registry_.getVendor(values.at("VENDOR"));
    if (storedVendor == nullptr) {
        return failure(Status::NotFound);
    }
    const Vendor vendor = *storedVendor;
    const std::set<std::string> vendorIds = registry_.bookedVendorIds(eid);
    if (vendorIds.find(vendor.vid) != vendorIds.end()) {
        return failure(Status::Dup);
    }
    const std::set<std::string> categoriesUsed = registry_.bookedCategories(eid);
    if (categoriesUsed.find(vendor.category) != categoriesUsed.end()) {
        return failure(Status::Dup);
    }
    if (vendor.capacity < event.guests) {
        return failure(Status::Capacity);
    }
    const i64 spent = registry_.spent(eid);
    if (spent + vendor.fee > event.budget) {
        return failure(Status::Budget);
    }
    journal_.record(registry_.snapshot());
    registry_.addBooking(Booking{eid, vendor.vid, vendor.category, vendor.fee});
    const i64 remain = event.budget - spent - vendor.fee;
    return success({"OK BOOK " + eid + " " + vendor.vid +
                    " remain=" + std::to_string(remain)});
}

Outcome OperationEngine::filter(const std::vector<std::string>& args) {
    Values values;
    Status status = parseKeyValues(args, values);
    if (status != Status::Ok) {
        return failure(status);
    }
    status = checkKeys(values, {"CAT"},
                       {"MAXFEE", "MINRATING", "MINCAP", "SORT"});
    if (status != Status::Ok) {
        return failure(status);
    }
    std::string category;
    status = decodeEnum(values.at("CAT"), categories(), category);
    if (status != Status::Ok) {
        return failure(status);
    }
    std::optional<i64> maxfee;
    const auto maxfeeIt = values.find("MAXFEE");
    if (maxfeeIt != values.end()) {
        i64 value = 0;
        status = decodeInt(maxfeeIt->second, 0, 100000000, value);
        if (status != Status::Ok) {
            return failure(status);
        }
        maxfee = value;
    }
    std::optional<i64> minrating;
    const auto minratingIt = values.find("MINRATING");
    if (minratingIt != values.end()) {
        i64 value = 0;
        status = decodeInt(minratingIt->second, 0, 100, value);
        if (status != Status::Ok) {
            return failure(status);
        }
        minrating = value;
    }
    std::optional<i64> mincap;
    const auto mincapIt = values.find("MINCAP");
    if (mincapIt != values.end()) {
        i64 value = 0;
        status = decodeInt(mincapIt->second, 0, 10000, value);
        if (status != Status::Ok) {
            return failure(status);
        }
        mincap = value;
    }
    std::string requestedMode = "fee";
    const auto modeIt = values.find("SORT");
    if (modeIt != values.end()) {
        requestedMode = modeIt->second;
    }
    std::string mode;
    status = decodeEnum(requestedMode, sortModes(), mode);
    if (status != Status::Ok) {
        return failure(status);
    }
    const std::vector<const Vendor*> rows = filterVendors(
        registry_, category, maxfee, minrating, mincap, mode);
    std::vector<std::string> lines;
    lines.reserve(rows.size() + 1);
    for (const Vendor* vendor : rows) {
        lines.push_back(renderVendor(*vendor));
    }
    lines.push_back("OK FILTER " +
                    std::to_string(static_cast<i64>(rows.size())));
    return success(std::move(lines));
}

Outcome OperationEngine::report(const std::vector<std::string>& args) {
    if (args.size() != 1) {
        return failure(Status::Arg);
    }
    std::string eid;
    const Status status = decodeId(args.front(), eid);
    if (status != Status::Ok) {
        return failure(status);
    }
    const Event* stored = registry_.getEvent(eid);
    if (stored == nullptr) {
        return failure(Status::NotFound);
    }
    const Event event = *stored;
    return reportLines(registry_, event);
}

Outcome OperationEngine::rollback(const std::vector<std::string>& args) {
    if (args.size() != 1) {
        return failure(Status::Arg);
    }
    i64 count = 0;
    const Status status = decodeInt(args.front(), 1, 1000000, count);
    if (status != Status::Ok) {
        return failure(status);
    }
    const Status rollbackStatus = journal_.rollback(count, registry_);
    if (rollbackStatus != Status::Ok) {
        return failure(rollbackStatus);
    }
    return success({"OK ROLLBACK " + std::to_string(count) +
                    " depth=" + std::to_string(journal_.depth())});
}

}  // namespace engine
