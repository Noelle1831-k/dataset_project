const query = require("./query");
const store = require("./store");

function rankKey(a, b) {
  const bpA = store.coverageBp(a);
  const bpB = store.coverageBp(b);
  if (bpB !== bpA) {
    return bpB - bpA;
  }
  if (b.subject !== a.subject) {
    return b.subject - a.subject;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function orderByRank(canvases) {
  const ordered = canvases.slice();
  ordered.sort(rankKey);
  return ordered;
}

function rank(state, limit, floor) {
  const candidates = query.selectByCoverage(state, floor);
  const ordered = orderByRank(candidates);
  return ordered.slice(0, limit);
}

function rankLines(state, limit, floor) {
  const picked = rank(state, limit, floor);
  const lines = ["OK " + String(picked.length)];
  for (let i = 0; i < picked.length; i += 1) {
    const canvas = picked[i];
    const score = store.coverageBp(canvas);
    lines.push([
      String(i + 1),
      canvas.id,
      String(score),
      String(canvas.subject),
    ].join(" "));
  }
  return lines;
}

module.exports = {
  rankKey,
  orderByRank,
  rank,
  rankLines,
};
