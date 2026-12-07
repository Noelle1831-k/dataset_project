"use strict";

const MAX_DATASETS = 32;
const MAX_ROWS = 2000;

class Record {
  constructor(rid, name, group, value) {
    this.rid = rid;
    this.name = name;
    this.group = group;
    this.value = value;
  }
}

class Dataset {
  constructor(name) {
    this.name = name;
    this.records = [];
    this.nextId = 1;
  }

  size() {
    return this.records.length;
  }
}

class Store {
  constructor() {
    this.datasets = new Map();
    this.order = [];
  }

  count() {
    return this.datasets.size;
  }

  find(name) {
    const dataset = this.datasets.get(name);
    if (dataset === undefined) {
      return null;
    }
    return dataset;
  }

  create(name) {
    const dataset = new Dataset(name);
    this.datasets.set(name, dataset);
    this.order.push(name);
    return dataset;
  }

  rowIndex(dataset, rid) {
    let index = 0;
    while (index < dataset.records.length) {
      if (dataset.records[index].rid === rid) {
        return index;
      }
      index += 1;
    }
    return -1;
  }

  removeAt(dataset, index) {
    if (index < 0 || index >= dataset.records.length) {
      return null;
    }
    const removed = dataset.records.splice(index, 1);
    return removed[0];
  }

  insertAt(dataset, record, index) {
    let at = index;
    if (at < 0 || at > dataset.records.length) {
      at = dataset.records.length;
    }
    dataset.records.splice(at, 0, record);
    return record;
  }

  allocate(dataset) {
    const rid = dataset.nextId;
    dataset.nextId += 1;
    return rid;
  }
}

module.exports = {
  MAX_DATASETS,
  MAX_ROWS,
  Record,
  Dataset,
  Store,
};
