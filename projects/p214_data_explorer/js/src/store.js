"use strict";

// Entity containers for datasets: tables, rows and indexed lookup.

const MAX_TABLES = 64;

class Table {
  constructor(name, cols) {
    this.name = name;
    this.cols = cols.slice();
    this.rows = {};
  }

  colIndex(col) {
    for (let i = 0; i < this.cols.length; i += 1) {
      if (this.cols[i] === col) {
        return i;
      }
    }
    return -1;
  }

  rowIds() {
    const keys = Object.keys(this.rows);
    const ids = keys.map((key) => Number(key));
    ids.sort((a, b) => a - b);
    return ids;
  }

  hasRow(rid) {
    return Object.prototype.hasOwnProperty.call(this.rows, String(rid));
  }

  addRow(rid, values) {
    this.rows[String(rid)] = values.slice();
  }

  removeRow(rid) {
    delete this.rows[String(rid)];
  }

  values(rid) {
    return this.rows[String(rid)];
  }

  rowCount() {
    return Object.keys(this.rows).length;
  }

  clone() {
    const copy = new Table(this.name, this.cols);
    const keys = Object.keys(this.rows);
    for (let i = 0; i < keys.length; i += 1) {
      copy.rows[keys[i]] = this.rows[keys[i]].slice();
    }
    return copy;
  }
}

class Store {
  constructor() {
    this.tables = {};
  }

  table(name) {
    if (Object.prototype.hasOwnProperty.call(this.tables, name)) {
      return this.tables[name];
    }
    return null;
  }

  addTable(table) {
    this.tables[table.name] = table;
  }

  tableNames() {
    const names = Object.keys(this.tables);
    names.sort();
    return names;
  }

  tableCount() {
    return Object.keys(this.tables).length;
  }

  clone() {
    const copy = new Store();
    const names = Object.keys(this.tables);
    for (let i = 0; i < names.length; i += 1) {
      copy.tables[names[i]] = this.tables[names[i]].clone();
    }
    return copy;
  }

  restore(other) {
    this.tables = {};
    const names = Object.keys(other.tables);
    for (let i = 0; i < names.length; i += 1) {
      this.tables[names[i]] = other.tables[names[i]].clone();
    }
  }
}

module.exports = { MAX_TABLES, Table, Store };
