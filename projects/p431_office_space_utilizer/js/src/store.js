"use strict";

const MAX_ROOMS = 1000;

class Room {
  constructor(id, zone, capacity, area) {
    this.id = id;
    this.zone = zone;
    this.capacity = capacity;
    this.area = area;
    this.occupancy = 0;
  }

  bps() {
    if (this.capacity <= 0) {
      return 0;
    }
    return Math.floor((this.occupancy * 10000) / this.capacity);
  }

  idle() {
    return this.capacity - this.occupancy;
  }

  snapshot() {
    return {
      id: this.id,
      zone: this.zone,
      capacity: this.capacity,
      area: this.area,
      occupancy: this.occupancy,
    };
  }
}

class Store {
  constructor() {
    this.index = {};
  }

  size() {
    return Object.keys(this.index).length;
  }

  get(id) {
    if (!Object.prototype.hasOwnProperty.call(this.index, id)) {
      return null;
    }
    return this.index[id];
  }

  has(id) {
    return Object.prototype.hasOwnProperty.call(this.index, id);
  }

  full() {
    return this.size() >= MAX_ROOMS;
  }

  insert(room) {
    if (this.has(room.id)) {
      return false;
    }
    this.index[room.id] = room;
    return true;
  }

  drop(id) {
    if (!this.has(id)) {
      return null;
    }
    const room = this.index[id];
    delete this.index[id];
    return room;
  }

  rooms() {
    const keys = Object.keys(this.index).sort();
    const out = [];
    for (let i = 0; i < keys.length; i += 1) {
      out.push(this.index[keys[i]]);
    }
    return out;
  }

  snapshot(id) {
    const room = this.get(id);
    if (room === null) {
      return null;
    }
    return room.snapshot();
  }

  restore(snap) {
    const room = new Room(snap.id, snap.zone, snap.capacity, snap.area);
    room.occupancy = snap.occupancy;
    this.index[room.id] = room;
    return room;
  }
}

module.exports = { MAX_ROOMS, Room, Store };
