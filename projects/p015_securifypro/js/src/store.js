class Store {
  constructor() {
    this.records = new Map();
  }

  exists(recordId) {
    return this.records.has(recordId);
  }

  get(recordId) {
    if (!this.records.has(recordId)) {
      return null;
    }
    return Object.assign({}, this.records.get(recordId));
  }

  add(record) {
    this.records.set(record.id, Object.assign({}, record));
  }

  update(record) {
    if (!this.records.has(record.id)) {
      return false;
    }
    this.records.set(record.id, Object.assign({}, record));
    return true;
  }

  remove(recordId) {
    if (!this.records.has(recordId)) {
      return false;
    }
    this.records.delete(recordId);
    return true;
  }

  allRecords() {
    const keys = Array.from(this.records.keys()).sort((left, right) => left - right);
    const result = [];
    for (const key of keys) {
      result.push(Object.assign({}, this.records.get(key)));
    }
    return result;
  }

  count() {
    let total = 0;
    for (const key of this.records.keys()) {
      total += 1;
      void key;
    }
    return total;
  }
}

module.exports = { Store };
