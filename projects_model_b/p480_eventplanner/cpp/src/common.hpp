#pragma once

#include <array>
#include <cstddef>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok,
    Arg,
    Type,
    Range,
    Dup,
    Capacity,
    Budget,
    Empty,
    Cmd,
    NotFound
};

constexpr i64 kVenuesMax = 20;
constexpr i64 kJournalLimit = 64;

struct Event {
    std::string eid;
    std::string etype;
    i64 guests = 0;
    i64 budget = 0;
    i64 date = 0;
    std::string venue;
    std::vector<std::string> prefs;
};

struct Vendor {
    std::string vid;
    std::string category;
    i64 fee = 0;
    i64 capacity = 0;
    i64 rating = 0;
};

struct Booking {
    std::string eid;
    std::string vid;
    std::string category;
    i64 fee = 0;
};

struct Counters {
    i64 events = 0;
    i64 vendors = 0;
    i64 bookings = 0;
    i64 rollbacks = 0;
};

struct Snapshot {
    std::map<std::string, Event> events;
    std::map<std::string, Vendor> vendors;
    std::vector<Booking> bookings;
    Counters counters;
};

using Values = std::map<std::string, std::string>;

struct Outcome {
    std::vector<std::string> lines;
    Status status = Status::Ok;
};

const std::array<std::string, 4>& categories();
const std::array<std::string, 3>& eventTypes();
const std::array<std::string, 3>& sortModes();
std::string statusCode(Status status);

std::vector<std::string> splitTokens(const std::string& line);
bool isAsciiDigit(char ch);
bool isAsciiAlphaNumeric(char ch);
Status parseKeyValues(const std::vector<std::string>& tokens, Values& values);
Status checkKeys(const Values& values,
                 const std::vector<std::string>& required,
                 const std::vector<std::string>& optional = {});
Status decodeInt(const std::string& text, i64 low, i64 high, i64& out);
Status decodeId(const std::string& text, std::string& out);
Status decodeCats(const std::string& text,
                  const std::array<std::string, 4>& vocabulary,
                  std::vector<std::string>& out);

template <std::size_t N>
Status decodeEnum(const std::string& text,
                  const std::array<std::string, N>& allowed,
                  std::string& out) {
    for (const std::string& candidate : allowed) {
        if (candidate == text) {
            out = text;
            return Status::Ok;
        }
    }
    return Status::Type;
}

i64 daysInMonth(i64 year, i64 month);
Status decodeDate(const std::string& text, i64& out);
std::vector<std::string> orderedPrefs(const std::vector<std::string>& prefs);
Status buildEvent(const Values& values, Event& event);
Status buildVendor(const Values& values, Vendor& vendor);
i64 scoreVendor(const Event& event, const Vendor& vendor);

class Registry {
public:
    Status addEvent(const Event& event);
    Status addVendor(const Vendor& vendor);
    void addBooking(const Booking& booking);
    const Event* getEvent(const std::string& eid) const;
    const Vendor* getVendor(const std::string& vid) const;
    std::vector<Booking> bookingsFor(const std::string& eid) const;
    std::set<std::string> bookedVendorIds(const std::string& eid) const;
    std::set<std::string> bookedCategories(const std::string& eid) const;
    i64 spent(const std::string& eid) const;
    Snapshot snapshot() const;
    void restore(const Snapshot& snapshot);
    Counters& counters();
    const std::map<std::string, Vendor>& vendors() const;

private:
    std::map<std::string, Event> events_;
    std::map<std::string, Vendor> vendors_;
    std::vector<Booking> bookings_;
    Counters counters_;
};

class JournalLog {
public:
    explicit JournalLog(i64 limit = kJournalLimit);
    void record(const Snapshot& snapshot);
    i64 depth() const;
    i64 totalRecords() const;
    Status rollback(i64 count, Registry& registry);

private:
    std::vector<Snapshot> frames_;
    i64 limit_ = kJournalLimit;
    i64 totalRecords_ = 0;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    Outcome registerEvent(const std::vector<std::string>& args);
    Outcome vendor(const std::vector<std::string>& args);
    Outcome recommend(const std::vector<std::string>& args);
    Outcome book(const std::vector<std::string>& args);
    Outcome filter(const std::vector<std::string>& args);
    Outcome report(const std::vector<std::string>& args);
    Outcome rollback(const std::vector<std::string>& args);

private:
    Status entityArgs(const std::vector<std::string>& args,
                      const std::vector<std::string>& required,
                      const std::vector<std::string>& optional,
                      std::string& id,
                      Values& values);
    Registry& registry_;
    JournalLog& journal_;
};

std::vector<const Vendor*> candidates(const Registry& registry,
                                      const Event& event,
                                      const std::string& category);
const Vendor* pickBest(const Registry& registry,
                       const Event& event,
                       const std::string& category);
std::vector<const Vendor*> filterVendors(const Registry& registry,
                                         const std::string& category,
                                         const std::optional<i64>& maxfee,
                                         const std::optional<i64>& minrating,
                                         const std::optional<i64>& mincap,
                                         const std::string& mode);

i64 median(std::vector<i64> values);
i64 percentile90(const std::vector<i64>& sortedValues);
std::string renderRec(const std::string& category,
                      const std::optional<std::string>& vid,
                      i64 score,
                      i64 fee);
std::string renderVendor(const Vendor& vendor);
Outcome reportLines(Registry& registry, const Event& event);

}  // namespace engine
