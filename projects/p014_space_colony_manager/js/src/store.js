const MAX_STRUCTURES = 12;
const MAX_LEVEL = 5;
const MAX_HISTORY = 64;

class Structure {
  constructor(id, kind, level = 1) {
    this.id = id;
    this.kind = kind;
    this.level = level;
  }
}

class Colony {
  constructor(planet, credits, alloys) {
    this.planet = planet;
    this.turn = 0;
    this.credits = credits;
    this.alloys = alloys;
    this.energy = 30;
    this.science = 0;
    this.food = 20;
    this.pop = 4;
    this.nextId = 1;
    this.structures = [];
  }

  clone() {
    const copy = new Colony(this.planet, this.credits, this.alloys);
    copy.turn = this.turn;
    copy.energy = this.energy;
    copy.science = this.science;
    copy.food = this.food;
    copy.pop = this.pop;
    copy.nextId = this.nextId;
    copy.structures = this.structures.map((item) => (
      new Structure(item.id, item.kind, item.level)
    ));
    return copy;
  }

  capacity() {
    let cap = 4;
    for (const item of this.structures) {
      if (item.kind === "HAB") {
        cap += item.level * 4;
      }
    }
    return cap;
  }

  totalLevels() {
    let total = 0;
    for (const item of this.structures) {
      total += item.level;
    }
    return total;
  }
}

function lookup(colony, id) {
  for (const item of colony.structures) {
    if (item.id === id) {
      return item;
    }
  }
  return null;
}

module.exports = {
  MAX_STRUCTURES,
  MAX_LEVEL,
  MAX_HISTORY,
  Structure,
  Colony,
  lookup,
};
