#include "app.hpp"

using namespace std;

History::History()
{
    limit = 256;
    entries.clear();
}

int History::depth() const
{
    return static_cast<int>(entries.size());
}

void History::remember(const string &label, RouteStore &store)
{
    map<string, Route> saved = store.snapshot();
    entries.push_back(make_pair(label, saved));
    if (static_cast<int>(entries.size()) > limit) {
        entries.erase(entries.begin());
    }
}

string History::undo(RouteStore &store)
{
    if (entries.empty()) {
        return "";
    }
    pair<string, map<string, Route> > last = entries.back();
    entries.pop_back();
    store.restore(last.second);
    return last.first;
}

CommandResult undoCommand(History &history, RouteStore &store)
{
    string label = history.undo(store);
    if (label.empty()) {
        return CommandResult{false, "ERR UNDO_EMPTY"};
    }
    return CommandResult{true, "OK UNDO " + label};
}
