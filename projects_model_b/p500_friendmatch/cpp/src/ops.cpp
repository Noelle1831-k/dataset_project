#include "common.hpp"
using namespace std;
namespace engine {
Status Engine::register_profile(const string& pid, int age, const string& city, const vector<string>& interests) {
    if (registry_.find(pid) != nullptr) return Status::Duplicate;
    Profile profile;
    try { profile = build_profile(pid, age, city, interests); }
    catch (const LexError&) { return Status::BadArg; }
    registry_.add(profile);
    journal_.record("REGISTER", pid, nullptr);
    return Status::Ok;
}
Status Engine::update_profile(const string& pid, int age, const string& city, const vector<string>& interests) {
    Profile* current = registry_.find(pid);
    if (current == nullptr) return Status::NotFound;
    Profile profile;
    try { profile = build_profile(pid, age, city, interests); }
    catch (const LexError&) { return Status::BadArg; }
    journal_.record("UPDATE", pid, current);
    registry_.replace(profile);
    return Status::Ok;
}
Status Engine::remove_profile(const string& pid) {
    Profile* current = registry_.find(pid);
    if (current == nullptr || current->status != "ACTIVE") return Status::NotFound;
    journal_.record("REMOVE", pid, current);
    registry_.remove(pid);
    return Status::Ok;
}
Status Engine::rollback(int steps, int& applied, int& remaining) {
    if (steps > journal_.depth()) return Status::Empty;
    JournalEntry entry;
    for (int index = 0; index < steps; ++index) {
        if (journal_.pop(entry)) {
            if (entry.has_before) registry_.replace(entry.before);
            else registry_.remove(entry.pid);
        }
    }
    applied = steps;
    remaining = journal_.depth();
    return Status::Ok;
}
}
