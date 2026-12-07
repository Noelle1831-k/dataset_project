"use strict";

const parser = require("./parser");
const store = require("./store");

function doShow(state, fields) {
  if (fields.length !== 2) {
    return ["ERR ARG"];
  }
  const pid = parser.parseInteger(fields[1], 1, 999999);
  if (pid === null) {
    return ["ERR ARG"];
  }
  const player = store.findPlayer(state, pid);
  if (player === null) {
    return ["ERR NO_ID"];
  }
  const lines = ["PLAYER " + pid + " " + player.name + " " + player.team + " " + player.role];
  const matches = Object.keys(player.recs)
    .map((key) => Number(key))
    .sort((left, right) => left - right);
  for (let i = 0; i < matches.length; i += 1) {
    const rec = player.recs[matches[i]];
    lines.push("REC " + matches[i] + " " + rec.points + " " + rec.minutes + " " + rec.assists);
  }
  return lines;
}

function doList(state, fields) {
  if (fields.length > 2) {
    return ["ERR ARG"];
  }
  let team = null;
  if (fields.length === 2) {
    if (!parser.validIdent(fields[1])) {
      return ["ERR ARG"];
    }
    team = fields[1];
  }
  const ids = store.playerIds(state, team);
  const lines = ["LIST " + ids.length];
  for (let i = 0; i < ids.length; i += 1) {
    const player = state.players[ids[i]];
    lines.push("P " + ids[i] + " " + player.name + " " + player.team + " " + player.role);
  }
  return lines;
}

module.exports = { doShow, doList };
