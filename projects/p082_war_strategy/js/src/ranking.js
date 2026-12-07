const { error } = require("./parser");

function territoryScore(territory) {
  return territory.value * 2 + territory.garrison + territory.level * 15;
}

function compareEntries(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  return left.tid - right.tid;
}

function rankLines(game, limit) {
  if (limit === null || limit === undefined) {
    return [error("BAD_K")];
  }
  if (limit <= 0 || limit > 64) {
    return [error("BAD_K")];
  }
  const scored = [];
  for (let index = 1; index <= game.n; index += 1) {
    const territory = game.terr[index - 1];
    scored.push({ score: territoryScore(territory), tid: index });
  }
  scored.sort(compareEntries);
  const lines = [];
  const bound = Math.min(limit, scored.length);
  for (let position = 0; position < bound; position += 1) {
    const entry = scored[position];
    lines.push("RANK " + (position + 1) + " " + entry.tid + " " + entry.score);
  }
  return lines;
}

module.exports = { territoryScore, compareEntries, rankLines };
