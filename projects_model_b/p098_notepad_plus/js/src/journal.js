"use strict";

function createJournal() {
  const entries = new Map();

  function record(doc, action) {
    if (!entries.has(doc.docId)) {
      entries.set(doc.docId, []);
    }
    entries.get(doc.docId).push({
      text: doc.text, revision: doc.revision, status: doc.status, action,
    });
  }

  function history(docId) {
    const stack = entries.get(docId);
    return stack === undefined ? 0 : stack.length;
  }

  function undo(doc, steps) {
    const stack = entries.get(doc.docId);
    if (stack === undefined || stack.length < steps) {
      return 0;
    }
    for (let index = 0; index < steps; index += 1) {
      const snapshot = stack.pop();
      doc.text = snapshot.text;
      doc.revision = snapshot.revision;
      doc.status = snapshot.status;
    }
    return steps;
  }

  function discard(docId) {
    entries.delete(docId);
  }

  return { record, history, undo, discard };
}

module.exports = { createJournal };
