#include "common.hpp"

using namespace std;

namespace engine {

namespace {

vector<string> fail(const string &code) {
    return vector<string>{"ERR " + code};
}

bool decodeBound(const Fields &fields, const string &key, i64 low, i64 high,
                 i64 &value, string &err) {
    i64 parsed = 0;
    if (!decodeInt(fields.get(key), parsed)) {
        err = "ARG";
        return false;
    }
    if (parsed < low || parsed > high) {
        err = "RANGE";
        return false;
    }
    value = parsed;
    return true;
}

}  // namespace

vector<string> opEnroll(Registry &reg, Journal &journal, i64 &seq, const Fields &fields) {
    static const vector<string> allowed = {"id", "type", "posture"};
    string err;
    if (!checkShape(fields, allowed, allowed, err)) {
        return fail(err);
    }
    string devId;
    if (!decodeId(fields.get("id"), devId)) {
        return fail("ARG");
    }
    if (registryHas(reg, devId)) {
        return fail("DUP");
    }
    i64 posture = 0;
    if (!decodeBound(fields, "posture", POSTURE_MIN, POSTURE_MAX, posture, err)) {
        return fail(err);
    }
    if (!isDeviceType(fields.get("type"))) {
        return fail("ARG");
    }
    seq += 1;
    journalRecord(journal, devId, nullptr);
    Device device = createDevice(devId, fields.get("type"), posture, seq);
    registryAdd(reg, device);
    return vector<string>{"OK ENROLL id=" + devId + " risk=" + to_string(device.risk)};
}

vector<string> opUpdate(Registry &reg, Journal &journal, i64 &seq, const Fields &fields) {
    static const vector<string> allowed = {"id", "posture"};
    string err;
    if (!checkShape(fields, allowed, allowed, err)) {
        return fail(err);
    }
    string devId;
    if (!decodeId(fields.get("id"), devId)) {
        return fail("ARG");
    }
    Device *device = registryGet(reg, devId);
    if (device == nullptr) {
        return fail("NOTFOUND");
    }
    i64 posture = 0;
    if (!decodeBound(fields, "posture", POSTURE_MIN, POSTURE_MAX, posture, err)) {
        return fail(err);
    }
    journalRecord(journal, devId, device);
    seq += 1;
    applyPosture(*device, posture, seq);
    return vector<string>{"OK UPDATE id=" + devId + " risk=" + to_string(device->risk)};
}

vector<string> opThreat(Registry &reg, Journal &journal, i64 &seq, const Fields &fields) {
    static const vector<string> allowed = {"id", "sev"};
    string err;
    if (!checkShape(fields, allowed, allowed, err)) {
        return fail(err);
    }
    string devId;
    if (!decodeId(fields.get("id"), devId)) {
        return fail("ARG");
    }
    Device *device = registryGet(reg, devId);
    if (device == nullptr) {
        return fail("NOTFOUND");
    }
    i64 sev = 0;
    if (!decodeBound(fields, "sev", SEV_MIN, SEV_MAX, sev, err)) {
        return fail(err);
    }
    journalRecord(journal, devId, device);
    seq += 1;
    applyThreat(*device, sev, seq);
    return vector<string>{"OK THREAT id=" + devId + " risk=" + to_string(device->risk) +
                          " blocked=" + to_string(device->blocked)};
}

vector<string> opScan(Registry &reg, const Fields &fields) {
    static const vector<string> allowed = {"id", "depth"};
    string err;
    if (!checkShape(fields, allowed, allowed, err)) {
        return fail(err);
    }
    string devId;
    if (!decodeId(fields.get("id"), devId)) {
        return fail("ARG");
    }
    Device *device = registryGet(reg, devId);
    if (device == nullptr) {
        return fail("NOTFOUND");
    }
    i64 depth = 0;
    if (!decodeBound(fields, "depth", DEPTH_MIN, DEPTH_MAX, depth, err)) {
        return fail(err);
    }
    ScanProfile profile = scanProfile(*device, depth);
    return vector<string>{"SCAN id=" + devId + " exposure=" + to_string(profile.exposure) +
                          " verdict=" + profile.verdict + " coverage=" +
                          to_string(profile.coverage)};
}

}  // namespace engine
