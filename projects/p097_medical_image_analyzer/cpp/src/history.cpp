#include "app.hpp"

namespace app {

int undo_depth(const Store &store) {
    return static_cast<int>(store.undo.size());
}

bool undo_last(Store &store) {
    if (store.undo.empty()) {
        return false;
    }
    Frame frame = store.undo.back();
    store.undo.pop_back();
    if (frame.kind == "uncreate") {
        return store.remove_lesion(frame.lid);
    }
    if (frame.kind == "undelete") {
        Lesion lesion = frame.snap;
        lesion.recompute();
        store.add_lesion(lesion);
        return true;
    }
    if (frame.kind == "restore") {
        std::map<std::string, Lesion>::iterator it = store.lesions.find(frame.snap.lid);
        if (it == store.lesions.end()) {
            return false;
        }
        it->second.area = frame.snap.area;
        it->second.contrast = frame.snap.contrast;
        it->second.margin = frame.snap.margin;
        it->second.count = frame.snap.count;
        it->second.recompute();
        return true;
    }
    return false;
}

std::string cmd_undo(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    int count = 0;
    if (!parse_int(args[0], count)) {
        return "ERR ARG";
    }
    if (count < 1) {
        return "ERR RANGE";
    }
    int reverted = 0;
    while (reverted < count && undo_depth(store) > 0) {
        if (!undo_last(store)) {
            break;
        }
        reverted += 1;
    }
    if (reverted == 0) {
        return "UNDO 0 none";
    }
    std::string status = (reverted == count) ? "ok" : "partial";
    return "UNDO " + std::to_string(reverted) + " " + status;
}

int rollback_to(Store &store, int mark_value) {
    int reverted = 0;
    while (undo_depth(store) > mark_value) {
        if (!undo_last(store)) {
            break;
        }
        reverted += 1;
    }
    return reverted;
}

}  // namespace app
