"use strict";
// Stateful domain operations; every handler returns { code, kind, data }.

const { buildPiece, evaluateFit, gradeOf, snapshot } = require("./domain");
const { readEdges, readInt, strayKey } = require("./lexer");

const REGISTER_KEYS = ["id", "row", "col", "edges"];
const PLACE_KEYS = ["id", "rot"];
const ROTATE_KEYS = ["id", "steps"];
const REMOVE_KEYS = ["id"];
const ROLLBACK_KEYS = ["k"];
const STRONG_FIT = 75;
const PERFECT_FIT = 100;

function createOperations(repo, journal) {
  function failure(code) {
    return { code, kind: null, data: null };
  }

  function status(piece) {
    return {
      id: piece.id,
      rot: piece.rot,
      fit: piece.fit,
      grade: gradeOf(piece.fit),
      strong: piece.fit >= STRONG_FIT,
      perfect: piece.fit === PERFECT_FIT,
    };
  }

  function register(cmd) {
    if (strayKey(cmd, REGISTER_KEYS)) {
      return failure("BAD_ARG");
    }
    const id = readInt(cmd, "id", 1, 9999);
    if (id.code) {
      return failure(id.code);
    }
    const row = readInt(cmd, "row", 0, 49);
    if (row.code) {
      return failure(row.code);
    }
    const col = readInt(cmd, "col", 0, 49);
    if (col.code) {
      return failure(col.code);
    }
    const edges = readEdges(cmd, "edges");
    if (edges.code) {
      return failure(edges.code);
    }
    const piece = buildPiece(id.value, row.value, col.value, edges.value);
    const code = repo.add(piece);
    if (code !== null) {
      return failure(code);
    }
    return { code: null, kind: "REGISTER", data: { id: id.value, row: row.value, col: col.value } };
  }

  function place(cmd) {
    if (strayKey(cmd, PLACE_KEYS)) {
      return failure("BAD_ARG");
    }
    const id = readInt(cmd, "id", 1, 9999);
    if (id.code) {
      return failure(id.code);
    }
    const rot = readInt(cmd, "rot", 0, 3, 0);
    if (rot.code) {
      return failure(rot.code);
    }
    const piece = repo.get(id.value);
    if (piece === null) {
      return failure("UNKNOWN_ID");
    }
    if (piece.placed) {
      return failure("ALREADY_PLACED");
    }
    journal.record(piece.id, snapshot(piece));
    piece.rot = rot.value;
    repo.mark(piece, true);
    piece.fit = evaluateFit(piece, repo.lookup());
    return { code: null, kind: "PLACE", data: status(piece) };
  }

  function rotate(cmd) {
    if (strayKey(cmd, ROTATE_KEYS)) {
      return failure("BAD_ARG");
    }
    const id = readInt(cmd, "id", 1, 9999);
    if (id.code) {
      return failure(id.code);
    }
    const steps = readInt(cmd, "steps", 1, 3);
    if (steps.code) {
      return failure(steps.code);
    }
    const piece = repo.get(id.value);
    if (piece === null) {
      return failure("UNKNOWN_ID");
    }
    if (!piece.placed) {
      return failure("NOT_PLACED");
    }
    journal.record(piece.id, snapshot(piece));
    piece.rot = (piece.rot + steps.value) % 4;
    piece.fit = evaluateFit(piece, repo.lookup());
    return { code: null, kind: "ROTATE", data: status(piece) };
  }

  function remove(cmd) {
    if (strayKey(cmd, REMOVE_KEYS)) {
      return failure("BAD_ARG");
    }
    const id = readInt(cmd, "id", 1, 9999);
    if (id.code) {
      return failure(id.code);
    }
    const piece = repo.get(id.value);
    if (piece === null) {
      return failure("UNKNOWN_ID");
    }
    if (!piece.placed) {
      return failure("NOT_PLACED");
    }
    journal.record(piece.id, snapshot(piece));
    repo.mark(piece, false);
    piece.fit = 0;
    return { code: null, kind: "REMOVE", data: { id: piece.id } };
  }

  function rollback(cmd) {
    if (strayKey(cmd, ROLLBACK_KEYS)) {
      return failure("BAD_ARG");
    }
    const count = readInt(cmd, "k", 1, 256);
    if (count.code) {
      return failure(count.code);
    }
    if (journal.size() === 0) {
      return failure("NO_HISTORY");
    }
    const applied = journal.undo(repo, count.value);
    return { code: null, kind: "ROLLBACK", data: { applied, remaining: journal.size() } };
  }

  return { register, place, rotate, remove, rollback };
}

module.exports = { createOperations, STRONG_FIT, PERFECT_FIT };
