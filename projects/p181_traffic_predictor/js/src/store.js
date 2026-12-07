"use strict";

const parser = require("./parser");

function createSegment(sid, name, cls, lanes, lengthM) {
  const seg = { sid, name, cls, lanes, lengthM };
  seg.obs = new Array(parser.MAX_OBS_PER_SEG).fill(null);
  return seg;
}

function createStore() {
  const store = { segs: new Map() };
  return store;
}

function count(store) {
  return store.segs.size;
}

function hasRoom(store) {
  return store.segs.size < parser.MAX_SEGMENTS;
}

function get(store, sid) {
  const seg = store.segs.get(sid);
  if (seg === undefined) {
    return null;
  }
  return seg;
}

function contains(store, sid) {
  return store.segs.has(sid);
}

function add(store, seg) {
  if (store.segs.size >= parser.MAX_SEGMENTS) {
    return false;
  }
  if (store.segs.has(seg.sid)) {
    return false;
  }
  store.segs.set(seg.sid, seg);
  return true;
}

function remove(store, sid) {
  const seg = get(store, sid);
  if (seg === null) {
    return null;
  }
  store.segs.delete(sid);
  return seg;
}

function allSegments(store) {
  const ids = Array.from(store.segs.keys()).sort((a, b) => a - b);
  const rows = [];
  for (let i = 0; i < ids.length; i += 1) {
    rows.push(store.segs.get(ids[i]));
  }
  return rows;
}

function slotOf(seg, hour) {
  if (hour < 0 || hour >= parser.MAX_OBS_PER_SEG) {
    return null;
  }
  return seg.obs[hour];
}

function putObs(seg, hour, vehicles, speed, occ) {
  const prev = seg.obs[hour];
  seg.obs[hour] = [vehicles, speed, occ];
  return prev;
}

function clearObs(seg, hour) {
  seg.obs[hour] = null;
}

function snapshot(seg) {
  const slots = [];
  for (let hour = 0; hour < parser.MAX_OBS_PER_SEG; hour += 1) {
    const slot = seg.obs[hour];
    slots.push(slot === null ? null : [slot[0], slot[1], slot[2]]);
  }
  return { name: seg.name, cls: seg.cls, lanes: seg.lanes, lengthM: seg.lengthM, slots };
}

function restore(seg, snap) {
  seg.name = snap.name;
  seg.cls = snap.cls;
  seg.lanes = snap.lanes;
  seg.lengthM = snap.lengthM;
  for (let hour = 0; hour < parser.MAX_OBS_PER_SEG; hour += 1) {
    seg.obs[hour] = snap.slots[hour];
  }
}

function buildSegment(sid, snap) {
  const seg = createSegment(sid, snap.name, snap.cls, snap.lanes, snap.lengthM);
  for (let hour = 0; hour < parser.MAX_OBS_PER_SEG; hour += 1) {
    seg.obs[hour] = snap.slots[hour];
  }
  return seg;
}

module.exports = {
  createSegment, createStore, count, hasRoom, get, contains, add, remove,
  allSegments, slotOf, putObs, clearObs, snapshot, restore, buildSegment,
};
