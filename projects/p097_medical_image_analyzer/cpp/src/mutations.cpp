#include "app.hpp"

namespace app {

std::string cmd_study(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARG";
    }
    int age = 0;
    if (!parse_int(args[2], age)) {
        return "ERR ARG";
    }
    if (!valid_modality(args[1])) {
        return "ERR SYNTAX";
    }
    if (age < AGE_MIN || age > AGE_MAX) {
        return "ERR RANGE";
    }
    if (store.has_study(args[0])) {
        return "ERR DUP_ID";
    }
    Study study;
    study.sid = args[0];
    study.modality = args[1];
    study.age = age;
    study.region = args[3];
    store.add_study(study);
    return "OK STUDY " + args[0];
}

std::string cmd_lesion(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ERR ARG";
    }
    int nums[4];
    for (int i = 0; i < 4; i++) {
        if (!parse_int(args[static_cast<std::size_t>(i + 2)], nums[i])) {
            return "ERR ARG";
        }
    }
    if (!store.has_study(args[1])) {
        return "ERR NO_STUDY";
    }
    if (store.has_lesion(args[0])) {
        return "ERR DUP_ID";
    }
    if (nums[0] < AREA_MIN || nums[0] > AREA_MAX || nums[3] < COUNT_MIN || nums[3] > COUNT_MAX) {
        return "ERR RANGE";
    }
    if (nums[1] < BP_MIN || nums[1] > BP_MAX || nums[2] < BP_MIN || nums[2] > BP_MAX) {
        return "ERR RANGE";
    }
    Lesion lesion;
    lesion.lid = args[0];
    lesion.sid = args[1];
    lesion.area = nums[0];
    lesion.contrast = nums[1];
    lesion.margin = nums[2];
    lesion.count = nums[3];
    lesion.recompute();
    store.add_lesion(lesion);
    Frame frame;
    frame.kind = "uncreate";
    frame.lid = lesion.lid;
    store.undo.push_back(frame);
    return "OK LESION " + lesion.lid;
}

std::string cmd_measure(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    int da = 0;
    int dc = 0;
    if (!parse_int(args[1], da) || !parse_int(args[2], dc)) {
        return "ERR ARG";
    }
    std::map<std::string, Lesion>::iterator it = store.lesions.find(args[0]);
    if (it == store.lesions.end()) {
        return "ERR NO_LESION";
    }
    Frame frame;
    frame.kind = "restore";
    frame.snap = it->second.snapshot();
    store.undo.push_back(frame);
    it->second.area = clamp_value(it->second.area + da, AREA_MIN, AREA_MAX);
    it->second.contrast = clamp_value(it->second.contrast + dc, BP_MIN, BP_MAX);
    it->second.recompute();
    return "OK MEASURE " + it->second.lid + " " + std::to_string(it->second.sev_bp);
}

std::string cmd_update(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    int value = 0;
    if (!parse_int(args[2], value)) {
        return "ERR ARG";
    }
    if (!valid_field(args[1])) {
        return "ERR SYNTAX";
    }
    std::map<std::string, Lesion>::iterator it = store.lesions.find(args[0]);
    if (it == store.lesions.end()) {
        return "ERR NO_LESION";
    }
    Frame frame;
    frame.kind = "restore";
    frame.snap = it->second.snapshot();
    store.undo.push_back(frame);
    if (args[1] == "area") {
        it->second.area = clamp_value(value, AREA_MIN, AREA_MAX);
    } else if (args[1] == "contrast") {
        it->second.contrast = clamp_value(value, BP_MIN, BP_MAX);
    } else if (args[1] == "margin") {
        it->second.margin = clamp_value(value, BP_MIN, BP_MAX);
    } else {
        it->second.count = clamp_value(value, COUNT_MIN, COUNT_MAX);
    }
    it->second.recompute();
    return "OK UPDATE " + args[0] + " " + args[1];
}

std::string cmd_delete(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    std::map<std::string, Lesion>::iterator it = store.lesions.find(args[0]);
    if (it == store.lesions.end()) {
        return "ERR NO_LESION";
    }
    Frame frame;
    frame.kind = "undelete";
    frame.snap = it->second.snapshot();
    store.undo.push_back(frame);
    store.remove_lesion(args[0]);
    return "OK DELETE " + args[0];
}

}  // namespace app
