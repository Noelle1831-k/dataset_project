"use strict";

const parser = require("./parser");

function sortByGid(games) {
  const ordered = games.slice();
  let index = 1;
  while (index < ordered.length) {
    const current = ordered[index];
    let cursor = index - 1;
    while (cursor >= 0 && ordered[cursor].gid > current.gid) {
      ordered[cursor + 1] = ordered[cursor];
      cursor -= 1;
    }
    ordered[cursor + 1] = current;
    index += 1;
  }
  return ordered;
}

function listGames(st, args) {
  if (args.length !== 1) {
    return ["ERR USAGE"];
  }
  const tid = args[0];
  if (!parser.validId(tid)) {
    return ["ERR BAD_ID"];
  }
  const team = st.findTeam(tid);
  if (team === null) {
    return ["ERR NO_TEAM"];
  }
  const games = sortByGid(st.gamesOf(tid));
  if (games.length === 0) {
    return ["OK LIST EMPTY"];
  }
  const lines = [];
  for (let i = 0; i < games.length; i += 1) {
    const game = games[i];
    let line = "GAME " + game.gid + " " + game.tid;
    line += " " + String(game.goals) + " " + String(game.assists);
    line += " " + String(game.shots) + " " + String(game.poss);
    lines.push(line);
  }
  return lines;
}

module.exports = { listGames, sortByGid };
