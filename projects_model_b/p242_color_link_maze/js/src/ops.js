"use strict";

const { MAX_DIM, MAX_ID, lexId, lexInt, lexPos } = require("./lexer");
const { adjacent, colorName, inBounds, makeBlock, makeLink, parseColor } = require("./domain");

function createOperations(registry, journal) {
  function init(tokens) {
    if (tokens.length !== 3) return ["ERR ARG_COUNT"];
    const width = lexInt(tokens[1], 1, MAX_DIM);
    const height = lexInt(tokens[2], 1, MAX_DIM);
    if (width === undefined || height === undefined) return ["ERR RANGE"];
    registry.reset(width, height);
    journal.clear();
    return ["OK INIT W=" + width + " H=" + height];
  }

  function place(tokens) {
    if (tokens.length !== 5) return ["ERR ARG_COUNT"];
    const id = lexId(tokens[1]);
    if (id === undefined) return ["ERR ID"];
    const color = parseColor(tokens[2]);
    if (color === undefined) return ["ERR COLOR"];
    const row = lexPos(tokens[3]);
    const col = lexPos(tokens[4]);
    if (row === undefined || col === undefined) return ["ERR SYNTAX"];
    if (!inBounds(row, col, registry.getWidth(), registry.getHeight())) return ["ERR RANGE"];
    if (registry.find(id) !== undefined) return ["ERR DUP_ID"];
    if (registry.occupied(row, col)) return ["ERR OCCUPIED"];
    journal.record("PLACE", registry.snapshot());
    registry.addBlock(makeBlock(id, color, row, col));
    return ["OK PLACE id=" + id + " color=" + tokens[2].toUpperCase() + " cell=" + row + "," + col];
  }

  function link(tokens) {
    if (tokens.length !== 3) return ["ERR ARG_COUNT"];
    const first = lexId(tokens[1]);
    const second = lexId(tokens[2]);
    if (first === undefined || second === undefined) return ["ERR ID"];
    const a = registry.find(first);
    const b = registry.find(second);
    if (a === undefined || b === undefined) return ["ERR UNKNOWN_BLOCK"];
    if (first === second) return ["ERR SELF_LINK"];
    if (a.color !== b.color) return ["ERR COLOR_MISMATCH"];
    if (!adjacent(a, b)) return ["ERR NOT_ADJACENT"];
    const lo = Math.min(first, second);
    const hi = Math.max(first, second);
    if (registry.hasLink(lo, hi)) return ["ERR DUP_LINK"];
    journal.record("LINK", registry.snapshot());
    registry.addLink(makeLink(lo, hi, a.color));
    return ["OK LINK a=" + lo + " b=" + hi + " color=" + colorName(a.color)];
  }

  function undo() {
    const item = journal.undo();
    if (item === undefined) return ["ERR EMPTY"];
    registry.restore(item.snapshot);
    return ["OK UNDO action=" + item.action + " remaining=" + journal.size()];
  }

  return { init, place, link, undo };
}

module.exports = { createOperations };
