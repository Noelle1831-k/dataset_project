"use strict";

const MAX_CAMS = 128;
const MAX_EVENTS = 2000;
const MAX_HISTORY = 64;
const STATE_ALERT = "ALERT";
const STATE_WARN = "WARN";
const STATE_OK = "OK";

class Camera {
  constructor(cid, zone, tier, bitrate, retention, active) {
    this.cid = cid;
    this.zone = zone;
    this.tier = tier;
    this.bitrate = bitrate;
    this.retention = retention;
    this.active = active;
    this.alerts = 0;
    this.warns = 0;
    this.sevSum = 0;
  }

  clone() {
    const copy = new Camera(this.cid, this.zone, this.tier, this.bitrate,
      this.retention, this.active);
    copy.alerts = this.alerts;
    copy.warns = this.warns;
    copy.sevSum = this.sevSum;
    return copy;
  }

  footprint() {
    let bits = this.bitrate * 86400;
    bits *= this.retention;
    return Math.floor(bits / 8);
  }
}

class Snapshot {
  constructor(cams, events) {
    this.cams = cams;
    this.events = events;
  }
}

function cam_state(cam) {
  if (cam.alerts > 0) {
    return STATE_ALERT;
  }
  if (cam.warns > 0) {
    return STATE_WARN;
  }
  return STATE_OK;
}

class State {
  constructor() {
    this.cams = new Map();
    this.events = [];
    this.history = [];
  }

  find(cid) {
    if (this.cams.has(cid)) {
      return this.cams.get(cid);
    }
    return null;
  }

  count() {
    return this.cams.size;
  }

  add(cam) {
    if (this.cams.size >= MAX_CAMS) {
      return false;
    }
    this.cams.set(cam.cid, cam);
    return true;
  }

  drop(cid) {
    if (!this.cams.has(cid)) {
      return false;
    }
    this.cams.delete(cid);
    return true;
  }

  append_event(cam, severity) {
    if (this.events.length >= MAX_EVENTS) {
      return false;
    }
    this.events.push(severity);
    cam.sevSum += severity;
    if (severity >= 7) {
      cam.alerts += 1;
    } else {
      cam.warns += 1;
    }
    return true;
  }

  snapshot() {
    const frozen = new Map();
    this.cams.forEach((cam, key) => {
      frozen.set(key, cam.clone());
    });
    return new Snapshot(frozen, this.events.slice());
  }

  restore(snap) {
    this.cams = new Map();
    snap.cams.forEach((cam, key) => {
      this.cams.set(key, cam.clone());
    });
    this.events = snap.events.slice();
  }
}

module.exports = {
  MAX_CAMS,
  MAX_EVENTS,
  MAX_HISTORY,
  STATE_ALERT,
  STATE_WARN,
  STATE_OK,
  Camera,
  Snapshot,
  cam_state,
  State,
};
