"use strict";

const MAX_PROFILES = 64;
const DEFAULT_SEED = 20260401;
const UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const LOWER = "abcdefghijklmnopqrstuvwxyz";
const DIGITS = "0123456789";
const SYMBOLS = "!@#$%^&*()-_=+[]{};:,.?/";
const AMBIGUOUS = "Il1O0o";

class Profile {
  constructor(name, length, classes, noambig) {
    this.name = name;
    this.length = length;
    this.classes = classes;
    this.noambig = noambig;
  }

  copy() {
    return new Profile(this.name, this.length, this.classes, this.noambig);
  }
}

class Store {
  constructor() {
    this.profiles = [];
    this.seed = DEFAULT_SEED;
    this.prng = DEFAULT_SEED;
  }

  find(name) {
    for (let index = 0; index < this.profiles.length; index += 1) {
      if (this.profiles[index].name === name) {
        return this.profiles[index];
      }
    }
    return null;
  }

  remove(name) {
    for (let index = 0; index < this.profiles.length; index += 1) {
      if (this.profiles[index].name === name) {
        this.profiles.splice(index, 1);
        return true;
      }
    }
    return false;
  }

  upsert(profile) {
    for (let index = 0; index < this.profiles.length; index += 1) {
      if (this.profiles[index].name === profile.name) {
        this.profiles[index] = profile.copy();
        return;
      }
    }
    if (this.profiles.length < MAX_PROFILES) {
      this.profiles.push(profile.copy());
    }
  }

  resetSeed(seed) {
    this.seed = seed;
    this.prng = seed >>> 0;
  }

  nextRand() {
    let value = this.prng;
    value = (value ^ ((value << 13) >>> 0)) >>> 0;
    value = (value ^ (value >>> 17)) >>> 0;
    value = (value ^ ((value << 5) >>> 0)) >>> 0;
    this.prng = value >>> 0;
    return this.prng;
  }

  randBelow(bound) {
    if (bound <= 0) {
      return 0;
    }
    return this.nextRand() % bound;
  }
}

function classPool(mask, bit, noambig) {
  let pool = SYMBOLS;
  if (bit === 1) {
    pool = UPPER;
  } else if (bit === 2) {
    pool = LOWER;
  } else if (bit === 4) {
    pool = DIGITS;
  }
  if ((mask & bit) === 0) {
    return "";
  }
  if (noambig === 0) {
    return pool;
  }
  let filtered = "";
  for (let index = 0; index < pool.length; index += 1) {
    if (AMBIGUOUS.indexOf(pool[index]) < 0) {
      filtered += pool[index];
    }
  }
  return filtered;
}

function combinedPool(mask, noambig) {
  let result = "";
  for (const bit of [1, 2, 4, 8]) {
    result += classPool(mask, bit, noambig);
  }
  return result;
}

function poolSize(mask, noambig) {
  return combinedPool(mask, noambig).length;
}

module.exports = {
  MAX_PROFILES,
  DEFAULT_SEED,
  UPPER,
  LOWER,
  DIGITS,
  SYMBOLS,
  AMBIGUOUS,
  Profile,
  Store,
  classPool,
  combinedPool,
  poolSize,
};
