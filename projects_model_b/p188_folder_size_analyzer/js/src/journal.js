"use strict";

const { JOURNAL_CAP, ERR_BAD_ARG } = require("./lexer");
const { copyFolder } = require("./domain");

function createJournal(capacity = JOURNAL_CAP) {
  const records = [];

  function push(record) {
    records.push(record);
    if (records.length > capacity) {
      records.shift();
    }
  }

  function recordAdd(folder) {
    push({ kind: "add", folder: copyFolder(folder) });
  }

  function recordUpdate(folder, oldSize, oldFiles) {
    push({ kind: "update", folder: copyFolder(folder),
      oldSize, oldFiles });
  }

  function recordRemove(folder) {
    push({ kind: "remove", folder: copyFolder(folder) });
  }

  function length() {
    return records.length;
  }

  function rollback(steps, registry) {
    if (steps < 1 || steps > records.length) {
      return { reverted: 0, error: ERR_BAD_ARG };
    }
    const tail = records.slice(records.length - steps).reverse();
    for (const record of tail) {
      if (record.kind === "add") {
        registry.remove(record.folder.fid);
      } else if (record.kind === "update") {
        registry.update(record.folder.fid, record.oldSize, record.oldFiles);
      } else if (record.kind === "remove") {
        registry.add(copyFolder(record.folder));
      }
    }
    records.splice(records.length - steps, steps);
    return { reverted: steps, error: null };
  }

  return { recordAdd, recordUpdate, recordRemove, length, rollback };
}

module.exports = { createJournal };
