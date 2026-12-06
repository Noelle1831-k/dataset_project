"use strict";

const { parseIntStrict, validName } = require("./parser");
const {
  MAX_PLAYERS,
  MAX_PLAYS,
  MAX_FOULS,
  addPlayer,
  findPlayer,
  teamIndex,
  sportName,
} = require("./store");

const PENALTY = [[0, 1, 2], [1, 2, 3], [2, 4, 6]];
const SCORE_MAX = [1, 3, 3];

function doScore(match, teamName, playerName, pointsText) {
  const team = teamIndex(match, teamName);
  if (team < 0) {
    return { lines: ["ERR TEAM"], record: null };
  }
  if (!validName(playerName)) {
    return { lines: ["ERR PLAYER"], record: null };
  }
  const limit = SCORE_MAX[match.sport];
  const points = parseIntStrict(pointsText, 1, limit);
  if (points === null) {
    return { lines: ["ERR POINTS"], record: null };
  }
  let idx = findPlayer(match, playerName);
  if (idx >= 0 && match.players[idx].ejected) {
    return { lines: ["ERR EJECTED"], record: null };
  }
  if (idx >= 0 && match.players[idx].team !== team) {
    return { lines: ["ERR PLAYER"], record: null };
  }
  if (match.plays >= MAX_PLAYS) {
    return { lines: ["ERR CAPACITY"], record: null };
  }
  if (idx < 0) {
    if (match.players.length >= MAX_PLAYERS) {
      return { lines: ["ERR CAPACITY"], record: null };
    }
    idx = addPlayer(match, playerName, team);
  }
  const player = match.players[idx];
  player.pts += points;
  match.score[team] += points;
  match.playLog.push(points);
  match.plays += 1;
  const line = "OK SCORE " + playerName + " team=" + match.teams[team] +
    " pts=" + points + " score=" + match.score[0] + "-" + match.score[1];
  const record = {
    kind: "SCORE",
    player: playerName,
    team,
    points,
    ejected: false,
    yellowBefore: player.yellow,
  };
  return { lines: [line], record };
}

function doFoul(match, teamName, playerName, severityText) {
  const team = teamIndex(match, teamName);
  if (team < 0) {
    return { lines: ["ERR TEAM"], record: null };
  }
  if (!validName(playerName)) {
    return { lines: ["ERR PLAYER"], record: null };
  }
  const severity = parseIntStrict(severityText, 1, 3);
  if (severity === null) {
    return { lines: ["ERR SEVERITY"], record: null };
  }
  let idx = findPlayer(match, playerName);
  if (idx >= 0 && match.players[idx].ejected) {
    return { lines: ["ERR EJECTED"], record: null };
  }
  if (idx >= 0 && match.players[idx].team !== team) {
    return { lines: ["ERR PLAYER"], record: null };
  }
  if (match.fouls >= MAX_FOULS) {
    return { lines: ["ERR CAPACITY"], record: null };
  }
  if (idx < 0) {
    if (match.players.length >= MAX_PLAYERS) {
      return { lines: ["ERR CAPACITY"], record: null };
    }
    idx = addPlayer(match, playerName, team);
  }
  const player = match.players[idx];
  const yellowBefore = player.yellow;
  const penalty = PENALTY[match.sport][severity - 1];
  player.fouls += 1;
  let yellow = yellowBefore;
  let ejected = false;
  if (sportName(match) === "SOCCER" && severity === 2) {
    yellow += 1;
    player.yellow = yellow;
    if (yellow >= 2) {
      ejected = true;
    }
  } else if (severity === 3) {
    ejected = true;
  }
  if (ejected) {
    player.ejected = true;
  }
  const opponent = 1 - team;
  match.score[opponent] += penalty;
  match.fouls += 1;
  const line = "OK FOUL " + playerName + " team=" + match.teams[team] +
    " sev=" + severity + " pen=" + penalty +
    " score=" + match.score[0] + "-" + match.score[1];
  const lines = [line];
  if (ejected) {
    lines.push("EJECT " + playerName);
  }
  return {
    lines,
    record: {
      kind: "FOUL",
      player: playerName,
      team,
      points: penalty,
      ejected,
      yellowBefore,
    },
  };
}

module.exports = { doScore, doFoul };
