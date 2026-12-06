const { record } = require("./history");
const { replaceAll } = require("./query");
const store = require("./store");

function commandOpen(workspace, history, docId, title) {
    if (docId <= 0) {
        return "ERR ID";
    }
    if (store.findDoc(workspace, docId) !== undefined) {
        return "ERR EXISTS";
    }
    record(workspace, history, docId);
    store.putDoc(workspace, new store.Doc(docId, title));
    return "OK OPEN " + docId + " " + title;
}

function commandWrite(workspace, history, docId, pos, text) {
    const doc = store.findDoc(workspace, docId);
    if (doc === undefined) {
        return "ERR NOENT";
    }
    if (pos > doc.lines.length) {
        return "ERR RANGE";
    }
    record(workspace, history, docId);
    const count = store.writeLine(doc, pos, text);
    return "OK WRITE " + docId + " " + pos + " " + count;
}

function commandErase(workspace, history, docId, pos) {
    const doc = store.findDoc(workspace, docId);
    if (doc === undefined) {
        return "ERR NOENT";
    }
    if (pos >= doc.lines.length) {
        return "ERR RANGE";
    }
    record(workspace, history, docId);
    const count = store.deleteLine(doc, pos);
    return "OK ERASE " + docId + " " + pos + " " + count;
}

function commandReplace(workspace, history, docId, start, end, needle, replacement) {
    const doc = store.findDoc(workspace, docId);
    if (doc === undefined) {
        return "ERR NOENT";
    }
    if (start > end || end >= doc.lines.length) {
        return "ERR RANGE";
    }
    if (needle === "") {
        return "ERR EMPTY";
    }
    record(workspace, history, docId);
    let total = 0;
    for (let index = start; index <= end; index += 1) {
        const result = replaceAll(doc.lines[index], needle, replacement);
        doc.lines[index] = result.text;
        total += result.count;
    }
    return "OK REPLACE " + docId + " " + total;
}

module.exports = { commandOpen, commandWrite, commandErase, commandReplace };
