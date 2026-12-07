#include "app.hpp"

using namespace std;

bool rankLess(const Canvas &canvas, const string &left, const string &right) {
    map<string, Element>::const_iterator le = canvas.elements.find(left);
    map<string, Element>::const_iterator re = canvas.elements.find(right);
    int la = areaOf(le->second);
    int ra = areaOf(re->second);
    if (la != ra) {
        return la > ra;
    }
    if (le->second.style != re->second.style) {
        return le->second.style > re->second.style;
    }
    return left < right;
}

vector<string> rankAll(const Canvas &canvas) {
    vector<string> ids;
    map<string, Element>::const_iterator it = canvas.elements.begin();
    while (it != canvas.elements.end()) {
        ids.push_back(it->first);
        ++it;
    }
    sort(ids.begin(), ids.end(), [&canvas](const string &left, const string &right) {
        return rankLess(canvas, left, right);
    });
    return ids;
}

vector<string> cmdRank(Canvas &canvas, const vector<string> &args) {
    vector<string> lines;
    if (!canvasReady(canvas)) {
        lines.push_back("ERR NO_CANVAS");
        return lines;
    }
    if (args.size() != 1) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    long long k = 0;
    if (!parseBounded(args[0], 0, 100, k)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    vector<string> ordered = rankAll(canvas);
    size_t emit = static_cast<size_t>(k);
    if (ordered.size() < emit) {
        emit = ordered.size();
    }
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK RANK %d", static_cast<int>(emit));
    lines.push_back(string(buffer));
    size_t index = 0;
    while (index < emit) {
        Element *elem = findElement(canvas, ordered[index]);
        snprintf(buffer, sizeof(buffer), "%s %d %d", ordered[index].c_str(), areaOf(*elem),
                 elem->style);
        lines.push_back(string(buffer));
        index += 1;
    }
    return lines;
}

vector<string> topArea(const Canvas &canvas, int limit) {
    vector<string> empty;
    if (limit <= 0) {
        return empty;
    }
    vector<string> ordered = rankAll(canvas);
    size_t cap = static_cast<size_t>(limit);
    if (ordered.size() < cap) {
        cap = ordered.size();
    }
    return vector<string>(ordered.begin(), ordered.begin() + cap);
}

string bestStyle(const Canvas &canvas) {
    vector<string> ids;
    map<string, Element>::const_iterator it = canvas.elements.begin();
    while (it != canvas.elements.end()) {
        ids.push_back(it->first);
        ++it;
    }
    if (ids.size() == 0) {
        return "";
    }
    sort(ids.begin(), ids.end(), [&canvas](const string &left, const string &right) {
        map<string, Element>::const_iterator le = canvas.elements.find(left);
        map<string, Element>::const_iterator re = canvas.elements.find(right);
        if (le->second.style != re->second.style) {
            return le->second.style > re->second.style;
        }
        int la = areaOf(le->second);
        int ra = areaOf(re->second);
        if (la != ra) {
            return la < ra;
        }
        return left < right;
    });
    return ids[0];
}
