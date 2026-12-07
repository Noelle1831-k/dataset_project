const store = require("./store");

function backgroundLabel(canvas) {
  if (canvas.newbg === "") {
    return "-";
  }
  return canvas.newbg;
}

function showLine(canvas) {
  const parts = [
    "OK",
    canvas.id,
    String(canvas.w),
    String(canvas.h),
    canvas.bg,
    backgroundLabel(canvas),
    String(canvas.subject),
    String(store.coverageBp(canvas)),
    String(canvas.applied),
  ];
  return parts.join(" ");
}

function cmdShow(state, cid) {
  const canvas = store.findCanvas(state, cid);
  if (canvas === null) {
    return ["ERR NOT_FOUND"];
  }
  return [showLine(canvas)];
}

function selectByCoverage(state, floor) {
  const ordered = state.ids.slice();
  ordered.sort();
  const picked = [];
  for (let i = 0; i < ordered.length; i += 1) {
    const cid = ordered[i];
    const canvas = state.canvases[cid];
    const score = store.coverageBp(canvas);
    if (score < floor) {
      continue;
    }
    picked.push(canvas);
  }
  return picked;
}

module.exports = {
  backgroundLabel,
  showLine,
  cmdShow,
  selectByCoverage,
};
