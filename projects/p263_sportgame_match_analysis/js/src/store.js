"use strict";

const { AppError } = require("./parser");

class StoreError extends AppError {}

function makeMatch(fields) {
  return {
    id: fields.id,
    sport: fields.sport,
    player: fields.player,
    goals: fields.goals,
    assists: fields.assists,
    minutes: fields.minutes,
    rating: fields.rating,
  };
}

function copyMatch(record) {
  return {
    id: record.id,
    sport: record.sport,
    player: record.player,
    goals: record.goals,
    assists: record.assists,
    minutes: record.minutes,
    rating: record.rating,
  };
}

class Store {
  constructor() {
    this.records = new Map();
  }

  add(record) {
    if (this.records.has(record.id)) {
      throw new StoreError("EXISTS");
    }
    this.records.set(record.id, copyMatch(record));
  }

  get(key) {
    const record = this.records.get(key);
    if (record === undefined) {
      return null;
    }
    return record;
  }

  replace(record) {
    if (!this.records.has(record.id)) {
      throw new StoreError("NOT_FOUND");
    }
    this.records.set(record.id, copyMatch(record));
  }

  remove(key) {
    if (!this.records.has(key)) {
      throw new StoreError("NOT_FOUND");
    }
    this.records.delete(key);
  }

  all() {
    const keys = Array.from(this.records.keys());
    keys.sort();
    return keys.map((key) => this.records.get(key));
  }

  size() {
    return this.records.size;
  }
}

module.exports = { Store, StoreError, copyMatch, makeMatch };
