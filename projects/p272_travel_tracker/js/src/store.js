"use strict";

class Store {
  constructor() {
    this.trips = new Map();
  }

  size() {
    return this.trips.size;
  }

  has(id) {
    return this.trips.has(id);
  }

  get(id) {
    if (!this.trips.has(id)) {
      return null;
    }
    return this.trips.get(id);
  }

  add(trip) {
    this.trips.set(trip.id, trip);
  }

  put(trip) {
    this.trips.set(trip.id, trip);
  }

  remove(id) {
    if (this.trips.has(id)) {
      this.trips.delete(id);
      return true;
    }
    return false;
  }

  all() {
    const result = [];
    for (const trip of this.trips.values()) {
      result.push(trip);
    }
    return result;
  }

  ordered() {
    const result = this.all();
    for (let i = 1; i < result.length; i += 1) {
      const probe = result[i];
      let j = i - 1;
      while (j >= 0 && before(probe, result[j])) {
        result[j + 1] = result[j];
        j -= 1;
      }
      result[j + 1] = probe;
    }
    return result;
  }

  snapshot() {
    const copied = new Map();
    for (const [id, trip] of this.trips.entries()) {
      copied.set(id, { ...trip });
    }
    return copied;
  }
}

function before(left, right) {
  if (left.year !== right.year) {
    return left.year < right.year;
  }
  return left.id < right.id;
}

module.exports = { Store, before };
