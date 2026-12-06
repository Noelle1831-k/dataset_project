"use strict";

class Car {
  constructor(cid, speed, accel, handling, mass, owner) {
    this.cid = cid;
    this.speed = speed;
    this.accel = accel;
    this.handling = handling;
    this.mass = mass;
    this.owner = owner;
  }
}

class Track {
  constructor(tid, length, grip, corners) {
    this.tid = tid;
    this.length = length;
    this.grip = grip;
    this.corners = corners;
  }
}

class RaceCar {
  constructor(cid) {
    this.cid = cid;
    this.progress = 0;
    this.damage = 0;
    this.finished = false;
  }
}

class Race {
  constructor(rid, track, cars) {
    this.rid = rid;
    this.track = track;
    this.cars = cars;
    this.tick = 0;
  }

  find(cid) {
    for (let i = 0; i < this.cars.length; i += 1) {
      if (this.cars[i].cid === cid) {
        return this.cars[i];
      }
    }
    return undefined;
  }
}

class Store {
  constructor() {
    this.capacity = 64;
    this.cars = {};
    this.tracks = {};
    this.races = {};
    this.initialized = false;
  }

  reset(capacity) {
    this.capacity = capacity;
    this.cars = {};
    this.tracks = {};
    this.races = {};
    this.initialized = true;
  }

  putCar(car) {
    if (!(car.cid in this.cars) && Object.keys(this.cars).length >= this.capacity) {
      return false;
    }
    this.cars[car.cid] = car;
    return true;
  }

  putTrack(track) {
    if (!(track.tid in this.tracks) && Object.keys(this.tracks).length >= this.capacity) {
      return false;
    }
    this.tracks[track.tid] = track;
    return true;
  }

  putRace(race) {
    if (!(race.rid in this.races) && Object.keys(this.races).length >= this.capacity) {
      return false;
    }
    this.races[race.rid] = race;
    return true;
  }

  sortedCars() {
    const keys = Object.keys(this.cars).sort();
    const out = [];
    for (const key of keys) {
      out.push(this.cars[key]);
    }
    return out;
  }

  sortedTracks() {
    const keys = Object.keys(this.tracks).sort();
    const out = [];
    for (const key of keys) {
      out.push(this.tracks[key]);
    }
    return out;
  }
}

module.exports = { Car, Track, RaceCar, Race, Store };
