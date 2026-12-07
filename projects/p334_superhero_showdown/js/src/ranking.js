const { parseBounded } = require("./parser");
const { activeHeroes } = require("./store");

function compareHeroes(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.wins !== right.wins) {
    return right.wins - left.wins;
  }
  if (left.power !== right.power) {
    return right.power - left.power;
  }
  if (left.id < right.id) {
    return -1;
  }
  return left.id > right.id ? 1 : 0;
}

function rankedHeroes(store) {
  const heroes = activeHeroes(store);
  heroes.sort(compareHeroes);
  return heroes;
}

function topReport(store, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARG";
  }
  const limit = parseBounded(tokens[2], 0, 256);
  if (limit.code !== null) {
    return "ERR " + limit.code;
  }
  const visible = rankedHeroes(store).slice(0, limit.value);
  const lines = ["TOP " + visible.length];
  let position = 1;
  for (const hero of visible) {
    lines.push("RANK " + position + " " + hero.id + " " + hero.name + " " + hero.score);
    position += 1;
  }
  return lines.join("\n");
}

function bestHero(store) {
  const ordered = rankedHeroes(store);
  return ordered.length === 0 ? null : ordered[0];
}

module.exports = { compareHeroes, rankedHeroes, topReport, bestHero };
