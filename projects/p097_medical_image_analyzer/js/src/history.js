// Undo stack: action recording, inverse replay and batch rewind.
const { parseInteger } = require("./parser");
const { Lesion } = require("./store");

function depth(store) {
  return store.undo.length;
}

function undoLast(store) {
  if (store.undo.length === 0) {
    return false;
  }
  const frame = store.undo.pop();
  if (frame.kind === "uncreate") {
    const removed = store.removeLesion(frame.lid);
    return removed !== null;
  }
  if (frame.kind === "undelete") {
    const snap = frame.lesion;
    store.addLesion(new Lesion(snap.lid, snap.sid, snap.area,
      snap.contrast, snap.margin, snap.count));
    return true;
  }
  if (frame.kind === "restore") {
    const snap = frame.lesion;
    const lesion = store.lesions[snap.lid];
    if (lesion === undefined) {
      return false;
    }
    lesion.area = snap.area;
    lesion.contrast = snap.contrast;
    lesion.margin = snap.margin;
    lesion.count = snap.count;
    lesion.recompute();
    return true;
  }
  return false;
}

function cmdUndo(store, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const count = parseInteger(args[0]);
  if (count === null) {
    return "ERR ARG";
  }
  if (count < 1) {
    return "ERR RANGE";
  }
  let reverted = 0;
  while (reverted < count && depth(store) > 0) {
    if (!undoLast(store)) {
      break;
    }
    reverted += 1;
  }
  if (reverted === 0) {
    return "UNDO 0 none";
  }
  const status = reverted === count ? "ok" : "partial";
  return "UNDO " + reverted + " " + status;
}

function rollbackTo(store, markValue) {
  let reverted = 0;
  while (store.undo.length > markValue) {
    if (!undoLast(store)) {
      break;
    }
    reverted += 1;
  }
  return reverted;
}

module.exports = { depth, undoLast, cmdUndo, rollbackTo };
