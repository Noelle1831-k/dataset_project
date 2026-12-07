"use strict";

function record(st, kind, fid, before, extra) {
  st.history.push({ kind, id: fid, before, extra });
}

function depth(st) {
  return st.history.length;
}

function cmdUndo(st) {
  if (st.history.length === 0) {
    return { line: "ERR NO_UNDO", ok: false };
  }
  const entry = st.history.pop();
  if (entry.kind === "frame") {
    const idx = st.indexOf(entry.id);
    if (idx >= 0) {
      st.removeAt(idx);
    }
  } else if (entry.kind === "delete") {
    const frame = entry.extra.frame;
    let at = entry.extra.idx;
    if (at > st.frames.length) {
      at = st.frames.length;
    }
    if (at < 0) {
      at = 0;
    }
    st.frames.splice(at, 0, frame);
  } else {
    const frame = st.find(entry.id);
    if (frame !== null && entry.before !== null) {
      frame.restore(entry.before);
    }
  }
  return { line: "OK UNDO " + entry.kind + " " + entry.id, ok: true };
}

function peekKind(st) {
  if (st.history.length === 0) {
    return "-";
  }
  return st.history[st.history.length - 1].kind;
}

module.exports = { record, depth, cmdUndo, peekKind };
