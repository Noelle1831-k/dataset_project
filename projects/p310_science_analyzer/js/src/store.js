class Item {
  constructor(ident, metric, value) {
    this.ident = ident;
    this.metric = metric;
    this.value = value;
  }

  copy() {
    return new Item(this.ident, this.metric, this.value);
  }
}

class Store {
  constructor() {
    this.items = new Map();
  }

  add(item) {
    if (this.items.has(item.ident)) {
      return false;
    }
    this.items.set(item.ident, item);
    return true;
  }

  find(ident) {
    return this.items.get(ident);
  }

  remove(ident) {
    if (!this.items.has(ident)) {
      return null;
    }
    const item = this.items.get(ident);
    this.items.delete(ident);
    return item;
  }

  update(ident, value) {
    const item = this.items.get(ident);
    if (item === undefined) {
      return null;
    }
    const oldValue = item.value;
    item.value = value;
    return oldValue;
  }

  restore(item) {
    this.items.set(item.ident, item.copy());
  }

  forMetric(metric) {
    const result = [];
    for (const item of this.items.values()) {
      if (item.metric === metric) {
        result.push(item);
      }
    }
    return result;
  }

  metrics() {
    const names = [];
    for (const item of this.items.values()) {
      if (!names.includes(item.metric)) {
        names.push(item.metric);
      }
    }
    names.sort();
    return names;
  }

  size() {
    return this.items.size;
  }
}

module.exports = { Item, Store };
