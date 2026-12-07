#include "app.hpp"

using namespace std;

Segment make_segment(int sid, const string &name, const string &cls, int lanes, int length_m) {
    Segment seg;
    seg.sid = sid;
    seg.name = name;
    seg.cls = cls;
    seg.lanes = lanes;
    seg.length_m = length_m;
    for (int hour = 0; hour < MAX_OBS_PER_SEG; hour += 1) {
        Obs blank;
        blank.used = false;
        blank.vehicles = 0;
        blank.speed = 0;
        blank.occ = 0;
        seg.obs.push_back(blank);
    }
    return seg;
}

Obs *slot_of(Segment &seg, int hour) {
    if (hour < 0 || hour >= MAX_OBS_PER_SEG) {
        return nullptr;
    }
    if (!seg.obs[hour].used) {
        return nullptr;
    }
    return &seg.obs[hour];
}

const Obs *slot_of(const Segment &seg, int hour) {
    if (hour < 0 || hour >= MAX_OBS_PER_SEG) {
        return nullptr;
    }
    if (!seg.obs[hour].used) {
        return nullptr;
    }
    return &seg.obs[hour];
}

bool put_obs(Segment &seg, int hour, int vehicles, int speed, int occ, Obs &prev) {
    Obs &cell = seg.obs[hour];
    bool had_prev = cell.used;
    if (had_prev) {
        prev = cell;
    }
    cell.used = true;
    cell.vehicles = vehicles;
    cell.speed = speed;
    cell.occ = occ;
    return had_prev;
}

void clear_obs(Segment &seg, int hour) {
    seg.obs[hour].used = false;
    seg.obs[hour].vehicles = 0;
    seg.obs[hour].speed = 0;
    seg.obs[hour].occ = 0;
}

Snapshot take_snapshot(const Segment &seg) {
    Snapshot snap;
    snap.name = seg.name;
    snap.cls = seg.cls;
    snap.lanes = seg.lanes;
    snap.length_m = seg.length_m;
    for (int hour = 0; hour < MAX_OBS_PER_SEG; hour += 1) {
        snap.obs.push_back(seg.obs[hour]);
    }
    return snap;
}

void apply_snapshot(Segment &seg, const Snapshot &snap) {
    seg.name = snap.name;
    seg.cls = snap.cls;
    seg.lanes = snap.lanes;
    seg.length_m = snap.length_m;
    for (int hour = 0; hour < MAX_OBS_PER_SEG; hour += 1) {
        seg.obs[hour] = snap.obs[hour];
    }
}

bool store_has(const Store &st, int sid) {
    return st.segs.find(sid) != st.segs.end();
}

Segment *store_get(Store &st, int sid) {
    auto it = st.segs.find(sid);
    if (it == st.segs.end()) {
        return nullptr;
    }
    return &it->second;
}

bool store_add(Store &st, const Segment &seg) {
    if ((int)st.segs.size() >= MAX_SEGMENTS) {
        return false;
    }
    if (store_has(st, seg.sid)) {
        return false;
    }
    st.segs[seg.sid] = seg;
    return true;
}

bool store_remove(Store &st, int sid) {
    if (!store_has(st, sid)) {
        return false;
    }
    st.segs.erase(sid);
    return true;
}

int store_count(const Store &st) {
    return (int)st.segs.size();
}

vector<int> store_ids(const Store &st) {
    vector<int> ids;
    for (auto it = st.segs.begin(); it != st.segs.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}
