#ifndef FAMILY_HEALTH_COMMON_HPP
#define FAMILY_HEALTH_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

constexpr int ROLE_ADULT = 0;
constexpr int ROLE_CHILD = 1;
constexpr int ROLE_SENIOR = 2;
constexpr int MAX_MEMBERS = 256;
constexpr int MAX_JOURNAL = 512;

struct Member {
    std::string id;
    std::string name;
    int age = 0;
    int role = ROLE_ADULT;
    i64 weight10 = 0;
    int height_cm = 0;
    i64 goal = 8000;
    int bp_sys = -1;
    int bp_dia = -1;
    int steps = -1;
    int logs = 0;
};

struct Appointment {
    int seq = 0;
    std::string member_id;
    std::string kind;
    int day = 0;
    std::string title;
};

struct Snapshot {
    std::unordered_map<std::string, Member> members;
    std::vector<Appointment> appointments;
    int next_appointment = 1;
};

struct JournalEntry {
    std::string label;
    Snapshot snapshot;
};

struct Repository {
    std::unordered_map<std::string, Member> members;
    std::vector<Appointment> appointments;
    int next_appointment = 1;

    bool add_member(const Member& member);
    Member* find_member(const std::string& id);
    const Member* find_member(const std::string& id) const;
    bool remove_member(const std::string& id);
    std::vector<Member> ordered_members() const;
    Appointment schedule(const std::string& member_id, const std::string& kind,
                         int day, const std::string& title);
    std::vector<Appointment> appointments_for(const std::string& member_id) const;
    Snapshot snapshot() const;
    void restore(const Snapshot& saved);
    std::size_t member_count() const;
};

class JournalLog {
public:
    void record(const std::string& label, const Snapshot& snapshot);
    bool undo(int steps, std::string& label, Snapshot& restored);
    std::size_t depth() const;
    std::string last_label() const;

private:
    std::vector<JournalEntry> entries_;
    std::size_t total_records_ = 0;
};

class OperationEngine {
public:
    OperationEngine(Repository& repository, JournalLog& journal);
    std::string handle_register(const Args& args);
    std::string handle_update(const Args& args);
    std::string handle_remove(const Args& args);
    std::string handle_log(const Args& args);
    std::string handle_schedule(const Args& args);
    std::string handle_rollback(const Args& args);
    Repository& repository();

private:
    Repository& repo_;
    JournalLog& journal_;
};

void tokenize_line(const std::string& line, std::vector<std::string>& tokens);
bool decode_args(const std::vector<std::string>& tokens, Args& args);
bool parse_int(const std::string& text, int low, int high, int& value);
bool parse_decimal10(const std::string& text, int low, int high, i64& value);
bool valid_id(const std::string& text);
bool valid_name(const std::string& text);
bool exact_keys(const Args& args, const std::vector<std::string>& required,
                const std::vector<std::string>& optional = {});

int role_from_text(const std::string& text);
std::string role_name(int role);

bool profile_is_valid(const Member& member);

i64 bmi_tenths(const Member& member);
int health_score(const Member& member);
i64 metric_value(const Member& member, const std::string& metric);
std::string format_tenths(i64 value);
std::string rank_line(int position, const Member& member, const std::string& metric);
std::string member_report(const Member& member, std::size_t appointments, int next_day);
std::string summary_line(const std::vector<Member>& members);

std::vector<Member> filter_members(const std::vector<Member>& members,
                                   int role, int minimum, int maximum);
std::vector<Member> leaderboard(const std::vector<Member>& members,
                                const std::string& metric, int top);
int next_appointment(const Repository& repository, const std::string& member_id);

}  // namespace engine

#endif
