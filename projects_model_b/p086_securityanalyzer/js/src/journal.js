"use strict";

const domain = require("./domain");

function createJournal() {
  const entries = [];

  function recordRegister(assetId) {
    entries.push({ kind: "register", assetId, cve: null });
  }

  function recordFinding(assetId, cve) {
    entries.push({ kind: "finding", assetId, cve });
  }

  function recordPatch(assetId, cve) {
    entries.push({ kind: "patch", assetId, cve });
  }

  function size() {
    return entries.length;
  }

  function undoLast(registry) {
    if (entries.length === 0) {
      return false;
    }
    const entry = entries.pop();
    if (entry.kind === "register") {
      registry.removeAsset(entry.assetId);
      return true;
    }
    if (entry.kind === "finding") {
      registry.detach(entry.assetId, entry.cve);
      return true;
    }
    const asset = registry.find(entry.assetId);
    if (asset === undefined || asset.findings[entry.cve] === undefined) {
      return false;
    }
    asset.findings[entry.cve].status = domain.OPEN;
    return true;
  }

  function rollback(registry, count) {
    let done = 0;
    while (done < count) {
      if (!undoLast(registry)) {
        break;
      }
      done += 1;
    }
    return done;
  }

  return { entries, recordRegister, recordFinding, recordPatch, size, undoLast, rollback };
}

module.exports = { createJournal };
