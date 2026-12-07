"use strict";

const { CliError, readInt, readEnum, readId, readLabel, requireArgs } = require("./lexer");
const {
  COLORS, DEFAULT_COLOR, DEFAULT_NODE_WEIGHT, DEFAULT_LINK_WEIGHT,
  createNode, createEdge, applyUpdate
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function commit(before, lines) {
    journal.remember(before);
    return lines;
  }

  function add(args) {
    requireArgs(args, ["id", "label", "color", "weight"], ["id", "label"]);
    const ident = readId(args, "id");
    const label = readLabel(args, "label");
    const color = readEnum(args, "color", COLORS, DEFAULT_COLOR);
    const weight = readInt(args, "weight", DEFAULT_NODE_WEIGHT, 0, 100);
    const before = registry.clone();
    registry.addNode(createNode(ident, label, color, weight));
    return commit(before, [`OK ADD id=${ident}`]);
  }

  function link(args) {
    requireArgs(args, ["src", "dst", "label", "weight"], ["src", "dst", "label"]);
    const src = readId(args, "src");
    const dst = readId(args, "dst");
    const label = readLabel(args, "label");
    const weight = readInt(args, "weight", DEFAULT_LINK_WEIGHT, 0, 100);
    const before = registry.clone();
    registry.addEdge(createEdge(src, dst, label, weight));
    return commit(before, [`OK LINK src=${src} dst=${dst} weight=${weight}`]);
  }

  function update(args) {
    requireArgs(args, ["id", "label", "color", "weight"], ["id"]);
    if (!["label", "color", "weight"].some((key) =>
      Object.prototype.hasOwnProperty.call(args, key))) {
      throw new CliError("BAD_ARG");
    }
    const ident = readId(args, "id");
    const node = registry.nodes.get(ident);
    if (node === undefined) {
      throw new CliError("NOT_FOUND");
    }
    const label = Object.prototype.hasOwnProperty.call(args, "label")
      ? readLabel(args, "label", false) : undefined;
    const color = Object.prototype.hasOwnProperty.call(args, "color")
      ? readEnum(args, "color", COLORS, null) : undefined;
    const weight = Object.prototype.hasOwnProperty.call(args, "weight")
      ? readInt(args, "weight", null, 0, 100) : undefined;
    const before = registry.clone();
    applyUpdate(node, label, color, weight);
    return commit(before, [`OK UPDATE id=${ident}`]);
  }

  function remove(args) {
    requireArgs(args, ["id"], ["id"]);
    const ident = readId(args, "id");
    const before = registry.clone();
    const removed = registry.removeNode(ident);
    return commit(before, [`OK REMOVE id=${ident} edges=${removed}`]);
  }

  function rollback(args) {
    requireArgs(args, ["steps"], ["steps"]);
    const steps = readInt(args, "steps", undefined, 1, 1000);
    if (journal.available() === 0) {
      throw new CliError("EMPTY");
    }
    journal.rollback(registry, steps);
    return [`OK ROLLBACK steps=${steps}`];
  }

  return { registry, journal, add, link, update, remove, rollback };
}

module.exports = { createEngine };
