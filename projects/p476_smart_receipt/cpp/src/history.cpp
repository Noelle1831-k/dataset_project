#include "app.hpp"

Frame::Frame()
    : op(""), rid(""), field(""), old_num(0), old_text(""), snap() {}

void History::record_add(const Receipt &receipt) {
    Frame frame;
    frame.op = "ADD";
    frame.rid = receipt.rid;
    frame.snap = receipt;
    if ((int)frames.size() >= HISTORY_LIMIT) {
        frames.erase(frames.begin());
    }
    frames.push_back(frame);
}

void History::record_upd(const Receipt &receipt, const std::string &field) {
    Frame frame;
    frame.op = "UPD";
    frame.rid = receipt.rid;
    frame.field = field;
    if (field == "amount") {
        frame.old_num = receipt.amount;
    } else if (field == "date") {
        frame.old_num = receipt.date;
    } else if (field == "merchant") {
        frame.old_text = receipt.merchant;
    } else {
        frame.old_text = receipt.category;
    }
    if ((int)frames.size() >= HISTORY_LIMIT) {
        frames.erase(frames.begin());
    }
    frames.push_back(frame);
}

void History::record_del(const Receipt &receipt) {
    Frame frame;
    frame.op = "DEL";
    frame.rid = receipt.rid;
    frame.snap = receipt;
    if ((int)frames.size() >= HISTORY_LIMIT) {
        frames.erase(frames.begin());
    }
    frames.push_back(frame);
}

std::string History::undo(Store &store) {
    if (frames.empty()) {
        return "ERR UNDO";
    }
    Frame frame = frames.back();
    frames.pop_back();
    if (frame.op == "ADD") {
        store.remove(frame.rid);
    } else if (frame.op == "DEL") {
        store.restore(frame.snap);
    } else if (frame.op == "UPD") {
        Receipt *receipt = store.get(frame.rid);
        if (receipt != NULL) {
            if (frame.field == "amount") {
                receipt->amount = frame.old_num;
            } else if (frame.field == "date") {
                receipt->date = frame.old_num;
            } else if (frame.field == "merchant") {
                receipt->merchant = frame.old_text;
            } else {
                receipt->category = frame.old_text;
            }
        }
    }
    return "OK UNDO " + frame.op + " " + frame.rid;
}
