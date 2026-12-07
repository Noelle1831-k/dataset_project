const store = require("./store");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  const low = ordered[mid - 1];
  const high = ordered[mid];
  return Math.floor((low + high) / 2);
}

function summarise(state) {
  const canvases = state.ids.map((cid) => state.canvases[cid]);
  let totalPixels = 0;
  let totalSubject = 0;
  let applied = 0;
  const scores = [];
  for (let i = 0; i < canvases.length; i += 1) {
    const canvas = canvases[i];
    totalPixels += store.canvasArea(canvas);
    totalSubject += canvas.subject;
    scores.push(store.coverageBp(canvas));
    if (canvas.applied) {
      applied += 1;
    }
  }
  const count = canvases.length;
  let meanBp = 0;
  if (count > 0) {
    meanBp = Math.floor((totalSubject * 10000) / totalPixels);
  }
  let maxBp = 0;
  if (scores.length > 0) {
    maxBp = Math.max.apply(null, scores);
  }
  return {
    count,
    pixels: totalPixels,
    subject: totalSubject,
    mean: meanBp,
    median: medianOf(scores),
    max: maxBp,
    applied,
  };
}

function statsLine(state) {
  const info = summarise(state);
  const parts = [
    "OK",
    String(info.count),
    String(info.pixels),
    String(info.subject),
    String(info.mean),
    String(info.median),
    String(info.max),
    String(info.applied),
  ];
  return parts.join(" ");
}

module.exports = {
  medianOf,
  summarise,
  statsLine,
};
