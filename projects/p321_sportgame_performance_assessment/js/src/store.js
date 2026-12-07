"use strict";

class Athlete {
  constructor(athId, name, sport) {
    this.athId = athId;
    this.name = name;
    this.sport = sport;
  }
}

class PerformanceRecord {
  constructor(rid, athId, goals, assists, minutes, shots) {
    this.rid = rid;
    this.athId = athId;
    this.goals = goals;
    this.assists = assists;
    this.minutes = minutes;
    this.shots = shots;
  }

  metrics() {
    return [this.goals, this.assists, this.minutes, this.shots];
  }

  assign(goals, assists, minutes, shots) {
    this.goals = goals;
    this.assists = assists;
    this.minutes = minutes;
    this.shots = shots;
  }
}

class Store {
  constructor() {
    this.reset("", 0);
  }

  reset(sport, capacity) {
    this.sport = sport;
    this.capacity = capacity;
    this.initialized = sport.length > 0;
    this.athletes = {};
    this.records = {};
    this.order = [];
    this.history = [];
  }

  findAthlete(athId) {
    const found = this.athletes[athId];
    return found === undefined ? null : found;
  }

  findRecord(rid) {
    const found = this.records[rid];
    return found === undefined ? null : found;
  }

  rosterSize() {
    return Object.keys(this.athletes).length;
  }

  recordSize() {
    return Object.keys(this.records).length;
  }

  attachRecord(record) {
    this.records[record.rid] = record;
    this.order.push(record.rid);
  }

  detachRecord(rid) {
    if (Object.prototype.hasOwnProperty.call(this.records, rid)) {
      delete this.records[rid];
    }
    const kept = this.order.filter((item) => item !== rid);
    this.order = kept;
  }

  athleteRecords(athId) {
    const picked = [];
    for (let idx = 0; idx < this.order.length; idx += 1) {
      const rec = this.findRecord(this.order[idx]);
      if (rec !== null && rec.athId === athId) {
        picked.push(rec);
      }
    }
    return picked;
  }

  athletesOfSport(sport) {
    const picked = [];
    const keys = Object.keys(this.athletes).sort();
    let idx = 0;
    while (idx < keys.length) {
      const ath = this.athletes[keys[idx]];
      if (ath.sport === sport) {
        picked.push(ath);
      }
      idx += 1;
    }
    return picked;
  }
}

module.exports = { Athlete, PerformanceRecord, Store };
