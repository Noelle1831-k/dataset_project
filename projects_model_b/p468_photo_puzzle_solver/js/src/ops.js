"use strict";

const { makePiece, pieceFit, pieceState } = require("./domain");
const { decodeCategory, decodeId, parseInteger } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function sameKeys(fields, allowed) {
  const keys = Object.keys(fields);
  return keys.length === allowed.length && allowed.every((key) => Object.prototype.hasOwnProperty.call(fields, key));
}

function applyRegister(registry, journal, fields) {
  if (!sameKeys(fields, ["id", "slot", "rot", "cat"])) return ["ERR SYNTAX"];
  const id = decodeId(fields);
  const cat = decodeCategory(fields);
  const slot = parseInteger(fields.slot, 1, 999);
  const rot = parseInteger(fields.rot, 0, 3);
  if (id.error || cat.error || slot === null || rot === null) return ["ERR ARG"];
  if (registry.find(id.value) !== undefined) return ["ERR DUP"];
  journal.record(registry);
  registry.add(makePiece(id.value, cat.value, slot, rot));
  return [`OK REGISTER id=${id.value} pieces=${registry.size()}`];
}

function applyPlace(registry, journal, fields) {
  if (!sameKeys(fields, ["id", "slot", "rot"])) return ["ERR SYNTAX"];
  const id = decodeId(fields);
  const slot = parseInteger(fields.slot, 1, 999);
  const rot = parseInteger(fields.rot, 0, 3);
  if (id.error || slot === null || rot === null) return ["ERR ARG"];
  const piece = registry.find(id.value);
  if (piece === undefined) return ["ERR NOT_FOUND"];
  const other = registry.occupant(slot);
  if (other !== undefined && other.id !== id.value) return ["ERR OCCUPIED"];
  journal.record(registry);
  registry.place(piece, slot, rot);
  return [`OK PLACE id=${id.value} slot=${slot} rot=${rot} state=${pieceState(piece)} fit=${pieceFit(piece)}`];
}

function applyRotate(registry, journal, fields) {
  if (!sameKeys(fields, ["id", "by"])) return ["ERR SYNTAX"];
  const id = decodeId(fields);
  const turns = parseInteger(fields.by, 1, 3);
  if (id.error || turns === null) return ["ERR ARG"];
  const piece = registry.find(id.value);
  if (piece === undefined) return ["ERR NOT_FOUND"];
  journal.record(registry);
  piece.rot = (piece.rot + turns) % 4;
  piece.turns += 1;
  return [`OK ROTATE id=${id.value} rot=${piece.rot} turns=${piece.turns} fit=${pieceFit(piece)}`];
}

function applyHint(registry, journal, fields) {
  if (!sameKeys(fields, ["id"])) return ["ERR SYNTAX"];
  const id = decodeId(fields);
  if (id.error) return ["ERR ARG"];
  const piece = registry.find(id.value);
  if (piece === undefined) return ["ERR NOT_FOUND"];
  if (pieceState(piece) === "solved") return ["ERR SOLVED"];
  journal.record(registry);
  piece.hints += 1;
  return [`OK HINT id=${id.value} slot=${piece.targetSlot} rot=${piece.targetRot} hints=${piece.hints}`];
}

function applyRollback(registry, journal, fields) {
  if (!sameKeys(fields, ["n"])) return ["ERR SYNTAX"];
  const count = parseInteger(fields.n, 1, 100);
  if (count === null) return ["ERR ARG"];
  if (!journal.canRollback(count)) return ["ERR RANGE"];
  const depth = journal.rollback(registry, count);
  return [`OK ROLLBACK n=${count} depth=${depth} pieces=${registry.size()}`];
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  function handle(command, fields) {
    if (command === "REGISTER") return applyRegister(registry, journal, fields);
    if (command === "PLACE") return applyPlace(registry, journal, fields);
    if (command === "ROTATE") return applyRotate(registry, journal, fields);
    if (command === "HINT") return applyHint(registry, journal, fields);
    if (command === "ROLLBACK") return applyRollback(registry, journal, fields);
    return null;
  }
  return { registry, journal, handle };
}

module.exports = { createEngine };
