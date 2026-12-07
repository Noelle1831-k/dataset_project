const store = require("./store");

const HISTORY_LIMIT = 64;

function cloneCanvas(canvas) {
  const clone = {};
  const keys = Object.keys(canvas);
  for (let i = 0; i < keys.length; i += 1) {
    const key = keys[i];
    if (key === "mask") {
      clone[key] = canvas[key].slice();
    } else {
      clone[key] = canvas[key];
    }
  }
  return clone;
}

function record(state, cid) {
  const canvas = store.findCanvas(state, cid);
  let snapshot = null;
  if (canvas !== null) {
    snapshot = cloneCanvas(canvas);
  }
  state.history.push({ id: cid, snap: snapshot });
  if (state.history.length > HISTORY_LIMIT) {
    state.history.shift();
  }
}

function depth(state) {
  return state.history.length;
}

function undo(state) {
  if (state.history.length === 0) {
    return { cid: null, err: "EMPTY_HISTORY" };
  }
  const entry = state.history.pop();
  const cid = entry.id;
  if (entry.snap === null) {
    store.dropCanvas(state, cid);
    return { cid, err: null };
  }
  state.canvases[cid] = entry.snap;
  if (state.ids.indexOf(cid) < 0) {
    state.ids.push(cid);
  }
  store.restoreIds(state);
  return { cid, err: null };
}

module.exports = {
  HISTORY_LIMIT,
  cloneCanvas,
  record,
  depth,
  undo,
};
