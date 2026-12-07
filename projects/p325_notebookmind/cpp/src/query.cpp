#include "app.hpp"

using namespace std;

vector<Idea> ideasOnPage(const Store &store, int page) {
    vector<Idea> result;
    for (map<int, Idea>::const_iterator it = store.ideas.begin(); it != store.ideas.end(); ++it) {
        if (page == 0 || it->second.page == page) {
            result.push_back(it->second);
        }
    }
    return result;
}

bool matchesText(const Idea &idea, const string &text) {
    if (idea.label.find(text) != string::npos) {
        return true;
    }
    if (idea.color.find(text) != string::npos) {
        return true;
    }
    return idea.kind.find(text) != string::npos;
}

vector<Idea> findMatches(const Store &store, int page, const string &text) {
    vector<Idea> result;
    vector<Idea> candidates = ideasOnPage(store, page);
    for (const Idea &idea : candidates) {
        if (matchesText(idea, text)) {
            result.push_back(idea);
        }
    }
    return result;
}

int inboundStrength(const Store &store, int ideaId) {
    int total = 0;
    for (const Link &link : store.links) {
        if (link.right != ideaId) {
            continue;
        }
        if (!hasIdea(store, link.left)) {
            continue;
        }
        total += link.strength;
    }
    return total;
}

int activeLinks(const Store &store) {
    int count = 0;
    for (const Link &link : store.links) {
        if (hasIdea(store, link.left) && hasIdea(store, link.right)) {
            count += 1;
        }
    }
    return count;
}
