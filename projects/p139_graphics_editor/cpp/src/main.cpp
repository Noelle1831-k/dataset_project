#include "app.hpp"

#include <functional>
#include <iostream>

using namespace std;
using namespace gfx;

static const char *KNOWN_VERBS[] = {
    "LAYER", "CROP", "RESIZE", "ROTATE", "ADJUST", "ANNOTATE", "FILTER",
    "UNDO", "SHOW", "QUERY", "RANK", "STATS"
};

static bool isKnownVerb(const string &verb) {
    for (size_t i = 0; i < sizeof(KNOWN_VERBS) / sizeof(KNOWN_VERBS[0]); ++i) {
        if (verb == KNOWN_VERBS[i]) {
            return true;
        }
    }
    return false;
}

static string guarded(History &history, const function<string()> &fn) {
    history.push();
    string err = fn();
    if (!err.empty()) {
        history.drop();
    }
    return err;
}

static string handleShow(Store &store, const string &ident) {
    const Layer *layer = store.get(ident);
    if (layer == 0) {
        return "NOENT";
    }
    cout << "SHOW " << fullFields(*layer) << "\n";
    return "";
}

static string handleQuery(Store &store, const string &tag, const string &prefix) {
    vector<Layer> rows = selectLayers(store, tag, prefix);
    cout << "QUERY " << rows.size() << "\n";
    for (size_t i = 0; i < rows.size(); ++i) {
        cout << "row " << rowFields(rows[i]) << "\n";
    }
    return "";
}

static string handleRank(Store &store, const string &kTok) {
    long long k = 0;
    if (!parseIntStrict(kTok, k)) {
        return "BADARGS";
    }
    vector<Layer> ranked = topK(store, k);
    cout << "RANK " << ranked.size() << "\n";
    for (size_t i = 0; i < ranked.size(); ++i) {
        cout << "row " << rankRow(ranked[i]) << "\n";
    }
    return "";
}

static string dispatch(Store &store, History &history, const vector<string> &parts) {
    const string &verb = parts[0];
    if (verb == "SHOW" && parts.size() == 2) {
        return handleShow(store, parts[1]);
    }
    if (verb == "QUERY" && parts.size() == 3) {
        return handleQuery(store, parts[1], parts[2]);
    }
    if (verb == "RANK" && parts.size() == 2) {
        return handleRank(store, parts[1]);
    }
    if (verb == "STATS" && parts.size() == 1) {
        cout << statsRow(store) << "\n";
        return "";
    }
    if (verb == "UNDO" && parts.size() == 1) {
        if (!history.undo()) {
            return "EMPTY";
        }
        return "";
    }
    vector<string> args;
    if (verb == "LAYER" && splitRow(parts, 3, args)) {
        return guarded(history, [&store, args]() {
            return makeLayer(store, args[0], args[1], args[2]);
        });
    }
    if (verb == "CROP" && splitRow(parts, 5, args)) {
        return guarded(history, [&store, args]() {
            return cropLayer(store, args[0], args[1], args[2], args[3], args[4]);
        });
    }
    if (verb == "RESIZE" && splitRow(parts, 3, args)) {
        return guarded(history, [&store, args]() {
            return resizeLayer(store, args[0], args[1], args[2]);
        });
    }
    if (verb == "ROTATE" && parts.size() == 3) {
        string ident = parts[1];
        string deg = parts[2];
        return guarded(history, [&store, ident, deg]() {
            return rotateLayer(store, ident, deg);
        });
    }
    if (verb == "ADJUST" && parts.size() == 4) {
        string ident = parts[1];
        string field = parts[2];
        string delta = parts[3];
        return guarded(history, [&store, ident, field, delta]() {
            return adjustLayer(store, ident, field, delta);
        });
    }
    if (verb == "ANNOTATE" && parts.size() == 5) {
        string ident = parts[1];
        string tag = parts[2];
        string font = parts[3];
        string shape = parts[4];
        return guarded(history, [&store, ident, tag, font, shape]() {
            return annotateLayer(store, ident, tag, font, shape);
        });
    }
    if (verb == "FILTER" && parts.size() == 3) {
        string ident = parts[1];
        string kind = parts[2];
        return guarded(history, [&store, ident, kind]() {
            return applyFilter(store, ident, kind);
        });
    }
    if (isKnownVerb(verb)) {
        return "BADARGS";
    }
    return "UNKNOWN";
}

int main(void) {
    Store store;
    History history(&store);
    string line;
    while (getline(cin, line)) {
        vector<string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        if (parts[0] == "EOF" || parts[0] == "QUIT") {
            if (parts.size() == 1) {
                break;
            }
        }
        string err = dispatch(store, history, parts);
        if (!err.empty()) {
            cout << "ERR " << err << "\n";
        }
    }
    return 0;
}
