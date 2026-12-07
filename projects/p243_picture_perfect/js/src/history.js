"use strict";

const { parseIntStrict } = require("./parser");

function err(code) {
  return "ERR " + code;
}

function record(store, entry) {
  store.history.push(entry);
}

function undoPlace(store, entry) {
  const piece = store.pieces.get(entry.pid);
  if (piece === undefined) {
    return;
  }
  if (piece.pr >= 0) {
    store.unplace(piece);
  }
  if (entry.pr < 0) {
    return;
  }
  if (store.isFree(entry.pr, entry.pc)) {
    store.placeAt(piece, entry.pr, entry.pc);
  }
}

function undoOne(store) {
  const entry = store.history.pop();
  if (entry.kind === "add") {
    store.detach(entry.pid);
  } else if (entry.kind === "place") {
    undoPlace(store, entry);
  } else if (entry.kind === "turn") {
    const piece = store.pieces.get(entry.pid);
    if (piece !== undefined) {
      piece.rot = entry.rot;
    }
  } else if (entry.kind === "remove") {
    store.restorePiece(entry.snap);
  }
}

function cmdUndo(store, tokens) {
  if (tokens.length !== 2) {
    return [err("ARGS")];
  }
  if (!store.initialized) {
    return [err("NO_BOARD")];
  }
  const count = parseIntStrict(tokens[1]);
  if (count === null) {
    return [err("ARGS")];
  }
  if (count < 1) {
    return [err("RANGE")];
  }
  if (store.history.length === 0) {
    return [err("NO_HISTORY")];
  }
  let steps = count;
  if (steps > store.history.length) {
    steps = store.history.length;
  }
  let done = 0;
  while (done < steps) {
    undoOne(store);
    done += 1;
  }
  return ["OK UNDO " + done];
}

module.exports = { record, cmdUndo };
