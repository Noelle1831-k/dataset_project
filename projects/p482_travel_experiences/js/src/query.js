const { parseInteger, validCategory } = require("./parser");

function find(store, hist, tokens) {
  if (tokens.length !== 5) {
    return ["ERR ARGS"];
  }
  const cat = tokens[1];
  if (cat !== "ALL" && !validCategory(cat)) {
    return ["ERR ARGS"];
  }
  const maxCost = parseInteger(tokens[2], 0, 100000000);
  const minRating = parseInteger(tokens[3], 0, 10000);
  const limit = parseInteger(tokens[4], 0, 50);
  if (maxCost === null || minRating === null || limit === null) {
    return ["ERR ARGS"];
  }
  const hits = [];
  for (const exp of store.exps) {
    if (!exp.active) {
      continue;
    }
    if (cat !== "ALL" && exp.cat !== cat) {
      continue;
    }
    if (exp.cost > maxCost || exp.rating < minRating) {
      continue;
    }
    hits.push(exp);
  }
  hits.sort((a, b) => {
    if (a.rating !== b.rating) {
      return b.rating - a.rating;
    }
    if (a.cost !== b.cost) {
      return a.cost - b.cost;
    }
    return a.eid < b.eid ? -1 : a.eid > b.eid ? 1 : 0;
  });
  const shown = hits.slice(0, limit);
  const lines = ["COUNT " + shown.length];
  for (const exp of shown) {
    lines.push(exp.line());
  }
  return lines;
}

module.exports = { find };
