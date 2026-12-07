"use strict";

const CLASS_BASE_SPEED = { HWY: 100, ART: 60, LOC: 30 };
const CLASSES = ["HWY", "ART", "LOC"];
const PREFERENCES = ["FASTEST", "SAFEST", "BALANCED"];
const CONGESTED_FLOW = 700;
const MAX_FLOW = 1000;

class Segment {
  constructor(sid, a, b, cls, length, flow = 0, accidents = 0, quality = 100) {
    this.sid = sid;
    this.a = a;
    this.b = b;
    this.cls = cls;
    this.length = length;
    this.flow = flow;
    this.accidents = accidents;
    this.quality = quality;
  }

  speed() {
    const base = CLASS_BASE_SPEED[this.cls];
    const raw = Math.floor((base * (100 - Math.floor(this.flow / 10)) * (50 + Math.floor(this.quality / 2))) / 10000);
    return raw < 5 ? 5 : raw;
  }

  travelTime() {
    const secs = Math.floor((this.length * 3600) / this.speed());
    return secs > 0 ? secs : 1;
  }

  weight(pref) {
    const secs = this.travelTime();
    if (pref === "SAFEST") {
      return secs * 2 + this.accidents * 300 + (100 - this.quality) * 50;
    }
    if (pref === "BALANCED") {
      return secs + this.accidents * 120 + (100 - this.quality) * 20;
    }
    return secs;
  }

  isCongested() {
    return this.flow >= CONGESTED_FLOW;
  }

  copy() {
    return new Segment(this.sid, this.a, this.b, this.cls, this.length,
      this.flow, this.accidents, this.quality);
  }
}

function buildSegment(sid, a, b, cls, length, quality) {
  if (!sid || !a || !b || a === b || sid === a || sid === b) {
    throw new Error("ERR ARG");
  }
  if (length < 1 || length > 100000) {
    throw new Error("ERR RANGE");
  }
  if (quality < 0 || quality > 100) {
    throw new Error("ERR RANGE");
  }
  if (CLASSES.indexOf(cls) < 0) {
    throw new Error("ERR ARG");
  }
  return new Segment(sid, a, b, cls, length, 0, 0, quality);
}

function renderSegment(seg) {
  return "SEG id=" + seg.sid + " a=" + seg.a + " b=" + seg.b + " class=" + seg.cls +
    " length=" + seg.length + " flow=" + seg.flow + " acc=" + seg.accidents +
    " quality=" + seg.quality + " time=" + seg.travelTime();
}

module.exports = {
  Segment, buildSegment, renderSegment, CLASSES, PREFERENCES, CLASS_BASE_SPEED, CONGESTED_FLOW, MAX_FLOW,
};
