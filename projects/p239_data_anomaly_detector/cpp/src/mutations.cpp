#include "app.hpp"

std::string addRecord(Dataset &dataset, History &history, const std::string &ident, int value) {
    if (dsHas(dataset, ident)) {
        return "DUP_ID";
    }
    if (!dsCanInsert(dataset, 1)) {
        return "CAP";
    }
    dsPut(dataset, ident, value);
    dsTouch(dataset);
    std::vector<InverseOp> ops;
    ops.push_back(makeDel(ident));
    histPush(history, ops);
    return "";
}

std::string setRecord(Dataset &dataset, History &history, const std::string &ident, int value) {
    if (!dsHas(dataset, ident)) {
        return "NO_ID";
    }
    int previous = 0;
    dsGet(dataset, ident, previous);
    if (previous == value) {
        return "";
    }
    dsPut(dataset, ident, value);
    dsTouch(dataset);
    std::vector<InverseOp> ops;
    ops.push_back(makeSet(ident, previous));
    histPush(history, ops);
    return "";
}

std::string delRecord(Dataset &dataset, History &history, const std::string &ident) {
    if (!dsHas(dataset, ident)) {
        return "NO_ID";
    }
    int previous = 0;
    dsGet(dataset, ident, previous);
    dsRemove(dataset, ident);
    dsTouch(dataset);
    std::vector<InverseOp> ops;
    ops.push_back(makeSet(ident, previous));
    histPush(history, ops);
    return "";
}

bool batchLimitOk(int size) {
    return size >= 1 && size <= 100;
}

std::string batchApply(Dataset &dataset, History &history, const std::vector<Record> &entries) {
    int fresh = 0;
    std::vector<std::string> seen;
    for (std::size_t index = 0; index < entries.size(); index += 1) {
        const std::string &ident = entries[index].id;
        bool duplicate = false;
        for (std::size_t probe = 0; probe < seen.size(); probe += 1) {
            if (seen[probe] == ident) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            continue;
        }
        seen.push_back(ident);
        if (!dsHas(dataset, ident)) {
            fresh += 1;
        }
    }
    if (!dsCanInsert(dataset, fresh)) {
        return "CAP";
    }
    std::vector<InverseOp> inverse;
    for (std::size_t index = 0; index < entries.size(); index += 1) {
        const std::string &ident = entries[index].id;
        int previous = 0;
        if (dsHas(dataset, ident)) {
            dsGet(dataset, ident, previous);
            inverse.push_back(makeSet(ident, previous));
        } else {
            inverse.push_back(makeDel(ident));
        }
        dsPut(dataset, ident, entries[index].value);
    }
    dsTouch(dataset);
    histPush(history, inverse);
    return "";
}
