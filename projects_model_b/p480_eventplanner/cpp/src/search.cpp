#include "common.hpp"

#include <algorithm>

namespace engine {
namespace {

bool feeLess(const Vendor* left, const Vendor* right) {
    if (left->fee != right->fee) {
        return left->fee < right->fee;
    }
    if (left->rating != right->rating) {
        return left->rating > right->rating;
    }
    return left->vid < right->vid;
}

bool ratingLess(const Vendor* left, const Vendor* right) {
    if (left->rating != right->rating) {
        return left->rating > right->rating;
    }
    if (left->fee != right->fee) {
        return left->fee < right->fee;
    }
    return left->vid < right->vid;
}

bool idLess(const Vendor* left, const Vendor* right) {
    return left->vid < right->vid;
}

}  // namespace

std::vector<const Vendor*> candidates(const Registry& registry,
                                      const Event& event,
                                      const std::string& category) {
    const std::set<std::string> booked = registry.bookedVendorIds(event.eid);
    std::vector<const Vendor*> pool;
    for (const auto& entry : registry.vendors()) {
        const Vendor& vendor = entry.second;
        if (vendor.category == category && vendor.fee <= event.budget &&
            booked.find(vendor.vid) == booked.end()) {
            pool.push_back(&vendor);
        }
    }
    return pool;
}

const Vendor* pickBest(const Registry& registry,
                       const Event& event,
                       const std::string& category) {
    std::vector<const Vendor*> pool = candidates(registry, event, category);
    if (pool.empty()) {
        return nullptr;
    }
    std::sort(pool.begin(), pool.end(),
              [&event](const Vendor* left, const Vendor* right) {
                  const i64 leftScore = scoreVendor(event, *left);
                  const i64 rightScore = scoreVendor(event, *right);
                  if (leftScore != rightScore) {
                      return leftScore > rightScore;
                  }
                  if (left->rating != right->rating) {
                      return left->rating > right->rating;
                  }
                  if (left->fee != right->fee) {
                      return left->fee < right->fee;
                  }
                  return left->vid < right->vid;
              });
    return pool.front();
}

std::vector<const Vendor*> filterVendors(const Registry& registry,
                                         const std::string& category,
                                         const std::optional<i64>& maxfee,
                                         const std::optional<i64>& minrating,
                                         const std::optional<i64>& mincap,
                                         const std::string& mode) {
    std::vector<const Vendor*> pool;
    for (const auto& entry : registry.vendors()) {
        const Vendor& vendor = entry.second;
        if (vendor.category != category) {
            continue;
        }
        if (maxfee.has_value() && vendor.fee > maxfee.value()) {
            continue;
        }
        if (minrating.has_value() && vendor.rating < minrating.value()) {
            continue;
        }
        if (mincap.has_value() && vendor.capacity < mincap.value()) {
            continue;
        }
        pool.push_back(&vendor);
    }
    if (mode == "rating") {
        std::sort(pool.begin(), pool.end(), ratingLess);
    } else if (mode == "id") {
        std::sort(pool.begin(), pool.end(), idLess);
    } else {
        std::sort(pool.begin(), pool.end(), feeLess);
    }
    return pool;
}

}  // namespace engine
