#include "common.hpp"

namespace engine {

Status Registry::addEvent(const Event& event) {
    if (events_.find(event.eid) != events_.end()) {
        return Status::Dup;
    }
    events_.emplace(event.eid, event);
    counters_.events += 1;
    return Status::Ok;
}

Status Registry::addVendor(const Vendor& vendor) {
    if (vendors_.find(vendor.vid) != vendors_.end()) {
        return Status::Dup;
    }
    vendors_.emplace(vendor.vid, vendor);
    counters_.vendors += 1;
    return Status::Ok;
}

void Registry::addBooking(const Booking& booking) {
    bookings_.push_back(booking);
    counters_.bookings += 1;
}

const Event* Registry::getEvent(const std::string& eid) const {
    const auto it = events_.find(eid);
    return it == events_.end() ? nullptr : &it->second;
}

const Vendor* Registry::getVendor(const std::string& vid) const {
    const auto it = vendors_.find(vid);
    return it == vendors_.end() ? nullptr : &it->second;
}

std::vector<Booking> Registry::bookingsFor(const std::string& eid) const {
    std::vector<Booking> result;
    for (const Booking& booking : bookings_) {
        if (booking.eid == eid) {
            result.push_back(booking);
        }
    }
    return result;
}

std::set<std::string> Registry::bookedVendorIds(
    const std::string& eid) const {
    std::set<std::string> result;
    for (const Booking& booking : bookings_) {
        if (booking.eid == eid) {
            result.insert(booking.vid);
        }
    }
    return result;
}

std::set<std::string> Registry::bookedCategories(
    const std::string& eid) const {
    std::set<std::string> result;
    for (const Booking& booking : bookings_) {
        if (booking.eid == eid) {
            result.insert(booking.category);
        }
    }
    return result;
}

i64 Registry::spent(const std::string& eid) const {
    i64 total = 0;
    for (const Booking& booking : bookings_) {
        if (booking.eid == eid) {
            total += booking.fee;
        }
    }
    return total;
}

Snapshot Registry::snapshot() const {
    Snapshot copy;
    copy.events = events_;
    copy.vendors = vendors_;
    copy.bookings = bookings_;
    copy.counters = counters_;
    return copy;
}

void Registry::restore(const Snapshot& snapshot) {
    events_ = snapshot.events;
    vendors_ = snapshot.vendors;
    bookings_ = snapshot.bookings;
    counters_ = snapshot.counters;
}

Counters& Registry::counters() {
    return counters_;
}

const std::map<std::string, Vendor>& Registry::vendors() const {
    return vendors_;
}

}  // namespace engine
