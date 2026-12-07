#include "common.hpp"

using namespace std;
using namespace engine;

bool Repository::add_member(const Member& member) {
    if (members.count(member.id) != 0 || members.size() >= static_cast<size_t>(MAX_MEMBERS)) {
        return false;
    }
    members.emplace(member.id, member);
    return true;
}

Member* Repository::find_member(const string& id) {
    auto found = members.find(id);
    return found == members.end() ? nullptr : &found->second;
}

const Member* Repository::find_member(const string& id) const {
    auto found = members.find(id);
    return found == members.end() ? nullptr : &found->second;
}

bool Repository::remove_member(const string& id) {
    if (members.erase(id) == 0) {
        return false;
    }
    appointments.erase(
        remove_if(appointments.begin(), appointments.end(),
                  [&id](const Appointment& row) { return row.member_id == id; }),
        appointments.end());
    return true;
}

vector<Member> Repository::ordered_members() const {
    vector<string> keys;
    keys.reserve(members.size());
    for (const auto& item : members) {
        keys.push_back(item.first);
    }
    sort(keys.begin(), keys.end());
    vector<Member> ordered;
    ordered.reserve(keys.size());
    for (const string& key : keys) {
        ordered.push_back(members.at(key));
    }
    return ordered;
}

Appointment Repository::schedule(const string& member_id, const string& kind,
                                 int day, const string& title) {
    Appointment row;
    row.seq = next_appointment;
    row.member_id = member_id;
    row.kind = kind;
    row.day = day;
    row.title = title;
    next_appointment += 1;
    appointments.push_back(row);
    return row;
}

vector<Appointment> Repository::appointments_for(const string& member_id) const {
    vector<Appointment> rows;
    for (const Appointment& row : appointments) {
        if (row.member_id == member_id) {
            rows.push_back(row);
        }
    }
    sort(rows.begin(), rows.end(), [](const Appointment& left, const Appointment& right) {
        if (left.day != right.day) {
            return left.day < right.day;
        }
        return left.seq < right.seq;
    });
    return rows;
}

Snapshot Repository::snapshot() const {
    Snapshot saved;
    saved.members = members;
    saved.appointments = appointments;
    saved.next_appointment = next_appointment;
    return saved;
}

void Repository::restore(const Snapshot& saved) {
    members = saved.members;
    appointments = saved.appointments;
    next_appointment = saved.next_appointment;
}

size_t Repository::member_count() const {
    return members.size();
}
