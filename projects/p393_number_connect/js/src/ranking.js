const query = require("./query");

function centreDistance(store, r, c) {
  return Math.abs(2 * r - (store.rows + 1)) + Math.abs(2 * c - (store.cols + 1));
}

function rankCandidates(store, limit) {
  const expected = query.nextValue(store);
  if (expected === 0) {
    return [];
  }
  const following = expected + 1;
  const scored = [];
  const cells = query.candidateCells(store);
  for (let index = 0; index < cells.length; index += 1) {
    const cell = cells[index];
    const lookahead = query.mobility(store, cell.r, cell.c, following);
    const distance = centreDistance(store, cell.r, cell.c);
    scored.push({
      r: cell.r,
      c: cell.c,
      value: cell.value,
      mobility: lookahead,
      distance,
    });
  }
  scored.sort((a, b) => {
    if (a.mobility !== b.mobility) {
      return b.mobility - a.mobility;
    }
    if (a.distance !== b.distance) {
      return a.distance - b.distance;
    }
    if (a.r !== b.r) {
      return a.r - b.r;
    }
    return a.c - b.c;
  });
  const take = Math.min(limit, scored.length);
  const result = [];
  for (let index = 0; index < take; index += 1) {
    const item = scored[index];
    result.push({
      rank: index + 1,
      r: item.r,
      c: item.c,
      value: item.value,
      mobility: item.mobility,
    });
  }
  return result;
}

module.exports = { centreDistance, rankCandidates };
