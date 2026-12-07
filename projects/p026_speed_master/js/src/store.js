"use strict";

const parser = require("./parser");

class Car {
  constructor(cid, top, accel, grip, boosts) {
    this.cid = cid;
    this.top = top;
    this.accel = accel;
    this.grip = grip;
    this.boosts = boosts;
    this.laps = 0;
    this.bestMs = -1;
  }
}

class Track {
  constructor(tid, lengthM, corners) {
    this.tid = tid;
    this.lengthM = lengthM;
    this.corners = corners;
  }
}

class Lap {
  constructor(cid, tid, ms, boosted, seq) {
    this.cid = cid;
    this.tid = tid;
    this.ms = ms;
    this.boosted = boosted;
    this.seq = seq;
  }
}

class Store {
  constructor() {
    this.cars = [];
    this.tracks = [];
    this.laps = [];
    this.seq = 0;
  }

  findCar(cid) {
    for (let i = 0; i < this.cars.length; i += 1) {
      if (this.cars[i].cid === cid) {
        return this.cars[i];
      }
    }
    return null;
  }

  findTrack(tid) {
    for (let i = 0; i < this.tracks.length; i += 1) {
      if (this.tracks[i].tid === tid) {
        return this.tracks[i];
      }
    }
    return null;
  }

  carIndex(cid) {
    for (let i = 0; i < this.cars.length; i += 1) {
      if (this.cars[i].cid === cid) {
        return i;
      }
    }
    return -1;
  }

  addCar(car) {
    if (this.cars.length >= parser.MAX_CARS) {
      return "ERR CAP";
    }
    if (this.findCar(car.cid) !== null) {
      return "ERR DUP_ID";
    }
    this.cars.push(car);
    return null;
  }

  addTrack(track) {
    if (this.tracks.length >= parser.MAX_TRACKS) {
      return "ERR CAP";
    }
    if (this.findTrack(track.tid) !== null) {
      return "ERR DUP_ID";
    }
    this.tracks.push(track);
    return null;
  }

  addLap(lap) {
    if (this.laps.length >= parser.MAX_LAPS) {
      return "ERR CAP";
    }
    this.seq += 1;
    lap.seq = this.seq;
    this.laps.push(lap);
    return null;
  }

  dropCar(cid) {
    const idx = this.carIndex(cid);
    if (idx < 0) {
      return null;
    }
    const picked = this.cars[idx];
    this.cars.splice(idx, 1);
    return picked;
  }

  dropTrack(tid) {
    for (let i = 0; i < this.tracks.length; i += 1) {
      if (this.tracks[i].tid === tid) {
        const picked = this.tracks[i];
        this.tracks.splice(i, 1);
        return picked;
      }
    }
    return null;
  }

  popLap() {
    if (this.laps.length === 0) {
      return null;
    }
    return this.laps.pop();
  }

  lapsForVehicle(cid) {
    const picked = [];
    for (let i = 0; i < this.laps.length; i += 1) {
      if (this.laps[i].cid === cid) {
        picked.push(this.laps[i]);
      }
    }
    return picked;
  }
}

module.exports = { Car, Track, Lap, Store };
