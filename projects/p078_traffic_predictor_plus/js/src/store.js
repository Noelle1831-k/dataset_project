"use strict";

const MAX_SEGMENTS = 200;
const OBS_HOURS = 24;

class Segment {
  constructor(sid, from, to, length, capacity) {
    this.sid = sid;
    this.from = from;
    this.to = to;
    this.length = length;
    this.capacity = capacity;
    this.obsCnt = new Array(OBS_HOURS).fill(0);
    this.obsSum = new Array(OBS_HOURS).fill(0);
    this.incidents = [];
  }

  clone() {
    const copy = new Segment(this.sid, this.from, this.to, this.length, this.capacity);
    copy.obsCnt = this.obsCnt.slice();
    copy.obsSum = this.obsSum.slice();
    copy.incidents = this.incidents.slice();
    return copy;
  }

  addObservation(hour, flow) {
    this.obsCnt[hour] += 1;
    this.obsSum[hour] += flow;
  }
}

class Store {
  constructor() {
    this.segments = new Map();
    this.obsTotal = 0;
    this.incTotal = 0;
  }

  clone() {
    const copy = new Store();
    this.segments.forEach((segment, sid) => {
      copy.segments.set(sid, segment.clone());
    });
    copy.obsTotal = this.obsTotal;
    copy.incTotal = this.incTotal;
    return copy;
  }

  size() {
    return this.segments.size;
  }

  full() {
    return this.segments.size >= MAX_SEGMENTS;
  }

  get(sid) {
    return this.segments.get(sid);
  }

  insert(segment) {
    this.segments.set(segment.sid, segment);
  }

  ids() {
    return Array.from(this.segments.keys()).sort();
  }

  allSegments() {
    return this.ids().map((sid) => this.segments.get(sid));
  }

  outgoing(node) {
    const result = [];
    for (const segment of this.allSegments()) {
      if (segment.from === node) {
        result.push(segment);
      }
    }
    return result;
  }
}

module.exports = { Segment, Store, MAX_SEGMENTS, OBS_HOURS };
