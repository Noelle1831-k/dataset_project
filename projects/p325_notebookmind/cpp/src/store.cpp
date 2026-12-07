#include "app.hpp"

using namespace std;

Store makeStore() {
    Store store;
    return store;
}

bool hasIdea(const Store &store, int ideaId) {
    return store.ideas.find(ideaId) != store.ideas.end();
}

Idea *findIdea(Store &store, int ideaId) {
    map<int, Idea>::iterator it = store.ideas.find(ideaId);
    if (it == store.ideas.end()) {
        return nullptr;
    }
    return &(it->second);
}

const Idea *findIdea(const Store &store, int ideaId) {
    map<int, Idea>::const_iterator it = store.ideas.find(ideaId);
    if (it == store.ideas.end()) {
        return nullptr;
    }
    return &(it->second);
}

string createIdea(Store &store, int ideaId, int page, const string &kind,
                  const string &color, const string &label, int weight) {
    if (store.seen.find(ideaId) != store.seen.end()) {
        return "ERR DUP_ID";
    }
    if (static_cast<int>(store.ideas.size()) >= IDEA_CAP) {
        return "ERR CAP";
    }
    Idea idea;
    idea.id = ideaId;
    idea.page = page;
    idea.kind = kind;
    idea.color = color;
    idea.label = label;
    idea.weight = weight;
    store.seen.insert(ideaId);
    store.ideas[ideaId] = idea;
    return "OK CREATE " + to_string(ideaId);
}

bool removeIdea(Store &store, int ideaId, Idea &removed) {
    map<int, Idea>::iterator it = store.ideas.find(ideaId);
    if (it == store.ideas.end()) {
        return false;
    }
    removed = it->second;
    store.ideas.erase(it);
    return true;
}

void restoreIdea(Store &store, const Idea &idea) {
    store.seen.insert(idea.id);
    store.ideas[idea.id] = idea;
}

int findLinkIndex(const Store &store, int left, int right) {
    for (size_t i = 0; i < store.links.size(); i += 1) {
        if (store.links[i].left == left && store.links[i].right == right) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int linkStrength(const Store &store, int left, int right) {
    int index = findLinkIndex(store, left, right);
    if (index < 0) {
        return -1;
    }
    return store.links[static_cast<size_t>(index)].strength;
}

bool addLink(Store &store, int left, int right, int strength, int &oldStrength) {
    oldStrength = -1;
    int index = findLinkIndex(store, left, right);
    if (index >= 0) {
        oldStrength = store.links[static_cast<size_t>(index)].strength;
        store.links[static_cast<size_t>(index)].strength = strength;
        return true;
    }
    if (static_cast<int>(store.links.size()) >= LINK_CAP) {
        return false;
    }
    Link link;
    link.left = left;
    link.right = right;
    link.strength = strength;
    store.links.push_back(link);
    return true;
}

void removeLink(Store &store, int left, int right) {
    int index = findLinkIndex(store, left, right);
    if (index >= 0) {
        store.links.erase(store.links.begin() + index);
    }
}

void setLink(Store &store, int left, int right, int strength) {
    int index = findLinkIndex(store, left, right);
    if (index >= 0) {
        store.links[static_cast<size_t>(index)].strength = strength;
    }
}
