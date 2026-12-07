class History {
    constructor(limit = 512) {
        this.limit = limit;
        this.entries = [];
    }

    record(action, fileId, before) {
        const entry = { action, fileId, before };
        this.entries.push(entry);
        while (this.entries.length > this.limit) {
            this.entries.shift();
        }
        return entry;
    }

    pop() {
        if (this.entries.length === 0) {
            return null;
        }
        return this.entries.pop();
    }

    depth() {
        return this.entries.length;
    }

    isEmpty() {
        return this.entries.length === 0;
    }

    clear() {
        while (this.entries.length > 0) {
            this.entries.pop();
        }
    }
}

function undoLast(store, history) {
    const entry = history.pop();
    if (entry === null) {
        return "ERR EMPTY";
    }
    if (entry.action === "add") {
        if (store.remove(entry.fileId) === null) {
            return "ERR NOTFOUND";
        }
    } else if (!store.restore(entry.before)) {
        return "ERR CAP";
    }
    return "OK UNDO " + entry.fileId;
}

module.exports = { History, undoLast };
