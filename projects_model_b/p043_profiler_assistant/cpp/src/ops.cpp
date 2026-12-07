#include "common.hpp"

namespace engine {
using namespace std;

vector<string> ops_register(const Request &request, Registry &registry, Journal &journal) {
    Profile profile = make_profile(request);
    if (!registry_register(registry, profile)) return {"ERR DUPLICATE"};
    journal_record_register(journal, profile.id);
    vector<string> lines{"OK REGISTER id=" + profile.id};
    string alert = alert_line(profile);
    if (!alert.empty()) lines.push_back(alert);
    return lines;
}

vector<string> ops_update(const Request &request, Registry &registry, Journal &journal) {
    Profile *current = registry_get(registry, request.id);
    if (current == nullptr) return {"ERR NOT_FOUND"};
    Profile before = *current;
    Profile after = profile_with_metric(before, request.field, request.value);
    registry_replace(registry, after);
    journal_record_update(journal, before);
    ostringstream out;
    out << "OK UPDATE id=" << after.id << " " << request.field << "=" << request.value;
    vector<string> lines{out.str()};
    string alert = alert_line(after);
    if (!alert.empty()) lines.push_back(alert);
    return lines;
}

vector<string> ops_remove(const Request &request, Registry &registry, Journal &journal) {
    Profile removed;
    if (!registry_remove(registry, request.id, removed)) return {"ERR NOT_FOUND"};
    journal_record_remove(journal, removed);
    return {"OK REMOVE id=" + removed.id};
}

vector<string> ops_rollback(const Request &request, Registry &registry, Journal &journal) {
    int undone = journal_undo(journal, registry, static_cast<int>(request.steps));
    ostringstream out;
    out << "OK ROLLBACK undone=" << undone
        << " remaining=" << journal_remaining(journal);
    return {out.str()};
}

}  // namespace engine
