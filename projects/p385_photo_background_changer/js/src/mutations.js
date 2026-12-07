const history = require("./history");
const store = require("./store");

function cmdSubject(state, cid, x, y, rw, rh) {
  const canvas = store.findCanvas(state, cid);
  if (canvas === null) {
    return "NOT_FOUND";
  }
  const right = x + rw;
  const bottom = y + rh;
  if (right > canvas.w || bottom > canvas.h) {
    return "RANGE";
  }
  history.record(state, cid);
  let row = y;
  while (row < bottom) {
    let col = x;
    while (col < right) {
      store.putPixel(canvas, col, row, 1);
      col += 1;
    }
    row += 1;
  }
  canvas.version += 1;
  return null;
}

function neighbourTotal(canvas, x, y) {
  let total = store.getPixel(canvas, x, y);
  total += store.getPixel(canvas, x - 1, y);
  total += store.getPixel(canvas, x + 1, y);
  total += store.getPixel(canvas, x, y - 1);
  total += store.getPixel(canvas, x, y + 1);
  return total;
}

function morphOnce(canvas, grow) {
  const w = canvas.w;
  const h = canvas.h;
  const fresh = [];
  let subject = 0;
  for (let y = 0; y < h; y += 1) {
    for (let x = 0; x < w; x += 1) {
      let keep = 0;
      if (grow) {
        keep = neighbourTotal(canvas, x, y) >= 1 ? 1 : 0;
      } else {
        keep = neighbourTotal(canvas, x, y) === 5 ? 1 : 0;
      }
      fresh.push(keep);
      if (keep) {
        subject += 1;
      }
    }
  }
  canvas.mask = fresh;
  canvas.subject = subject;
  return subject;
}

function cmdRefine(state, cid, mode, steps) {
  const canvas = store.findCanvas(state, cid);
  if (canvas === null) {
    return "NOT_FOUND";
  }
  if (canvas.subject === 0) {
    return "NO_SUBJECT";
  }
  history.record(state, cid);
  const grow = mode === "grow";
  let done = 0;
  while (done < steps) {
    morphOnce(canvas, grow);
    if (canvas.subject === 0) {
      break;
    }
    if (store.isFull(canvas)) {
      break;
    }
    done += 1;
  }
  canvas.version += 1;
  return null;
}

function cmdApply(state, cid, color) {
  const canvas = store.findCanvas(state, cid);
  if (canvas === null) {
    return "NOT_FOUND";
  }
  if (canvas.subject === 0) {
    return "NO_SUBJECT";
  }
  history.record(state, cid);
  canvas.newbg = color;
  canvas.applied = 1;
  canvas.version += 1;
  return null;
}

function cmdDrop(state, cid) {
  const canvas = store.findCanvas(state, cid);
  if (canvas === null) {
    return "NOT_FOUND";
  }
  history.record(state, cid);
  store.dropCanvas(state, cid);
  return null;
}

module.exports = {
  cmdSubject,
  neighbourTotal,
  morphOnce,
  cmdRefine,
  cmdApply,
  cmdDrop,
};
