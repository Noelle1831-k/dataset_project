"use strict";

function makeCharacter(id, name, cls, power, synergy) {
  return { id, name, cls, power, synergy };
}

function cloneCharacter(ch) {
  return {
    id: ch.id,
    name: ch.name,
    cls: ch.cls,
    power: ch.power,
    synergy: ch.synergy
  };
}

class Store {
  constructor() {
    this.roster = [];
    this.party = [];
  }

  reset() {
    this.roster = [];
    this.party = [];
  }

  find(id) {
    for (let i = 0; i < this.roster.length; i += 1) {
      if (this.roster[i].id === id) {
        return i;
      }
    }
    return -1;
  }

  get(id) {
    const index = this.find(id);
    if (index < 0) {
      return undefined;
    }
    return this.roster[index];
  }

  insert(ch) {
    this.roster.push(ch);
    return ch;
  }

  remove(id) {
    const index = this.find(id);
    if (index < 0) {
      return false;
    }
    this.roster.splice(index, 1);
    const slot = this.party.indexOf(id);
    if (slot >= 0) {
      this.party.splice(slot, 1);
    }
    return true;
  }

  partySorted() {
    return this.party.slice().sort((a, b) => a - b);
  }

  snapshot() {
    return {
      roster: this.roster.map(cloneCharacter),
      party: this.party.slice()
    };
  }

  restore(snap) {
    this.roster = snap.roster.map(cloneCharacter);
    this.party = snap.party.slice();
  }
}

module.exports = { makeCharacter, cloneCharacter, Store };
