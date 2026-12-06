#include "app.hpp"

using namespace std;

namespace {

const char *OP_NAMES[3] = {"CREATE", "DELETE", "UPDATE"};

} // namespace

void recordAction(User &user, const Action &action) {
    user.hist.push_back(action);
    if (static_cast<int>(user.hist.size()) > MAX_HIST) {
        user.hist.erase(user.hist.begin());
    }
}

bool revertAction(User &user, const Action &action) {
    if (action.kind == KIND_CREATE) {
        int index = user.indexOf(action.lid);
        if (index >= 0) {
            user.logs.erase(user.logs.begin() + index);
        }
        return true;
    }
    if (action.kind == KIND_DELETE) {
        if (!action.hasSnap) {
            return false;
        }
        user.logs.push_back(action.snap);
        return true;
    }
    Log *log = user.findLog(action.lid);
    if (log == nullptr || !action.hasSnap) {
        return false;
    }
    if (action.field == FIELD_DATE) {
        log->date = action.snap.date;
    } else {
        writeField(*log, action.field, readField(action.snap, action.field));
    }
    return true;
}

void handleUndo(World &world, const vector<string> &toks) {
    if (toks.size() != 2) {
        cout << "ERR SYNTAX\n";
        return;
    }
    User *user = world.findUser(toks[1]);
    if (user == nullptr) {
        cout << "ERR NOENT\n";
        return;
    }
    if (user->hist.empty()) {
        cout << "ERR EMPTY\n";
        return;
    }
    Action action = user->hist.back();
    user->hist.pop_back();
    if (!revertAction(*user, action)) {
        cout << "ERR EMPTY\n";
        return;
    }
    cout << "OK UNDO " << OP_NAMES[action.kind - 1] << "\n";
}
