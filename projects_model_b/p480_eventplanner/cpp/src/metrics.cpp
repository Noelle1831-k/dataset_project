#include "common.hpp"

#include <algorithm>

namespace engine {

i64 median(std::vector<i64> values) {
    const i64 count = static_cast<i64>(values.size());
    if (count == 0) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    const i64 middle = count / 2;
    if (count % 2 == 1) {
        return values[static_cast<std::size_t>(middle)];
    }
    return (values[static_cast<std::size_t>(middle - 1)] +
            values[static_cast<std::size_t>(middle)]) /
           2;
}

i64 percentile90(const std::vector<i64>& sortedValues) {
    if (sortedValues.empty()) {
        return 0;
    }
    const i64 count = static_cast<i64>(sortedValues.size());
    const i64 index = (9 * (count - 1)) / 10;
    return sortedValues[static_cast<std::size_t>(index)];
}

std::string renderRec(const std::string& category,
                      const std::optional<std::string>& vid,
                      i64 score,
                      i64 fee) {
    if (!vid.has_value()) {
        return "REC " + category + " NONE";
    }
    return "REC " + category + " " + vid.value() + " score=" +
           std::to_string(score) + " fee=" + std::to_string(fee);
}

std::string renderVendor(const Vendor& vendor) {
    return "V " + vendor.vid + " " + vendor.category +
           " fee=" + std::to_string(vendor.fee) +
           " cap=" + std::to_string(vendor.capacity) +
           " rating=" + std::to_string(vendor.rating);
}

Outcome reportLines(Registry& registry, const Event& event) {
    const std::vector<Booking> bookings = registry.bookingsFor(event.eid);
    std::vector<i64> fees;
    fees.reserve(bookings.size());
    i64 spent = 0;
    for (const Booking& booking : bookings) {
        fees.push_back(booking.fee);
        spent += booking.fee;
    }
    std::sort(fees.begin(), fees.end());
    const i64 booked = static_cast<i64>(fees.size());
    const i64 remain = event.budget - spent;
    const i64 util = (spent * 10000) / event.budget;
    const i64 mean = booked == 0 ? 0 : spent / booked;
    const std::string line =
        "REPORT " + event.eid + " booked=" + std::to_string(booked) +
        " spent=" + std::to_string(spent) +
        " remain=" + std::to_string(remain) +
        " util=" + std::to_string(util) +
        " mean=" + std::to_string(mean) +
        " median=" + std::to_string(median(fees)) +
        " p90=" + std::to_string(percentile90(fees));
    return Outcome{{line, "OK REPORT " + event.eid}, Status::Ok};
}

}  // namespace engine
