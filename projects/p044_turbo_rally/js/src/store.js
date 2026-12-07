"use strict";

const CAPACITY = 48;
const SEGMENT_METRES = 100;

function seedHash(vid) {
  let h = 0;
  for (let i = 0; i < vid.length; i += 1) {
    h = (h * 31 + vid.charCodeAt(i)) % 2147483647;
  }
  return h;
}

class Store {
  constructor() {
    this.reset();
  }

  reset() {
    this.initialized = false;
    this.surface = 0;
    this.weather = 0;
    this.length = 0;
    this.vehicles = [];
  }

  stageSeed() {
    if (!this.initialized) {
      return 1;
    }
    return ((this.surface * 7 + this.weather * 13 + 1) * 104729) % 2147483647;
  }

  segmentsCap() {
    if (!this.initialized) {
      return 0;
    }
    let cap = Math.floor(this.length / SEGMENT_METRES);
    if (cap < 1) {
      cap = 1;
    }
    return cap;
  }

  find(vid) {
    let index = 0;
    while (index < this.vehicles.length) {
      if (this.vehicles[index].vid === vid) {
        return index;
      }
      index += 1;
    }
    return -1;
  }

  add(vehicle) {
    if (this.vehicles.length >= CAPACITY) {
      return false;
    }
    this.vehicles.push(vehicle);
    return true;
  }

  remove(vid) {
    const index = this.find(vid);
    if (index < 0) {
      return false;
    }
    this.vehicles.splice(index, 1);
    return true;
  }

  snapshot() {
    const records = this.vehicles.map((record) => ({ ...record }));
    return {
      initialized: this.initialized,
      surface: this.surface,
      weather: this.weather,
      length: this.length,
      vehicles: records,
    };
  }

  restore(snap) {
    this.initialized = snap.initialized;
    this.surface = snap.surface;
    this.weather = snap.weather;
    this.length = snap.length;
    this.vehicles = snap.vehicles.map((record) => ({ ...record }));
  }
}

module.exports = { CAPACITY, SEGMENT_METRES, seedHash, Store };
