"use strict";

const { Car, Track, Race, RaceCar } = require("./store");

const STACK_LIMIT = 64;

function snapshot(store) {
  const cars = {};
  for (const key of Object.keys(store.cars)) {
    const c = store.cars[key];
    cars[key] = new Car(c.cid, c.speed, c.accel, c.handling, c.mass, c.owner);
  }
  const tracks = {};
  for (const key of Object.keys(store.tracks)) {
    const t = store.tracks[key];
    tracks[key] = new Track(t.tid, t.length, t.grip, t.corners);
  }
  const races = {};
  for (const key of Object.keys(store.races)) {
    const r = store.races[key];
    const entries = [];
    for (const rc of r.cars) {
      const copy = new RaceCar(rc.cid);
      copy.progress = rc.progress;
      copy.damage = rc.damage;
      copy.finished = rc.finished;
      entries.push(copy);
    }
    const raceCopy = new Race(r.rid, r.track, entries);
    raceCopy.tick = r.tick;
    races[key] = raceCopy;
  }
  return { capacity: store.capacity, cars, tracks, races };
}

function restore(store, snap) {
  store.capacity = snap.capacity;
  store.cars = snap.cars;
  store.tracks = snap.tracks;
  store.races = snap.races;
}

class History {
  constructor() {
    this.stack = [];
  }

  clear() {
    this.stack = [];
  }

  push(snap) {
    if (this.stack.length >= STACK_LIMIT) {
      this.stack.shift();
    }
    this.stack.push(snap);
  }

  depth() {
    return this.stack.length;
  }

  undo(store, want) {
    let done = 0;
    while (done < want && this.stack.length > 0) {
      const snap = this.stack.pop();
      restore(store, snap);
      done += 1;
    }
    return done;
  }
}

module.exports = { STACK_LIMIT, snapshot, restore, History };
