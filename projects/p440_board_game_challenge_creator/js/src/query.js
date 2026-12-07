"use strict";

const { ParseError } = require("./parser");

function infoLine(challenge) {
  return "CHALLENGE " + challenge.id + " " + challenge.name + " " + challenge.minp + " " +
    challenge.maxp + " " + challenge.difficulty + " " + challenge.mode + " " +
    challenge.target + " " + challenge.budget + " " + challenge.missionOrder.length + " " +
    challenge.playOrder.length;
}

function missionLines(challenge, requiredOnly) {
  const lines = [];
  for (let i = 0; i < challenge.missionOrder.length; i += 1) {
    const mid = challenge.missionOrder[i];
    const mission = challenge.missions.get(mid);
    if (requiredOnly && mission.required === 0) {
      continue;
    }
    lines.push("MISSION " + mid + " " + mission.points + " " + mission.cost + " " + mission.required);
  }
  return lines;
}

function playLine(play) {
  return "PLAY " + play.pid + " " + play.raw + " " + play.bonus + " " + play.total + " " +
    play.extra + " " + play.missionCost + " " + play.spend + " " + play.valid;
}

function selectPlays(challenge, view) {
  let selected;
  if (view === "PLAYS" || view === "INFO") {
    selected = challenge.playOrder.slice();
  } else if (view === "VALID") {
    selected = challenge.playOrder.filter((pid) => challenge.plays.get(pid).valid === 1);
  } else if (view === "INVALID") {
    selected = challenge.playOrder.filter((pid) => challenge.plays.get(pid).valid === 0);
  } else {
    throw new ParseError("BAD_ARGS");
  }
  return selected;
}

function answer(challenge, view) {
  if (view === "INFO") {
    return [infoLine(challenge)];
  }
  if (view === "MISSIONS") {
    return missionLines(challenge, false);
  }
  if (view === "PLAYS" || view === "VALID" || view === "INVALID") {
    const selected = selectPlays(challenge, view);
    return selected.map((pid) => playLine(challenge.plays.get(pid)));
  }
  throw new ParseError("BAD_ARGS");
}

module.exports = { infoLine, missionLines, playLine, selectPlays, answer };
