#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::unit_cost(i64 cues, i64 chars) {
    return cues * 7 + (chars + 3) / 4;
}

i64 engine::coverage_bps(i64 segs, i64 cues) {
    if (cues <= 0) return 0;
    return segs * 10000 / cues;
}

string engine::classify(i64 segs, i64 cues) {
    if (cues > 0 && segs >= cues) return COMPLETE;
    if (segs <= 0) return OPEN;
    return PARTIAL;
}

Project engine::build_project(const string& pid, const string& video,
                              const string& src, const string& dst,
                              const string& fmt, i64 cues, i64 chars) {
    Project project;
    project.pid = pid;
    project.video = video;
    project.src = src;
    project.dst = dst;
    project.fmt = fmt;
    project.cues = cues;
    project.chars = chars;
    project.cost = unit_cost(cues, chars);
    project.rev = 0;
    project.status = OPEN;
    project.coverage = 0;
    project.segs = 0;
    return project;
}

Snapshot engine::snapshot_of(const Project& project) {
    Snapshot snap;
    snap.cues = project.cues;
    snap.chars = project.chars;
    snap.cost = project.cost;
    snap.rev = project.rev;
    snap.fmt = project.fmt;
    snap.status = project.status;
    snap.coverage = project.coverage;
    snap.segs = project.segs;
    return snap;
}

void engine::restore_from(Project& project, const Snapshot& snap) {
    project.cues = snap.cues;
    project.chars = snap.chars;
    project.cost = snap.cost;
    project.rev = snap.rev;
    project.fmt = snap.fmt;
    project.status = snap.status;
    project.coverage = snap.coverage;
    project.segs = snap.segs;
}

void engine::refresh_cost(Project& project) {
    project.cost = unit_cost(project.cues, project.chars);
}
