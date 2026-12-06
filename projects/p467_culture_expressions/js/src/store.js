"use strict";

const CAPACITY = 200;

function makeRecord(ident, culture, form, title, duration, rating) {
  return { id: ident, culture, form, title, duration, rating };
}

function cloneRecord(record) {
  return {
    id: record.id,
    culture: record.culture,
    form: record.form,
    title: record.title,
    duration: record.duration,
    rating: record.rating,
  };
}

class Store {
  constructor() {
    this.records = [];
  }

  count() {
    return this.records.length;
  }

  find(ident) {
    for (let pos = 0; pos < this.records.length; pos += 1) {
      if (this.records[pos].id === ident) {
        return this.records[pos];
      }
    }
    return undefined;
  }

  add(record) {
    if (this.records.length >= CAPACITY) {
      return false;
    }
    this.records.push(record);
    return true;
  }

  remove(ident) {
    for (let pos = 0; pos < this.records.length; pos += 1) {
      if (this.records[pos].id === ident) {
        this.records.splice(pos, 1);
        return true;
      }
    }
    return false;
  }

  replace(record) {
    for (let pos = 0; pos < this.records.length; pos += 1) {
      if (this.records[pos].id === record.id) {
        this.records[pos] = record;
        return true;
      }
    }
    return false;
  }
}

module.exports = { CAPACITY, makeRecord, cloneRecord, Store };
