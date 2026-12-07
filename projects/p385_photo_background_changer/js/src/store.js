const MAX_CANVASES = 32;

function newStore() {
  return { ids: [], canvases: {}, history: [] };
}

function canvasCount(state) {
  return state.ids.length;
}

function findCanvas(state, cid) {
  if (!Object.prototype.hasOwnProperty.call(state.canvases, cid)) {
    return null;
  }
  return state.canvases[cid];
}

function makeCanvas(cid, w, h, bg) {
  const mask = [];
  for (let i = 0; i < w * h; i += 1) {
    mask.push(0);
  }
  return {
    id: cid,
    w,
    h,
    bg,
    newbg: "",
    mask,
    subject: 0,
    applied: 0,
    version: 0,
  };
}

function addCanvas(state, cid, w, h, bg) {
  const canvas = makeCanvas(cid, w, h, bg);
  state.canvases[cid] = canvas;
  state.ids.push(cid);
  return canvas;
}

function dropCanvas(state, cid) {
  if (Object.prototype.hasOwnProperty.call(state.canvases, cid)) {
    delete state.canvases[cid];
  }
  const at = state.ids.indexOf(cid);
  if (at >= 0) {
    state.ids.splice(at, 1);
    return true;
  }
  return false;
}

function restoreIds(state) {
  const ordered = Object.keys(state.canvases).slice();
  ordered.sort();
  state.ids = ordered;
}

function canvasArea(canvas) {
  return canvas.w * canvas.h;
}

function getPixel(canvas, x, y) {
  if (x < 0 || y < 0 || x >= canvas.w || y >= canvas.h) {
    return 0;
  }
  return canvas.mask[y * canvas.w + x];
}

function putPixel(canvas, x, y, value) {
  const index = y * canvas.w + x;
  const old = canvas.mask[index];
  if (old === value) {
    return 0;
  }
  canvas.mask[index] = value;
  if (value) {
    canvas.subject += 1;
    return 1;
  }
  canvas.subject -= 1;
  return -1;
}

function coverageBp(canvas) {
  const area = canvasArea(canvas);
  if (area <= 0) {
    return 0;
  }
  return Math.floor((canvas.subject * 10000) / area);
}

function isFull(canvas) {
  return canvas.subject >= canvasArea(canvas);
}

module.exports = {
  MAX_CANVASES,
  newStore,
  canvasCount,
  findCanvas,
  makeCanvas,
  addCanvas,
  dropCanvas,
  restoreIds,
  canvasArea,
  getPixel,
  putPixel,
  coverageBp,
  isFull,
};
