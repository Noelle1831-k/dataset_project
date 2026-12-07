const { parseInteger, validCategory } = require("./parser");

function scoreOf(store, exp) {
  const weight = store.prefs[exp.cat] || 0;
  return Math.floor(exp.rating * (10000 + weight) / 10000);
}

function recommend(store, hist, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARGS"];
  }
  const cat = tokens[1];
  if (cat !== "ALL" && !validCategory(cat)) {
    return ["ERR ARGS"];
  }
  const k = parseInteger(tokens[2], 1, 50);
  if (k === null) {
    return ["ERR ARGS"];
  }
  const pairs = [];
  for (const exp of store.exps) {
    if (!exp.active || exp.seats <= 0) {
      continue;
    }
    if (cat !== "ALL" && exp.cat !== cat) {
      continue;
    }
    pairs.push({ score: scoreOf(store, exp), eid: exp.eid });
  }
  if (pairs.length === 0) {
    return ["ERR EMPTY"];
  }
  pairs.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    return a.eid < b.eid ? -1 : a.eid > b.eid ? 1 : 0;
  });
  const shown = pairs.slice(0, k);
  const lines = ["RCOUNT " + shown.length];
  for (let i = 0; i < shown.length; i += 1) {
    lines.push("RANK " + (i + 1) + " " + shown[i].eid + " " + shown[i].score);
  }
  return lines;
}

module.exports = { scoreOf, recommend };
