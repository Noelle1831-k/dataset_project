"use strict";

const MAX_CHARS = 64;

function idCompare(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

class Character {
  constructor(id, team, hp, atk, def, spd) {
    this.id = id;
    this.team = team;
    this.hp = hp;
    this.atk = atk;
    this.def = def;
    this.spd = spd;
  }

  power() {
    return this.hp * 2 + this.atk * 3 + this.def * 2 + this.spd * 4;
  }

  clone() {
    return new Character(this.id, this.team, this.hp, this.atk, this.def, this.spd);
  }

  alive() {
    return this.hp > 0;
  }
}

class Battle {
  constructor() {
    this.chars = [];
    this.turn = 0;
  }

  find(id) {
    for (let index = 0; index < this.chars.length; index += 1) {
      if (this.chars[index].id === id) {
        return index;
      }
    }
    return -1;
  }

  insert(unit) {
    this.chars.push(unit);
  }

  removeAt(index) {
    this.chars.splice(index, 1);
  }

  clone() {
    const copy = new Battle();
    copy.chars = this.chars.map((unit) => unit.clone());
    copy.turn = this.turn;
    return copy;
  }

  restore(snapshot) {
    this.chars = snapshot.chars.map((unit) => unit.clone());
    this.turn = snapshot.turn;
  }

  living(team) {
    const result = [];
    for (const unit of this.chars) {
      if (unit.hp > 0 && (team === undefined || unit.team === team)) {
        result.push(unit);
      }
    }
    return result;
  }
}

module.exports = { MAX_CHARS, idCompare, Character, Battle };
