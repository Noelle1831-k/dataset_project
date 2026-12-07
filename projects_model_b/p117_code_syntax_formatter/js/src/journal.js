"use strict";

const MAX_HISTORY = 64;

function createJournal() {
  const history = new Map();

  function record(record) {
    const bucket = history.get(record.ident) || [];
    bucket.push({
      ident: record.ident,
      lang: record.lang,
      indent: record.indent,
      code: record.code,
      revision: record.revision,
      status: record.status,
      score: record.score,
      lines: record.lines,
      depth: record.depth,
      grade: record.grade,
    });
    if (bucket.length > MAX_HISTORY) bucket.shift();
    history.set(record.ident, bucket);
    return bucket.length;
  }

  function rewind(ident, steps) {
    const bucket = history.get(ident) || [];
    if (steps < 1 || bucket.length < steps) throw new Error("range");
    let target = null;
    for (let index = 0; index < steps; index += 1) {
      target = bucket.pop();
    }
    history.set(ident, bucket);
    return target;
  }

  function depth(ident) {
    return (history.get(ident) || []).length;
  }

  function forget(ident) {
    history.delete(ident);
  }

  return { record, rewind, depth, forget };
}

module.exports = { MAX_HISTORY, createJournal };
