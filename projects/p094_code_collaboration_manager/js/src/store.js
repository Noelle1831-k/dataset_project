"use strict";

const MAX_DEVS = 64;
const MAX_FILES = 64;
const MAX_PATCHES = 32;
const MAX_HISTORY = 256;

class Dev {
  constructor(did, name, skill) {
    this.did = did;
    this.name = name;
    this.skill = skill;
    this.commits = 0;
    this.linesChanged = 0;
  }
}

class CodeFile {
  constructor(fid, path, owner, lines) {
    this.fid = fid;
    this.path = path;
    this.owner = owner;
    this.lines = lines;
    this.version = 1;
    this.lock = null;
    this.patches = [];
  }
}

class Store {
  constructor() {
    this.devs = new Map();
    this.files = new Map();
    this.totalCommits = 0;
    this.history = [];
  }

  dev(did) {
    return this.devs.get(did);
  }

  code(fid) {
    return this.files.get(fid);
  }

  nameTaken(name) {
    for (const item of this.devs.values()) {
      if (item.name === name) {
        return true;
      }
    }
    return false;
  }

  pathTaken(path) {
    for (const item of this.files.values()) {
      if (item.path === path) {
        return true;
      }
    }
    return false;
  }

  lockLoad(did) {
    let load = 0;
    for (const item of this.files.values()) {
      if (item.lock === did) {
        load += 1;
      }
    }
    return load;
  }

  totalLines() {
    let total = 0;
    for (const item of this.files.values()) {
      total += item.lines;
    }
    return total;
  }

  totalChanged() {
    let total = 0;
    for (const item of this.devs.values()) {
      total += item.linesChanged;
    }
    return total;
  }
}

module.exports = { MAX_DEVS, MAX_FILES, MAX_PATCHES, MAX_HISTORY, Dev, CodeFile, Store };
