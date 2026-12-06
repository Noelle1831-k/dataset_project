class Doc {
    constructor(docId, title, lines) {
        this.docId = docId;
        this.title = title;
        this.lines = lines || [];
    }
}

class Workspace {
    constructor() {
        this.docs = new Map();
    }
}

function findDoc(workspace, docId) {
    return workspace.docs.get(docId);
}

function putDoc(workspace, doc) {
    workspace.docs.set(doc.docId, doc);
}

function removeDoc(workspace, docId) {
    return workspace.docs.delete(docId);
}

function cloneDoc(doc) {
    return new Doc(doc.docId, doc.title, doc.lines.slice());
}

function writeLine(doc, pos, text) {
    if (pos < doc.lines.length) {
        doc.lines[pos] = text;
    } else {
        doc.lines.push(text);
    }
    return doc.lines.length;
}

function deleteLine(doc, pos) {
    doc.lines.splice(pos, 1);
    return doc.lines.length;
}

function docIds(workspace) {
    return Array.from(workspace.docs.keys()).sort((left, right) => left - right);
}

module.exports = { Doc, Workspace, findDoc, putDoc, removeDoc, cloneDoc, writeLine, deleteLine, docIds };
