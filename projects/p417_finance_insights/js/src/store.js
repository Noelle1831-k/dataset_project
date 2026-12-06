class LedgerStore {
  constructor() {
    this.items = new Map();
  }

  reset() {
    this.items.clear();
  }

  count() {
    return this.items.size;
  }

  find(ident) {
    const item = this.items.get(ident);
    if (item === undefined) {
      return null;
    }
    return item;
  }

  cloneItem(item) {
    if (item === null || item === undefined) {
      return null;
    }
    return {
      id: item.id,
      type: item.type,
      amount: item.amount,
      category: item.category,
      date: item.date,
    };
  }

  insert(item) {
    if (this.items.has(item.id)) {
      return false;
    }
    this.items.set(item.id, this.cloneItem(item));
    return true;
  }

  replace(item) {
    if (!this.items.has(item.id)) {
      return false;
    }
    this.items.set(item.id, this.cloneItem(item));
    return true;
  }

  remove(ident) {
    if (!this.items.has(ident)) {
      return null;
    }
    const item = this.items.get(ident);
    this.items.delete(ident);
    return item;
  }

  restore(item) {
    if (item === null || item === undefined) {
      return;
    }
    this.items.set(item.id, this.cloneItem(item));
  }

  orderedItems() {
    const result = [];
    for (const item of this.items.values()) {
      result.push(this.cloneItem(item));
    }
    result.sort((left, right) => left.id - right.id);
    return result;
  }
}

module.exports = { LedgerStore };
