"use strict";

const parser = require("./parser");
const CAPACITY = 500;
const FIELDS = ["speed", "agility", "accuracy"];

class Athlete {
  constructor(id, name, speed, agility, accuracy) {
    this.id = id;
    this.name = name;
    this.speed = speed;
    this.agility = agility;
    this.accuracy = accuracy;
  }

  total() {
    return this.speed + this.agility + this.accuracy;
  }
}

function metricValue(athlete, metric) {
  if (metric === parser.SPEED) {
    return athlete.speed;
  }
  if (metric === parser.AGILITY) {
    return athlete.agility;
  }
  if (metric === parser.ACCURACY) {
    return athlete.accuracy;
  }
  return athlete.total();
}

function metricField(metric) {
  return FIELDS[metric];
}

class Store {
  constructor() {
    this.records = new Map();
  }

  count() {
    return this.records.size;
  }

  get(athleteId) {
    const athlete = this.records.get(athleteId);
    return athlete === undefined ? null : athlete;
  }

  add(athlete) {
    if (this.records.has(athlete.id) || this.records.size >= CAPACITY) {
      return false;
    }
    this.records.set(athlete.id, athlete);
    return true;
  }

  remove(athleteId) {
    const athlete = this.get(athleteId);
    if (athlete === null) {
      return null;
    }
    this.records.delete(athleteId);
    return athlete;
  }

  restore(athlete) {
    if (this.records.has(athlete.id)) {
      return false;
    }
    this.records.set(athlete.id, athlete);
    return true;
  }

  setMetric(athleteId, metric, value) {
    const athlete = this.get(athleteId);
    if (athlete === null) {
      return null;
    }
    athlete[metricField(metric)] = value;
    return athlete;
  }

  allRecords() {
    const records = Array.from(this.records.values());
    records.sort((left, right) => left.id - right.id);
    return records;
  }
}

module.exports = {
  CAPACITY,
  Athlete,
  Store,
  metricValue,
  metricField,
};
