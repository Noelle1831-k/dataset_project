const { parseBounded, validToken } = require("./parser");
const { activeHeroes, getHero } = require("./store");

function heroReport(store, tokens) {
  if (tokens.length !== 3 || !validToken(tokens[2])) {
    return "ERR ARG";
  }
  const hero = getHero(store, tokens[2]);
  if (hero === null) {
    return "ERR NO_HERO";
  }
  return "HERO " + hero.id + " " + hero.name + " " + hero.power + " " +
    hero.energy + " " + hero.wins + " " + hero.losses + " " +
    hero.score + " " + hero.streak + " " + (hero.active ? 1 : 0);
}

function rangeReport(store, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARG";
  }
  const low = parseBounded(tokens[2], 0, 9999);
  if (low.code !== null) {
    return "ERR " + low.code;
  }
  const high = parseBounded(tokens[3], 0, 9999);
  if (high.code !== null) {
    return "ERR " + high.code;
  }
  if (low.value > high.value) {
    return "ERR RANGE";
  }
  const matches = activeHeroes(store).filter((hero) =>
    hero.power >= low.value && hero.power <= high.value);
  matches.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  const lines = ["RANGE " + matches.length];
  for (const hero of matches) {
    lines.push("ITEM " + hero.id + " " + hero.name + " " + hero.power + " " + hero.score);
  }
  return lines.join("\n");
}

function findByName(store, tokens) {
  if (tokens.length !== 3 || !validToken(tokens[2])) {
    return "ERR ARG";
  }
  const needle = tokens[2].toLowerCase();
  const found = store.heroes.filter((hero) => hero.name.toLowerCase().includes(needle));
  found.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  const lines = ["FIND " + found.length];
  for (const hero of found) {
    lines.push("ITEM " + hero.id + " " + hero.name + " " + hero.power + " " + hero.score);
  }
  return lines.join("\n");
}

module.exports = { heroReport, rangeReport, findByName };
