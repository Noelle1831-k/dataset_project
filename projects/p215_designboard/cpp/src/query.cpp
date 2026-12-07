#include "app.hpp"

using namespace std;

static bool positionLess(const Canvas &canvas, const string &left, const string &right) {
    map<string, Element>::const_iterator le = canvas.elements.find(left);
    map<string, Element>::const_iterator re = canvas.elements.find(right);
    if (le->second.y != re->second.y) {
        return le->second.y < re->second.y;
    }
    if (le->second.x != re->second.x) {
        return le->second.x < re->second.x;
    }
    return left < right;
}

vector<string> querySortByPosition(const Canvas &canvas, const vector<string> &ids) {
    vector<string> result = ids;
    sort(result.begin(), result.end(), [&canvas](const string &left, const string &right) {
        return positionLess(canvas, left, right);
    });
    return result;
}

static vector<string> queryId(Canvas &canvas, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    Element *elem = findElement(canvas, args[0]);
    if (elem == NULL) {
        lines.push_back("ERR NO_ID");
        return lines;
    }
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "OK QUERY %s %s %d %d %d %d %d %d %d %d",
             elem->id.c_str(), elem->kind.c_str(), elem->x, elem->y, elem->w, elem->h,
             elem->style, elem->layer, outDegree(canvas, args[0]), inDegree(canvas, args[0]));
    lines.push_back(string(buffer));
    return lines;
}

static vector<string> queryBox(Canvas &canvas, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 4) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    long long bx = 0;
    long long by = 0;
    long long bw = 0;
    long long bh = 0;
    if (!parseBounded(args[0], 0, 5000, bx) || !parseBounded(args[1], 0, 5000, by)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    if (!parseBounded(args[2], 0, 5000, bw) || !parseBounded(args[3], 0, 5000, bh)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    vector<string> hits;
    map<string, Element>::iterator it = canvas.elements.begin();
    while (it != canvas.elements.end()) {
        if (insideBox(it->second, static_cast<int>(bx), static_cast<int>(by),
                      static_cast<int>(bw), static_cast<int>(bh))) {
            hits.push_back(it->first);
        }
        ++it;
    }
    vector<string> ordered = querySortByPosition(canvas, hits);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK QUERY %d", static_cast<int>(ordered.size()));
    lines.push_back(string(buffer));
    for (size_t i = 0; i < ordered.size(); i++) {
        Element *elem = findElement(canvas, ordered[i]);
        snprintf(buffer, sizeof(buffer), "%s %d %d", ordered[i].c_str(), elem->x, elem->y);
        lines.push_back(string(buffer));
    }
    return lines;
}

static vector<string> queryLayer(Canvas &canvas, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    long long layer = 0;
    if (!parseBounded(args[0], 0, 100000, layer)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    vector<string> hits;
    map<string, Element>::iterator it = canvas.elements.begin();
    while (it != canvas.elements.end()) {
        if (it->second.layer == static_cast<int>(layer)) {
            hits.push_back(it->first);
        }
        ++it;
    }
    sort(hits.begin(), hits.end());
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK QUERY %d", static_cast<int>(hits.size()));
    lines.push_back(string(buffer));
    for (size_t i = 0; i < hits.size(); i++) {
        lines.push_back(hits[i]);
    }
    return lines;
}

static vector<string> queryKind(Canvas &canvas, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    string kind;
    if (!parseKind(args[0], kind)) {
        lines.push_back("ERR BAD_KIND");
        return lines;
    }
    vector<string> hits;
    map<string, Element>::iterator it = canvas.elements.begin();
    while (it != canvas.elements.end()) {
        if (it->second.kind == kind) {
            hits.push_back(it->first);
        }
        ++it;
    }
    sort(hits.begin(), hits.end(), [&canvas](const string &left, const string &right) {
        int la = areaOf(canvas.elements.find(left)->second);
        int ra = areaOf(canvas.elements.find(right)->second);
        if (la != ra) {
            return la > ra;
        }
        return left < right;
    });
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK QUERY %d", static_cast<int>(hits.size()));
    lines.push_back(string(buffer));
    for (size_t i = 0; i < hits.size(); i++) {
        Element *elem = findElement(canvas, hits[i]);
        snprintf(buffer, sizeof(buffer), "%s %d", hits[i].c_str(), areaOf(*elem));
        lines.push_back(string(buffer));
    }
    return lines;
}

static vector<string> queryNear(Canvas &canvas, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 2) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    long long px = 0;
    long long py = 0;
    if (!parseBounded(args[0], 0, 5000, px) || !parseBounded(args[1], 0, 5000, py)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    vector<string> ids;
    vector<long long> dists;
    map<string, Element>::iterator it = canvas.elements.begin();
    while (it != canvas.elements.end()) {
        long long dist = squaredDistance(static_cast<int>(px), static_cast<int>(py), 0, 0,
                                         it->second.x, it->second.y, it->second.w,
                                         it->second.h);
        ids.push_back(it->first);
        dists.push_back(dist);
        ++it;
    }
    vector<size_t> order;
    for (size_t i = 0; i < ids.size(); i++) {
        order.push_back(i);
    }
    sort(order.begin(), order.end(), [&ids, &dists](size_t left, size_t right) {
        if (dists[left] != dists[right]) {
            return dists[left] < dists[right];
        }
        return ids[left] < ids[right];
    });
    size_t cap = 5;
    if (order.size() < cap) {
        cap = order.size();
    }
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK QUERY %d", static_cast<int>(cap));
    lines.push_back(string(buffer));
    size_t index = 0;
    while (index < cap) {
        snprintf(buffer, sizeof(buffer), "%s %lld", ids[order[index]].c_str(), dists[order[index]]);
        lines.push_back(string(buffer));
        index += 1;
    }
    return lines;
}

vector<string> queryDispatch(Canvas &canvas, const vector<string> &args) {
    vector<string> lines;
    if (args.size() == 0) {
        lines.push_back("ERR BAD_MODE");
        return lines;
    }
    string mode;
    for (size_t i = 0; i < args[0].size(); i++) {
        char ch = args[0][i];
        if (ch >= 'a' && ch <= 'z') {
            mode.push_back(static_cast<char>(ch - 'a' + 'A'));
        } else {
            mode.push_back(ch);
        }
    }
    vector<string> rest(args.begin() + 1, args.end());
    if (mode == "ID") {
        return queryId(canvas, rest);
    }
    if (mode == "BOX") {
        return queryBox(canvas, rest);
    }
    if (mode == "LAYER") {
        return queryLayer(canvas, rest);
    }
    if (mode == "KIND") {
        return queryKind(canvas, rest);
    }
    if (mode == "NEAR") {
        return queryNear(canvas, rest);
    }
    lines.push_back("ERR BAD_MODE");
    return lines;
}
