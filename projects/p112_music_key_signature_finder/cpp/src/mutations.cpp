#include "app.hpp"

using namespace std;

string add_session(Store &store, vector<JournalEntry> &history, int ident,
                   const vector<int> &notes) {
    if (store.has(ident)) {
        return "ID_EXISTS";
    }
    if (!store.insert(ident, notes)) {
        return "ID_EXISTS";
    }
    record(history, "ADD", ident, nullptr);
    return "";
}

string update_session(Store &store, vector<JournalEntry> &history, int ident,
                      const vector<int> &notes) {
    Session *session = store.get(ident);
    if (session == nullptr) {
        return "NO_ID";
    }
    vector<int> previous = session->notes;
    if (!store.update(ident, notes)) {
        return "NO_ID";
    }
    record(history, "UPDATE", ident, &previous);
    return "";
}

string delete_session(Store &store, vector<JournalEntry> &history, int ident) {
    vector<int> previous;
    if (!store.remove(ident, previous)) {
        return "NO_ID";
    }
    record(history, "DELETE", ident, &previous);
    return "";
}
