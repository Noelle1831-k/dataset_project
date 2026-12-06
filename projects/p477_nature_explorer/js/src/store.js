"use strict";

const MAX_ITEMS = 10000;

class Entity {
  constructor(id, kind, habitat, rarity, count, name) {
    this.id = id;
    this.kind = kind;
    this.habitat = habitat;
    this.rarity = rarity;
    this.count = count;
    this.name = name;
  }

  clone() {
    return new Entity(this.id, this.kind, this.habitat,
      this.rarity, this.count, this.name);
  }
}

class Store {
  constructor() {
    this.items = [];
    this.nextId = 1;
  }

  size() {
    return this.items.length;
  }

  findIndex(id) {
    let low = 0;
    let high = this.items.length - 1;
    while (low <= high) {
      const middle = Math.floor((low + high) / 2);
      const current = this.items[middle];
      if (current.id === id) {
        return middle;
      }
      if (current.id < id) {
        low = middle + 1;
      } else {
        high = middle - 1;
      }
    }
    return -1;
  }

  find(id) {
    const index = this.findIndex(id);
    return index < 0 ? null : this.items[index];
  }

  add(kind, habitat, rarity, count, name) {
    if (this.items.length >= MAX_ITEMS) {
      return null;
    }
    const entity = new Entity(this.nextId, kind, habitat, rarity, count, name);
    this.nextId += 1;
    this.items.push(entity);
    return entity;
  }

  removeIndex(index) {
    if (index < 0 || index >= this.items.length) {
      return null;
    }
    return this.items.splice(index, 1)[0];
  }

  insertIndex(index, entity) {
    if (index < 0) {
      index = 0;
    }
    if (index > this.items.length) {
      index = this.items.length;
    }
    this.items.splice(index, 0, entity.clone());
    if (this.nextId <= entity.id) {
      this.nextId = entity.id + 1;
    }
  }

  replace(index, entity) {
    this.items[index] = entity.clone();
  }
}

module.exports = { Entity, Store, MAX_ITEMS };
