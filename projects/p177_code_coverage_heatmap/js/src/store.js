"use strict";

const parser = require("./parser");

class Store {
  constructor() {
    this.files = Object.create(null);
    this.modules = Object.create(null);
    this.size = 0;
  }

  find(fileId) {
    const rec = this.files[fileId];
    return rec === undefined ? null : rec;
  }

  insert(rec) {
    if (this.files[rec.fileId] === undefined) {
      this.size += 1;
    }
    this.files[rec.fileId] = rec;
    let bucket = this.modules[rec.module];
    if (bucket === undefined) {
      bucket = new Set();
      this.modules[rec.module] = bucket;
    }
    bucket.add(rec.fileId);
  }

  remove(fileId) {
    const rec = this.files[fileId];
    if (rec === undefined) {
      return null;
    }
    delete this.files[fileId];
    this.size -= 1;
    const bucket = this.modules[rec.module];
    if (bucket !== undefined) {
      bucket.delete(fileId);
      if (bucket.size === 0) {
        delete this.modules[rec.module];
      }
    }
    return rec;
  }
}

function makeRecord(fileId, module, total, covered) {
  return { fileId: fileId, module: module, total: total, covered: covered };
}

function snapshot(rec) {
  if (rec === null || rec === undefined) {
    return null;
  }
  return makeRecord(rec.fileId, rec.module, rec.total, rec.covered);
}

function coverageBp(total, covered) {
  if (total <= 0) {
    return 0;
  }
  return Math.floor((covered * 10000) / total);
}

function recordBp(rec) {
  return coverageBp(rec.total, rec.covered);
}

function bandFor(bp) {
  if (bp <= 0) {
    return "X";
  }
  if (bp < 2500) {
    return "L";
  }
  if (bp < 5000) {
    return "M";
  }
  if (bp < 7500) {
    return "H";
  }
  if (bp < 10000) {
    return "V";
  }
  return "F";
}

function sortedIds(store) {
  return Object.keys(store.files).sort((a, b) => (a < b ? -1 : a > b ? 1 : 0));
}

function moduleIds(store, module) {
  if (module === "*") {
    return sortedIds(store);
  }
  const bucket = store.modules[module];
  if (bucket === undefined) {
    return [];
  }
  return Array.from(bucket).sort((a, b) => (a < b ? -1 : a > b ? 1 : 0));
}

function parsePositive(token) {
  if (!parser.isIntToken(token)) {
    return -1;
  }
  const value = parser.toInt(token);
  if (value <= 0) {
    return -1;
  }
  return value;
}

function parseBounded(token, low, high) {
  if (!parser.isIntToken(token)) {
    return -1;
  }
  const value = parser.toInt(token);
  if (value < low || value > high) {
    return -1;
  }
  return value;
}

function parseModule(args, index) {
  if (args.length <= index) {
    return "*";
  }
  const token = args[index];
  if (token === "*") {
    return "*";
  }
  if (!parser.validName(token)) {
    return null;
  }
  return token;
}

module.exports = {
  Store,
  makeRecord,
  snapshot,
  coverageBp,
  recordBp,
  bandFor,
  sortedIds,
  moduleIds,
  parsePositive,
  parseBounded,
  parseModule
};
