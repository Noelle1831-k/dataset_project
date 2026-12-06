const store = require("./store");

class History {
    constructor() {
        this.entries = [];
    }
}

function record(workspace, history, docId) {
    const doc = store.findDoc(workspace, docId);
    const snapshot = doc === undefined ? null : store.cloneDoc(doc);
    history.entries.push({ docId, existed: doc !== undefined, snapshot });
}

function undo(workspace, history, steps) {
    let undone = 0;
    while (undone < steps && history.entries.length > 0) {
        const entry = history.entries.pop();
        store.removeDoc(workspace, entry.docId);
        if (entry.existed) {
            store.putDoc(workspace, store.cloneDoc(entry.snapshot));
        }
        undone += 1;
    }
    return undone;
}

function historyDepth(history) {
    return history.entries.length;
}

module.exports = { History, record, undo, historyDepth };
