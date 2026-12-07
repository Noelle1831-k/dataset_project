const { MAX_HITS, findHit, putHit, dropHit } = require("./store");
const { pushUndo } = require("./history");

function addHit(state, hitId, sound, step, velocity) {
  if (findHit(state, hitId)) {
    return "DUP";
  }
  if (state.hits.size >= MAX_HITS) {
    return "CAP";
  }
  const hit = { id: hitId, sound, step, vel: velocity };
  if (!putHit(state, hit)) {
    return "CAP";
  }
  pushUndo(state, "ADD", hitId, null);
  return null;
}

function setHit(state, hitId, field, value) {
  const old = findHit(state, hitId);
  if (!old) {
    return "NOTFOUND";
  }
  const updated = { ...old };
  updated[field] = value;
  state.hits.set(hitId, updated);
  pushUndo(state, "SET", hitId, { ...old });
  return null;
}

function deleteHit(state, hitId) {
  const old = findHit(state, hitId);
  if (!old) {
    return "NOTFOUND";
  }
  dropHit(state, hitId);
  pushUndo(state, "DEL", hitId, { ...old });
  return null;
}

function changeConfig(state, bpm, swing, grid) {
  state.bpm = bpm;
  state.swing = swing;
  state.grid = grid;
  return "OK";
}

module.exports = { addHit, setHit, deleteHit, changeConfig };
