#include "app.hpp"

using namespace std;

void canvasInit(Canvas &canvas) {
    canvas.width = 0;
    canvas.height = 0;
    canvas.elements.clear();
    canvas.order.clear();
    canvas.links.clear();
    canvas.linkCount = 0;
    canvas.nextLayer = 0;
}

bool canvasReady(const Canvas &canvas) {
    return canvas.width > 0 && canvas.height > 0;
}

void canvasReset(Canvas &canvas, int width, int height) {
    canvas.width = width;
    canvas.height = height;
    canvas.elements.clear();
    canvas.order.clear();
    canvas.links.clear();
    canvas.linkCount = 0;
    canvas.nextLayer = 0;
}

Element *findElement(Canvas &canvas, const string &id) {
    map<string, Element>::iterator it = canvas.elements.find(id);
    if (it == canvas.elements.end()) {
        return NULL;
    }
    return &it->second;
}

bool hasElement(const Canvas &canvas, const string &id) {
    return canvas.elements.find(id) != canvas.elements.end();
}

void insertElement(Canvas &canvas, const Element &elem) {
    canvas.elements[elem.id] = elem;
    canvas.order.push_back(elem.id);
    canvas.nextLayer += 1;
}

int countLinks(const map<string, map<string, bool> > &links) {
    int total = 0;
    map<string, map<string, bool> >::const_iterator it = links.begin();
    while (it != links.end()) {
        total += static_cast<int>(it->second.size());
        ++it;
    }
    return total;
}

int removeElement(Canvas &canvas, const string &id) {
    if (!hasElement(canvas, id)) {
        return 0;
    }
    canvas.elements.erase(id);
    vector<string> keep;
    for (size_t i = 0; i < canvas.order.size(); i++) {
        if (canvas.order[i] != id) {
            keep.push_back(canvas.order[i]);
        }
    }
    canvas.order = keep;
    int dropped = 0;
    map<string, map<string, bool> >::iterator it = canvas.links.begin();
    while (it != canvas.links.end()) {
        map<string, bool> &targets = it->second;
        map<string, bool>::iterator inner = targets.begin();
        while (inner != targets.end()) {
            if (it->first == id || inner->first == id) {
                inner = targets.erase(inner);
                dropped += 1;
            } else {
                ++inner;
            }
        }
        if (targets.size() == 0) {
            it = canvas.links.erase(it);
        } else {
            ++it;
        }
    }
    canvas.linkCount = countLinks(canvas.links);
    return dropped;
}

bool addLink(Canvas &canvas, const string &src, const string &dst) {
    map<string, bool> &targets = canvas.links[src];
    if (targets.find(dst) != targets.end()) {
        return false;
    }
    targets[dst] = true;
    canvas.linkCount += 1;
    return true;
}

bool hasLink(const Canvas &canvas, const string &src, const string &dst) {
    map<string, map<string, bool> >::const_iterator it = canvas.links.find(src);
    if (it == canvas.links.end()) {
        return false;
    }
    return it->second.find(dst) != it->second.end();
}

int outDegree(const Canvas &canvas, const string &id) {
    map<string, map<string, bool> >::const_iterator it = canvas.links.find(id);
    if (it == canvas.links.end()) {
        return 0;
    }
    return static_cast<int>(it->second.size());
}

int inDegree(const Canvas &canvas, const string &id) {
    int total = 0;
    map<string, map<string, bool> >::const_iterator it = canvas.links.begin();
    while (it != canvas.links.end()) {
        if (it->second.find(id) != it->second.end()) {
            total += 1;
        }
        ++it;
    }
    return total;
}
