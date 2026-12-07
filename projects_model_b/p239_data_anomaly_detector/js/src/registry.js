const { MAX_SERIES, makeEntity } = require("./domain");

class Registry {
  constructor() {
    this.entities = {};
    this.created = 0;
    this.deleted = 0;
    this.mutations = 0;
  }
  size() { return Object.keys(this.entities).length; }
  has(ident) { return Object.prototype.hasOwnProperty.call(this.entities, ident); }
  get(ident) { return this.has(ident) ? this.entities[ident] : null; }
  add(entity) {
    if (this.has(entity.ident) || this.size() >= MAX_SERIES) return false;
    this.entities[entity.ident] = entity;
    this.created += 1;
    this.mutations += 1;
    return true;
  }
  remove(ident) {
    if (!this.has(ident)) return null;
    const entity = this.entities[ident];
    delete this.entities[ident];
    this.deleted += 1;
    this.mutations += 1;
    return entity;
  }
  markMutation() { this.mutations += 1; }
  ordered() {
    const keys = Object.keys(this.entities).sort();
    return keys.map((key) => this.entities[key]);
  }
  clone() {
    const copy = new Registry();
    for (const key of Object.keys(this.entities)) copy.entities[key] = this.entities[key].clone();
    copy.created = this.created;
    copy.deleted = this.deleted;
    copy.mutations = this.mutations;
    return copy;
  }
}

function createSeries(registry, ident, name, baseline, threshold) {
  if (registry.has(ident)) return null;
  const entity = makeEntity(ident, name, baseline, threshold);
  return registry.add(entity) ? entity : null;
}

module.exports = { Registry, createSeries };
