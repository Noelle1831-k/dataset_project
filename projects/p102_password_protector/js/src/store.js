"use strict";

const HASH_MOD = 1000000007;
const HASH_BASE = 131;

class Entry {
  constructor(id, service, username, password) {
    this.id = id;
    this.service = service;
    this.username = username;
    this.password = password;
    this.score = scorePassword(password);
    this.fingerprint = fingerprint(password);
  }

  copy() {
    return new Entry(this.id, this.service, this.username, this.password);
  }
}

function scorePassword(password) {
  const n = password.length;
  const seen = {};
  let lowerFlag = false;
  let upperFlag = false;
  let digitFlag = false;
  let symbolFlag = false;
  let distinct = 0;
  for (let i = 0; i < n; i += 1) {
    const ch = password[i];
    if (seen[ch] !== true) {
      seen[ch] = true;
      distinct += 1;
    }
    if (ch >= "a" && ch <= "z") {
      lowerFlag = true;
    } else if (ch >= "A" && ch <= "Z") {
      upperFlag = true;
    } else if (ch >= "0" && ch <= "9") {
      digitFlag = true;
    } else {
      symbolFlag = true;
    }
  }
  const classes = (lowerFlag ? 1 : 0) + (upperFlag ? 1 : 0)
    + (digitFlag ? 1 : 0) + (symbolFlag ? 1 : 0);
  const lengthPoints = n <= 12 ? 4 * n : 48 + 2 * (n - 12);
  const distinctPoints = 2 * Math.min(distinct, 16);
  const classPoints = 6 * classes;
  const repeatPenalty = 3 * (n - distinct);
  const raw = lengthPoints + distinctPoints + classPoints - repeatPenalty;
  return Math.max(0, Math.min(100, raw));
}

function fingerprint(password) {
  let total = 0;
  for (let i = 0; i < password.length; i += 1) {
    total = (total * HASH_BASE + password.charCodeAt(i)) % HASH_MOD;
  }
  return total;
}

class Vault {
  constructor() {
    this.entries = {};
  }

  contains(id) {
    return Object.prototype.hasOwnProperty.call(this.entries, id);
  }

  get(id) {
    return this.contains(id) ? this.entries[id] : undefined;
  }

  put(entry) {
    this.entries[entry.id] = entry;
  }

  remove(id) {
    delete this.entries[id];
  }

  allEntries() {
    return Object.keys(this.entries).map(Number).sort((a, b) => a - b)
      .map((key) => this.entries[key]);
  }

  count() {
    return Object.keys(this.entries).length;
  }
}

module.exports = { Entry, Vault, scorePassword, fingerprint };
