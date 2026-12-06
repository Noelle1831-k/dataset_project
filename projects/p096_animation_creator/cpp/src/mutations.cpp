#include "app.hpp"

using namespace std;

string cmdDef(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    if (!isDigitToken(args[0])) {
        return "ERR TYPE";
    }
    int id = 0;
    if (!parseId(args[0], id)) {
        return "ERR ID";
    }
    if (!validName(args[1])) {
        return "ERR NAME";
    }
    if (kindCode(args[2]) < 0) {
        return "ERR KIND";
    }
    if (storeFind(store, id) != NULL) {
        return "ERR DUP";
    }
    Track track;
    track.id = id;
    track.name = args[1];
    track.kind = args[2];
    if (!storeAdd(store, track)) {
        return "ERR FULL";
    }
    UndoAction action;
    action.op = 0;
    action.id = id;
    action.frame = 0;
    historyRecord(history, action);
    return "OK DEF " + to_string(id);
}

string cmdKey(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 5) {
        return "ERR ARG";
    }
    for (int i = 0; i < 4; i++) {
        if (!isDigitToken(args[i])) {
            return "ERR TYPE";
        }
    }
    int id = 0;
    long long frame = 0;
    long long x = 0;
    long long y = 0;
    if (!parseId(args[0], id)) {
        return "ERR ID";
    }
    if (!parseFrame(args[1], frame)) {
        return "ERR FRAME";
    }
    if (!parseCoord(args[2], x) || !parseCoord(args[3], y)) {
        return "ERR RANGE";
    }
    int ease = easeCode(args[4]);
    if (ease < 0) {
        return "ERR EASE";
    }
    Track *track = storeFind(store, id);
    if (track == NULL) {
        return "ERR NOTFOUND";
    }
    int count = (int)track->frames.size();
    if (count >= MAX_KEYS) {
        return "ERR FULL";
    }
    if (!keyInsert(*track, frame, x, y, ease)) {
        return "ERR FRAME";
    }
    UndoAction action;
    action.op = 1;
    action.id = id;
    action.frame = frame;
    historyRecord(history, action);
    ostringstream out;
    out << "OK KEY " << id << " " << frame << " " << (count + 1);
    return out.str();
}

string cmdDel(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    if (!isDigitToken(args[0])) {
        return "ERR TYPE";
    }
    int id = 0;
    if (!parseId(args[0], id)) {
        return "ERR ID";
    }
    int index = storeFindIndex(store, id);
    if (index < 0) {
        return "ERR NOTFOUND";
    }
    Track track;
    if (!storeRemoveAt(store, index, track)) {
        return "ERR NOTFOUND";
    }
    UndoAction action;
    action.op = 2;
    action.id = id;
    action.frame = 0;
    action.snapshot = track;
    historyRecord(history, action);
    ostringstream out;
    out << "OK DEL " << id << " " << (int)track.frames.size();
    return out.str();
}
