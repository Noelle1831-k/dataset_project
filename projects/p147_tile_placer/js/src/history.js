"use strict";

function recordPlace(st, pid, r, c, tile, gain) {
  st.history.push({ kind: "P", pid, r, c, tile, delta: gain });
}

function recordRemove(st, pid, r, c, tile, delta) {
  st.history.push({ kind: "R", pid, r, c, tile, delta });
}

function depth(st) {
  return st.history.length;
}

function undoLast(st) {
  if (st.history.length === 0) {
    return "ERR NO_UNDO";
  }
  const entry = st.history.pop();
  if (entry.kind === "P") {
    st.clearCell(entry.r, entry.c);
    st.counts[entry.pid] -= 1;
    st.bump(entry.pid, -entry.delta);
    st.played -= 1;
  } else {
    st.setCell(entry.r, entry.c, entry.tile, entry.pid);
    st.counts[entry.pid] += 1;
    st.bump(entry.pid, -entry.delta);
  }
  st.undone += 1;
  return "OK " + String(st.undone);
}

function cmdUndo(st, args) {
  if (args.length !== 0) {
    return "ERR BAD_ARGS";
  }
  if (st.nPlayers === 0) {
    return "ERR NO_INIT";
  }
  return undoLast(st);
}

module.exports = { recordPlace, recordRemove, depth, undoLast, cmdUndo };
