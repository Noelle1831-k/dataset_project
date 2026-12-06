const store = require("./store");

function scoreParts(doc) {
    let chars = 0;
    let words = 0;
    let indent = 0;
    let empty = 0;
    for (const line of doc.lines) {
        chars += line.length;
        const trimmed = line.trim();
        if (trimmed !== "") {
            words += trimmed.split(/\s+/).length;
        }
        if (line.length === 0) {
            empty += 1;
        } else if (line[0] === " " || line[0] === "\t") {
            indent += 1;
        }
    }
    return { chars, words, indent, empty };
}

function scoreDoc(doc) {
    const parts = scoreParts(doc);
    const base = 5 * parts.chars + 20 * doc.lines.length + 7 * parts.words;
    return base + 3 * parts.indent + 11 * parts.empty;
}

function compareRows(left, right) {
    if (left.score !== right.score) {
        return right.score - left.score;
    }
    return left.docId - right.docId;
}

function rankDocs(workspace, limit) {
    const entries = [];
    for (const docId of store.docIds(workspace)) {
        const doc = store.findDoc(workspace, docId);
        entries.push({ score: scoreDoc(doc), docId, title: doc.title });
    }
    entries.sort(compareRows);
    return entries.slice(0, limit);
}

module.exports = { scoreParts, scoreDoc, compareRows, rankDocs };
