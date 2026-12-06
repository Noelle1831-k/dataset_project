"use strict";

const { countEjected, sportName, teamIndex } = require("./store");

function stateLines(match, undoDepth) {
  const line = "STATE sport=" + sportName(match) +
    " home=" + match.teams[0] + " away=" + match.teams[1] +
    " score=" + match.score[0] + "-" + match.score[1] +
    " players=" + match.players.length +
    " plays=" + match.plays + " fouls=" + match.fouls +
    " ejected=" + countEjected(match) + " undo=" + undoDepth;
  return [line];
}

function teamPlayers(match, team) {
  const roster = [];
  for (const player of match.players) {
    if (player.team === team) {
      roster.push(player);
    }
  }
  return roster;
}

function teamLines(match, name) {
  const team = teamIndex(match, name);
  if (team < 0) {
    return ["ERR TEAM"];
  }
  const roster = teamPlayers(match, team);
  roster.sort((a, b) => (a.name < b.name ? -1 : (a.name > b.name ? 1 : 0)));
  const lines = ["TEAM " + name + " score=" + match.score[team] +
    " players=" + roster.length];
  for (const player of roster) {
    const flag = player.ejected ? 1 : 0;
    lines.push("P " + player.name + " pts=" + player.pts +
      " fouls=" + player.fouls + " yellow=" + player.yellow +
      " ejected=" + flag);
  }
  lines.push("END");
  return lines;
}

module.exports = { stateLines, teamPlayers, teamLines };
