"use strict";

const MAX_CLASSES = 64;

class ClassItem {
  constructor(cid, name, role, atk, dfn, util, cost) {
    this.cid = cid;
    this.name = name;
    this.role = role;
    this.atk = atk;
    this.dfn = dfn;
    this.util = util;
    this.cost = cost;
  }
}

class Store {
  constructor(cap = 4) {
    this.cap = 4;
    this.classes = [];
    this.party = [];
    this.reset(cap);
  }

  reset(cap) {
    this.cap = cap;
    this.classes = [];
    this.party = [];
  }

  find(cid) {
    for (const item of this.classes) {
      if (item.cid === cid) {
        return item;
      }
    }
    return null;
  }

  classCount() {
    return this.classes.length;
  }

  partySize() {
    return this.party.length;
  }

  partyIndex(cid) {
    for (let index = 0; index < this.party.length; index += 1) {
      if (this.party[index] === cid) {
        return index;
      }
    }
    return -1;
  }

  partyMembers() {
    const members = [];
    for (const cid of this.party) {
      const item = this.find(cid);
      if (item !== null) {
        members.push(item);
      }
    }
    return members;
  }

  addClass(item) {
    if (this.classes.length >= MAX_CLASSES) {
      return false;
    }
    this.classes.push(item);
    return true;
  }

  insertParty(cid, index) {
    if (this.party.length >= this.cap) {
      return false;
    }
    let position = index;
    if (position < 0 || position > this.party.length) {
      position = this.party.length;
    }
    this.party.splice(position, 0, cid);
    return true;
  }
}

module.exports = { MAX_CLASSES, ClassItem, Store };
