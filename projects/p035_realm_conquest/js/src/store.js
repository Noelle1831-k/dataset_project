const MAX_REALMS = 600;
const HISTORY_MAX = 1000;
const UNIT_LIMIT = 100000;

class Realm {
  constructor(rid, name, terrain, owner, troops, gold, defense) {
    this.rid = rid;
    this.name = name;
    this.terrain = terrain;
    this.owner = owner;
    this.troops = troops;
    this.gold = gold;
    this.defense = defense;
  }

  fields() {
    return [this.rid, this.name, this.terrain, this.owner, this.troops, this.gold, this.defense];
  }
}

class Store {
  constructor() {
    this.active = false;
    this.realms = [];
    this.turn = 0;
    this.history = [];
  }

  reset() {
    this.active = true;
    this.realms = [];
    this.turn = 0;
    this.history = [];
  }

  find(rid) {
    for (let i = 0; i < this.realms.length; i += 1) {
      if (this.realms[i].rid === rid) {
        return this.realms[i];
      }
    }
    return null;
  }

  add(realm) {
    if (this.realms.length >= MAX_REALMS) {
      return false;
    }
    this.realms.push(realm);
    return true;
  }

  snapshot() {
    const rows = this.realms.map((realm) => realm.fields());
    return [this.turn, rows];
  }

  remember() {
    if (this.history.length >= HISTORY_MAX) {
      this.history.shift();
    }
    this.history.push(this.snapshot());
  }

  restore() {
    if (this.history.length === 0) {
      return false;
    }
    const saved = this.history.pop();
    this.turn = saved[0];
    this.realms = saved[1].map((row) => new Realm(...row));
    return true;
  }
}

module.exports = { Store, Realm, MAX_REALMS, HISTORY_MAX, UNIT_LIMIT };
