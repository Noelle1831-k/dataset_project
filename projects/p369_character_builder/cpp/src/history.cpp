#include "app.hpp"

Frame::Frame() {
    prev = 0;
    count = 0;
    pos = 0;
    has_snap = false;
}

void History::clear() {
    frames.clear();
}

void History::push(const Frame &frame) {
    frames.push_back(frame);
}

bool History::empty() const {
    return frames.empty();
}

bool History::undo(Store &store, std::string &op_out) {
    if (frames.empty()) {
        return false;
    }
    Frame frame = frames.back();
    frames.pop_back();
    op_out = frame.op;
    if (frame.op == "CREATE") {
        store.remove(frame.cid, NULL);
        return true;
    }
    if (frame.op == "DEL") {
        if (frame.has_snap) {
            store.insert_at(frame.pos, frame.snap);
        }
        return true;
    }
    Character *ch = store.lookup(frame.cid);
    if (ch == NULL) {
        return true;
    }
    if (frame.op == "SET") {
        int idx = attr_index(frame.attr);
        if (idx >= 0) {
            *attr_slot(*ch, idx) = frame.prev;
        }
        return true;
    }
    if (frame.op == "EQUIP") {
        for (size_t i = 0; i < ch->equipped.size(); i += 1) {
            if (ch->equipped[i] == frame.item) {
                ch->equipped.erase(ch->equipped.begin() + i);
                break;
            }
        }
        return true;
    }
    if (frame.op == "LEVELUP") {
        ch->level = ch->level - frame.count;
        store.points = store.points + (long long)frame.count * 3;
        return true;
    }
    return true;
}
