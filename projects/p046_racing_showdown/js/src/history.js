"use strict";

class Timeline {
  constructor() {
    this.records = [];
  }

  push(record) {
    if (record !== null && record !== undefined) {
      this.records.push(record);
    }
  }

  depth() {
    return this.records.length;
  }

  undo(garage) {
    if (this.records.length === 0) {
      return null;
    }
    const record = this.records.pop();
    const action = record.action;
    const cid = record.id;
    if (action === "CAR") {
      garage.remove(cid);
      garage.dropRaces(cid);
    } else if (action === "UPGRADE") {
      const car = garage.get(cid);
      if (car !== null) {
        car.level = record.prev;
      }
    } else if (action === "RACE") {
      garage.popRace();
    } else if (action === "FEAT") {
      const car = garage.get(cid);
      if (car !== null) {
        car.power = record.power;
        car.grip = record.grip;
        car.slots = record.slots;
      }
    }
    return action;
  }

  summary() {
    const buckets = { CAR: 0, UPGRADE: 0, RACE: 0, FEAT: 0 };
    for (let i = 0; i < this.records.length; i += 1) {
      const key = this.records[i].action;
      if (Object.prototype.hasOwnProperty.call(buckets, key)) {
        buckets[key] += 1;
      }
    }
    return buckets;
  }
}

module.exports = { Timeline };
