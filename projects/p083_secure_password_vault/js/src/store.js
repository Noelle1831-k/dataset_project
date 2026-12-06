"use strict";

const MAX_VAULTS = 8;
const MAX_PER_VAULT = 200;
const MAX_ENTRIES = 400;

class Entry {
  constructor(eid, vault, site, password, score, grade) {
    this.eid = eid;
    this.vault = vault;
    this.site = site;
    this.password = password;
    this.score = score;
    this.grade = grade;
  }

  snapshot() {
    return [this.eid, this.vault, this.site, this.password, this.score, this.grade];
  }
}

class Vault {
  constructor(name) {
    this.name = name;
    this.entryIds = [];
  }
}

class Store {
  constructor() {
    this.vaults = new Map();
    this.entries = new Map();
    this.nextId = 1;
    this.genSeq = 0;
  }

  findVault(name) {
    return this.vaults.get(name);
  }

  createVault(name) {
    const vault = new Vault(name);
    this.vaults.set(name, vault);
    return vault;
  }

  findEntry(eid) {
    return this.entries.get(eid);
  }

  hasSite(vault, site) {
    for (const eid of vault.entryIds) {
      const entry = this.entries.get(eid);
      if (entry !== undefined && entry.site === site) {
        return true;
      }
    }
    return false;
  }

  roomInVault(vault) {
    return vault.entryIds.length < MAX_PER_VAULT;
  }

  totalEntries() {
    return this.entries.size;
  }

  insertEntry(vault, site, password, score, grade) {
    const eid = this.nextId;
    this.nextId = eid + 1;
    const entry = new Entry(eid, vault.name, site, password, score, grade);
    this.entries.set(eid, entry);
    vault.entryIds.push(eid);
    return entry;
  }

  dropEntry(eid) {
    const entry = this.entries.get(eid);
    if (entry === undefined) {
      return null;
    }
    this.entries.delete(eid);
    const vault = this.vaults.get(entry.vault);
    if (vault !== undefined) {
      const position = vault.entryIds.indexOf(eid);
      if (position >= 0) {
        vault.entryIds.splice(position, 1);
      }
    }
    return entry;
  }

  restoreEntry(snap) {
    const eid = snap[0];
    const vault = this.vaults.get(snap[1]);
    if (vault === undefined) {
      return null;
    }
    const entry = new Entry(snap[0], snap[1], snap[2], snap[3], snap[4], snap[5]);
    this.entries.set(eid, entry);
    vault.entryIds.push(eid);
    if (eid >= this.nextId) {
      this.nextId = eid + 1;
    }
    return entry;
  }

  vaultEntries(name) {
    const vault = this.vaults.get(name);
    if (vault === undefined) {
      return [];
    }
    const result = [];
    for (const eid of vault.entryIds) {
      const entry = this.entries.get(eid);
      if (entry !== undefined) {
        result.push(entry);
      }
    }
    return result;
  }

  allEntries() {
    const ids = Array.from(this.entries.keys());
    ids.sort((left, right) => left - right);
    const result = [];
    for (const eid of ids) {
      result.push(this.entries.get(eid));
    }
    return result;
  }
}

module.exports = {
  MAX_VAULTS,
  MAX_PER_VAULT,
  MAX_ENTRIES,
  Entry,
  Vault,
  Store,
};
