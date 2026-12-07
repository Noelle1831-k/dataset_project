"use strict";

const prs = require("./parser");
const store = require("./store");

function playerLine(player) {
  return "PLAYER " + player.name + " " + player.team + " " + player.attack + " " +
    player.defense + " " + player.stamina + " " + player.points;
}

function stateLine(state) {
  return "STATE tick=" + state.tick + "/" + state.totalTicks +
    " home=" + state.home + ":" + state.score.HOME +
    " away=" + state.away + ":" + state.score.AWAY +
    " momentum=" + state.momentum +
    " weather=" + state.weather + " venue=" + state.venue +
    " players=" + state.players.length;
}

function query(state, args) {
  if (!state.ready) {
    return ["ERR NOINIT"];
  }
  if (args.length < 1) {
    return ["ERR ARGS"];
  }
  const sub = prs.upper(args[0]);
  if (sub === "SCORE" && args.length === 1) {
    return ["SCORE " + state.home + " " + state.score.HOME + " " +
      state.away + " " + state.score.AWAY];
  }
  if (sub === "TICKS" && args.length === 1) {
    return ["TICKS " + state.tick + " " + state.totalTicks];
  }
  if (sub === "PLAYER" && args.length === 2) {
    const found = store.findPlayer(state, args[1]);
    if (found === null) {
      return ["ERR PLAYER"];
    }
    return [playerLine(found)];
  }
  if (sub === "ROSTER" && args.length === 2) {
    const side = store.teamSide(state, args[1]);
    if (side === null) {
      return ["ERR TEAM"];
    }
    const squad = store.roster(state, side);
    const lines = ["ROSTER " + args[1] + " " + squad.length];
    for (let index = 0; index < squad.length; index += 1) {
      lines.push(playerLine(squad[index]));
    }
    return lines;
  }
  if (sub === "EVENTS" && args.length === 2) {
    const wanted = prs.parseStrictInt(args[1], 1, 1000);
    if (wanted === null) {
      return ["ERR RANGE"];
    }
    let started = state.events.length - wanted;
    if (started < 0) {
      started = 0;
    }
    const picked = state.events.slice(started);
    const lines = ["EVENTS " + picked.length];
    for (let index = 0; index < picked.length; index += 1) {
      lines.push("EVENT " + picked[index].tick + " " + picked[index].text);
    }
    return lines;
  }
  return ["ERR SUB"];
}

module.exports = { playerLine, stateLine, query };
