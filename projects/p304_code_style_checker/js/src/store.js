class CodeFile {
    constructor(fileId, lang, loc, indent, depth, docs, unused) {
        this.fileId = fileId;
        this.lang = lang;
        this.loc = loc;
        this.indent = indent;
        this.depth = depth;
        this.docs = docs;
        this.unused = unused;
    }

    snapshot() {
        return [this.lang, this.loc, this.indent, this.depth, this.docs, this.unused];
    }

    restore(state) {
        this.lang = state[0];
        this.loc = state[1];
        this.indent = state[2];
        this.depth = state[3];
        this.docs = state[4];
        this.unused = state[5];
        return this;
    }

    clone() {
        return new CodeFile(this.fileId, ...this.snapshot());
    }
}

class Store {
    constructor(capacity = 1000) {
        this.capacity = capacity;
        this.records = new Map();
    }

    count() {
        return this.records.size;
    }

    contains(fileId) {
        return this.records.has(fileId);
    }

    get(fileId) {
        return this.records.get(fileId);
    }

    add(record) {
        if (this.records.size >= this.capacity || this.records.has(record.fileId)) {
            return false;
        }
        this.records.set(record.fileId, record);
        return true;
    }

    remove(fileId) {
        if (!this.records.has(fileId)) {
            return null;
        }
        const record = this.records.get(fileId);
        this.records.delete(fileId);
        return record;
    }

    restore(record) {
        if (record === null || record === undefined) {
            return false;
        }
        if (!this.records.has(record.fileId) && this.records.size >= this.capacity) {
            return false;
        }
        this.records.set(record.fileId, record.clone());
        return true;
    }

    identifiers() {
        const ids = Array.from(this.records.keys());
        ids.sort((left, right) => (left < right ? -1 : left > right ? 1 : 0));
        return ids;
    }

    values() {
        const rows = [];
        for (const fileId of this.identifiers()) {
            rows.push(this.records.get(fileId));
        }
        return rows;
    }
}

module.exports = { CodeFile, Store };
