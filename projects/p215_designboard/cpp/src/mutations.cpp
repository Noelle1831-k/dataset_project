#include "app.hpp"

using namespace std;

string cmdCanvas(Canvas &canvas, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR BAD_ARG";
    }
    long long width = 0;
    long long height = 0;
    if (!parseBounded(args[0], 1, 5000, width) || !parseBounded(args[1], 1, 5000, height)) {
        return "ERR BAD_ARG";
    }
    canvasReset(canvas, static_cast<int>(width), static_cast<int>(height));
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK CANVAS %lld %lld", width, height);
    return string(buffer);
}

string cmdAdd(Canvas &canvas, const vector<string> &args) {
    if (!canvasReady(canvas)) {
        return "ERR NO_CANVAS";
    }
    if (args.size() != 6) {
        return "ERR BAD_ARG";
    }
    if (!isIdent(args[0])) {
        return "ERR BAD_ARG";
    }
    string kind;
    if (!parseKind(args[1], kind)) {
        return "ERR BAD_KIND";
    }
    long long x = 0;
    long long y = 0;
    long long w = 0;
    long long h = 0;
    if (!parseBounded(args[2], 0, 5000, x) || !parseBounded(args[3], 0, 5000, y)) {
        return "ERR BAD_ARG";
    }
    if (!parseBounded(args[4], 1, 5000, w) || !parseBounded(args[5], 1, 5000, h)) {
        return "ERR BAD_ARG";
    }
    if (hasElement(canvas, args[0])) {
        return "ERR DUP_ID";
    }
    if (x + w > canvas.width || y + h > canvas.height) {
        return "ERR OUT_OF_BOUNDS";
    }
    Element elem;
    elem.id = args[0];
    elem.kind = kind;
    elem.x = static_cast<int>(x);
    elem.y = static_cast<int>(y);
    elem.w = static_cast<int>(w);
    elem.h = static_cast<int>(h);
    elem.style = 0;
    elem.layer = canvas.nextLayer;
    int layer = canvas.nextLayer;
    insertElement(canvas, elem);
    char buffer[96];
    snprintf(buffer, sizeof(buffer), "OK ADD %s %d", elem.id.c_str(), layer);
    return string(buffer);
}

string cmdMove(Canvas &canvas, const vector<string> &args) {
    if (!canvasReady(canvas)) {
        return "ERR NO_CANVAS";
    }
    if (args.size() != 3) {
        return "ERR BAD_ARG";
    }
    long long dx = 0;
    long long dy = 0;
    if (!parseInteger(args[1], dx) || !parseInteger(args[2], dy)) {
        return "ERR BAD_ARG";
    }
    Element *elem = findElement(canvas, args[0]);
    if (elem == NULL) {
        return "ERR NO_ID";
    }
    long long nx = static_cast<long long>(elem->x) + dx;
    long long ny = static_cast<long long>(elem->y) + dy;
    if (nx < 0 || ny < 0) {
        return "ERR OUT_OF_BOUNDS";
    }
    if (nx + elem->w > canvas.width || ny + elem->h > canvas.height) {
        return "ERR OUT_OF_BOUNDS";
    }
    elem->x = static_cast<int>(nx);
    elem->y = static_cast<int>(ny);
    char buffer[96];
    snprintf(buffer, sizeof(buffer), "OK MOVE %s %d %d", elem->id.c_str(), elem->x, elem->y);
    return string(buffer);
}

string cmdStyle(Canvas &canvas, const vector<string> &args) {
    if (!canvasReady(canvas)) {
        return "ERR NO_CANVAS";
    }
    if (args.size() != 2) {
        return "ERR BAD_ARG";
    }
    long long value = 0;
    if (!parseBounded(args[1], 0, 9, value)) {
        return "ERR BAD_ARG";
    }
    Element *elem = findElement(canvas, args[0]);
    if (elem == NULL) {
        return "ERR NO_ID";
    }
    elem->style = static_cast<int>(value);
    char buffer[96];
    snprintf(buffer, sizeof(buffer), "OK STYLE %s %d", elem->id.c_str(), elem->style);
    return string(buffer);
}

string cmdLink(Canvas &canvas, const vector<string> &args) {
    if (!canvasReady(canvas)) {
        return "ERR NO_CANVAS";
    }
    if (args.size() != 2) {
        return "ERR BAD_ARG";
    }
    if (!hasElement(canvas, args[0]) || !hasElement(canvas, args[1])) {
        return "ERR NO_ID";
    }
    if (args[0] == args[1]) {
        return "ERR SELF_LINK";
    }
    if (hasLink(canvas, args[0], args[1])) {
        return "ERR DUP_LINK";
    }
    addLink(canvas, args[0], args[1]);
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "OK LINK %s %s %d", args[0].c_str(), args[1].c_str(),
             canvas.linkCount);
    return string(buffer);
}

string cmdDel(Canvas &canvas, const vector<string> &args) {
    if (!canvasReady(canvas)) {
        return "ERR NO_CANVAS";
    }
    if (args.size() != 1) {
        return "ERR BAD_ARG";
    }
    if (!hasElement(canvas, args[0])) {
        return "ERR NO_ID";
    }
    int dropped = removeElement(canvas, args[0]);
    char buffer[96];
    snprintf(buffer, sizeof(buffer), "OK DEL %s %d", args[0].c_str(), dropped);
    return string(buffer);
}
