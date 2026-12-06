"use strict";

const { parseIntStrict } = require("./parser");

function rankCompare(a, b) {
  if (a.pts !== b.pts) {
    return b.pts - a.pts;
  }
  if (a.fouls !== b.fouls) {
    return a.fouls - b.fouls;
  }
  return a.name < b.name ? -1 : (a.name > b.name ? 1 : 0);
}

function topPlayers(match, limit) {
  const ordered = match.players.slice();
  ordered.sort(rankCompare);
  const count = limit < ordered.length ? limit : ordered.length;
  return ordered.slice(0, count);
}

function rankLines(match, text) {
  const limit = parseIntStrict(text, 1, 32);
  if (limit === null) {
    return ["ERR ARGS"];
  }
  const chosen = topPlayers(match, limit);
  const lines = ["RANK " + chosen.length];
  let position = 0;
  for (const player of chosen) {
    position += 1;
    lines.push(position + " " + player.name + " pts=" + player.pts +
      " fouls=" + player.fouls);
  }
  lines.push("END");
  return lines;
}

module.exports = { rankCompare, topPlayers, rankLines };
