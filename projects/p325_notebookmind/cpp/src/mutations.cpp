#include "app.hpp"

using namespace std;

static bool changeIdea(Idea &idea, const string &field, const string &value) {
    int parsed = 0;
    if (field == "page") {
        if (!parseStrict(value, 1, 999, parsed)) {
            return false;
        }
        idea.page = parsed;
    } else if (field == "kind") {
        idea.kind = value;
    } else if (field == "color") {
        idea.color = value;
    } else if (field == "label") {
        idea.label = value;
    } else if (field == "weight") {
        if (!parseStrict(value, 1, 100, parsed)) {
            return false;
        }
        idea.weight = parsed;
    } else {
        return false;
    }
    return true;
}

void remember(Store &store, const HistoryEntry &entry) {
    while (static_cast<int>(store.history.size()) >= HISTORY_CAP) {
        store.history.erase(store.history.begin());
    }
    store.history.push_back(entry);
}

string doCreate(Store &store, int ideaId, int page, const string &kind,
                const string &color, const string &label, int weight) {
    string result = createIdea(store, ideaId, page, kind, color, label, weight);
    if (result.rfind("OK", 0) != 0) {
        return result;
    }
    HistoryEntry entry;
    entry.action = "CREATE";
    entry.idea = *findIdea(store, ideaId);
    remember(store, entry);
    return result;
}

string doUpdate(Store &store, int ideaId, const string &field, const string &value) {
    Idea *idea = findIdea(store, ideaId);
    if (idea == nullptr) {
        return "ERR NO_ID";
    }
    Idea old = *idea;
    if (!changeIdea(*idea, field, value)) {
        return "ERR FIELD";
    }
    HistoryEntry entry;
    entry.action = "UPDATE";
    entry.old = old;
    remember(store, entry);
    return "OK UPDATE " + to_string(ideaId) + " " + field;
}

string doDelete(Store &store, int ideaId) {
    Idea removed;
    if (!removeIdea(store, ideaId, removed)) {
        return "ERR NO_ID";
    }
    HistoryEntry entry;
    entry.action = "DELETE";
    entry.idea = removed;
    remember(store, entry);
    return "OK DELETE " + to_string(ideaId);
}

string doLink(Store &store, int left, int right, int strength) {
    if (!hasIdea(store, left) || !hasIdea(store, right)) {
        return "ERR NO_ID";
    }
    if (left == right) {
        return "ERR SELF";
    }
    int oldStrength = linkStrength(store, left, right);
    int prior = 0;
    if (!addLink(store, left, right, strength, prior)) {
        return "ERR CAP";
    }
    HistoryEntry entry;
    entry.action = "LINK";
    entry.left = left;
    entry.right = right;
    entry.oldStrength = oldStrength;
    entry.existed = oldStrength >= 0;
    remember(store, entry);
    return "OK LINK " + to_string(left) + " " + to_string(right) + " " + to_string(strength);
}
