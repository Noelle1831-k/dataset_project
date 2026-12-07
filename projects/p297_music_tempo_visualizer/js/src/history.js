"use strict";

const LABELS = { DROP: "LOAD", REMSAMPLE: "SAMPLE", SET: "SET", ADD: "DEL" };
const LIMIT = 200;

class History {
    constructor(limit) {
        this.records = [];
        this.limit = limit === undefined ? LIMIT : limit;
    }

    push(record) {
        if (record === null || record === undefined) {
            return false;
        }
        this.records.push(record);
        while (this.records.length > this.limit) {
            this.records.shift();
        }
        return true;
    }

    empty() {
        return this.records.length === 0;
    }

    size() {
        return this.records.length;
    }

    pop() {
        if (this.records.length === 0) {
            return null;
        }
        return this.records.pop();
    }

    label_of(record) {
        const label = LABELS[record.op];
        return label === undefined ? "NONE" : label;
    }

    apply(store, record) {
        const tid = record.id;
        if (record.op === "DROP") {
            store.drop(tid);
            return true;
        }
        const track = store.get(tid);
        if (track === null) {
            return false;
        }
        if (record.op === "REMSAMPLE") {
            return track.del_sample(record.ms);
        }
        if (record.op === "SET") {
            return track.set_sample(record.ms, record.bpm);
        }
        if (record.op === "ADD") {
            return track.insert_sample(record.ms, record.bpm);
        }
        return false;
    }
}

module.exports = { History };
