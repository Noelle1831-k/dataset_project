"use strict";

const { InputError } = require("./lexer");
const { cloneConfig } = require("./domain");
const { snapshotRegistry } = require("./registry");

function createJournal() {
  let base = null;
  const entries = [];

  function start(repo, config) {
    base = { repo: snapshotRegistry(repo), config: cloneConfig(config) };
  }

  function record(repo, config, label) {
    entries.push({ repo: snapshotRegistry(repo), config: cloneConfig(config), label });
  }

  function depth() {
    return entries.length;
  }

  function rollback(count) {
    if (count < 0) throw new InputError("RANGE", "negative rollback");
    if (count > entries.length) throw new InputError("RANGE", "rollback exceeds history");
    if (count === 0) return null;
    let chosen;
    if (count === entries.length) {
      chosen = base;
      entries.length = 0;
    } else {
      const keep = entries.length - count - 1;
      chosen = entries[keep];
      entries.length = keep + 1;
    }
    return {
      repo: snapshotRegistry(chosen.repo),
      config: cloneConfig(chosen.config),
    };
  }

  function labels() {
    return entries.map((entry) => entry.label);
  }

  function latest() {
    return entries.length === 0 ? "BASE" : entries[entries.length - 1].label;
  }

  return { start, record, depth, rollback, labels, latest };
}

module.exports = { createJournal };
