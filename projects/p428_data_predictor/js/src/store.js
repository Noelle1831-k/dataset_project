"use strict";

const CAPACITY = 10000;

class Row {
    constructor(recordId, x1, x2, y) {
        this.id = recordId;
        this.x1 = x1;
        this.x2 = x2;
        this.y = y;
    }
}

function cloneRow(row) {
    return new Row(row.id, row.x1, row.x2, row.y);
}

class Store {
    constructor() {
        this.rows = [];
        this.index = Object.create(null);
    }

    size() {
        return this.rows.length;
    }

    find(recordId) {
        const row = this.index[recordId];
        return row === undefined ? null : row;
    }

    add(row) {
        if (this.index[row.id] !== undefined || this.rows.length >= CAPACITY) {
            return false;
        }
        this.index[row.id] = row;
        this.rows.push(row);
        return true;
    }

    remove(recordId) {
        const row = this.index[recordId];
        if (row === undefined) {
            return null;
        }
        delete this.index[recordId];
        for (let pos = 0; pos < this.rows.length; pos += 1) {
            if (this.rows[pos].id === recordId) {
                this.rows.splice(pos, 1);
                break;
            }
        }
        return row;
    }

    replace(row) {
        const old = this.index[row.id];
        if (old === undefined) {
            return false;
        }
        for (let pos = 0; pos < this.rows.length; pos += 1) {
            if (this.rows[pos].id === row.id) {
                this.rows[pos] = row;
                break;
            }
        }
        this.index[row.id] = row;
        return true;
    }

    allRows() {
        return this.rows.slice();
    }
}

function makeStore() {
    return new Store();
}

module.exports = { CAPACITY, Row, cloneRow, Store, makeStore };
