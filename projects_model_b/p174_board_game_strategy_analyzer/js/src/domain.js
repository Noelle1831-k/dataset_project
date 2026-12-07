"use strict";
const { CliError } = require("./lexer");
const ARCHETYPES = ["AGGRO", "CONTROL", "ECON", "TEMPO"];
function normalizeArchetype(text) {
  const upper = text.toUpperCase();
  return ARCHETYPES.includes(upper) ? upper : null;
}
function rateBps(games, wins) {
  return games === 0 ? 0 : Math.floor((wins * 10000) / games);
}
function makeStrategy(sid, name, archetype, games, wins) {
  if (!sid || !name) throw new CliError("ERR ARG");
  if (!ARCHETYPES.includes(archetype)) throw new CliError("ERR DOMAIN");
  if (games < 0 || wins < 0 || wins > games) throw new CliError("ERR DOMAIN");
  return { id: sid, name, archetype, games, wins, rate: rateBps(games, wins) };
}
function checkDelta(games, wins, dg, dw) {
  const nextGames = games + dg;
  const nextWins = wins + dw;
  if (nextGames < 0 || nextWins < 0 || nextWins > nextGames) throw new CliError("ERR DOMAIN");
  return [nextGames, nextWins];
}
function publicRow(item) {
  return `${item.id} name=${item.name} archetype=${item.archetype} games=${item.games} wins=${item.wins} rate=${item.rate}`;
}
module.exports = { ARCHETYPES, normalizeArchetype, rateBps, makeStrategy, checkDelta, publicRow };
