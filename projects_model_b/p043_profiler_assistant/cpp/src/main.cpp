#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> dispatch(const Request &request, Registry &registry, Journal &journal) {
    if (request.verb == Verb::Register) return ops_register(request, registry, journal);
    if (request.verb == Verb::Update) return ops_update(request, registry, journal);
    if (request.verb == Verb::Remove) return ops_remove(request, registry, journal);
    if (request.verb == Verb::Rollback) return ops_rollback(request, registry, journal);
    if (request.verb == Verb::Filter) return search_filter(registry, request);
    if (request.verb == Verb::Leaderboard) return search_leaderboard(registry, request);
    if (request.has_id) {
        Profile *record = registry_get(registry, request.id);
        if (record == nullptr) return {"ERR NOT_FOUND"};
        return metrics_profile_report(*record, registry);
    }
    return metrics_aggregate_report(registry);
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        Request request;
        string error;
        ParseKind kind = parse_request(line, request, error);
        if (kind == ParseKind::Blank) continue;
        if (kind == ParseKind::Invalid) {
            cout << "ERR " << error << "\n";
            continue;
        }
        if (request.verb == Verb::Exit || request.verb == Verb::Quit) {
            cout << "OK EXIT\n";
            break;
        }
        try {
            for (const string &output : dispatch(request, registry, journal)) {
                cout << output << "\n";
            }
        } catch (...) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
