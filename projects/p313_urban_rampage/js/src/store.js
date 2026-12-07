const MAX_HEAT = 10000;
const MAX_CREW = 999;
const MAX_CRIMES = 1000000;
const MAX_LEVEL = 9;

class District {
  constructor(did, name, heat, crew, crimes, level) {
    this.did = did;
    this.name = name;
    this.heat = heat;
    this.crew = crew;
    this.crimes = crimes;
    this.level = level;
  }

  snapshot() {
    return [this.did, this.name, this.heat, this.crew, this.crimes, this.level];
  }

  restore(snap) {
    this.did = snap[0];
    this.name = snap[1];
    this.heat = snap[2];
    this.crew = snap[3];
    this.crimes = snap[4];
    this.level = snap[5];
  }
}

class World {
  constructor() {
    this.reset(0, 0, 0);
    this.hasInit = true;
  }

  reset(seed, capacity, heatLimit) {
    this.seed = seed;
    this.capacity = capacity;
    this.heatLimit = heatLimit;
    this.districts = new Map();
    this.hasInit = true;
    this.tick = 0;
  }

  clear() {
    this.reset(0, 0, 0);
    this.hasInit = false;
  }

  size() {
    return this.districts.size;
  }

  find(did) {
    const node = this.districts.get(did);
    if (node === undefined) {
      return null;
    }
    return node;
  }

  findByName(name) {
    const nodes = this.ordered();
    for (let i = 0; i < nodes.length; i += 1) {
      if (nodes[i].name === name) {
        return nodes[i];
      }
    }
    return null;
  }

  add(node) {
    if (this.size() >= this.capacity) {
      return false;
    }
    this.districts.set(node.did, node);
    return true;
  }

  remove(did) {
    return this.districts.delete(did);
  }

  ordered() {
    const keys = Array.from(this.districts.keys());
    keys.sort((a, b) => a - b);
    const nodes = [];
    for (let i = 0; i < keys.length; i += 1) {
      nodes.push(this.districts.get(keys[i]));
    }
    return nodes;
  }
}

module.exports = { District, World, MAX_HEAT, MAX_CREW, MAX_CRIMES, MAX_LEVEL };
