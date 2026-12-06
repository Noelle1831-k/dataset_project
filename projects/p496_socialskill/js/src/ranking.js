"use strict";

const { clampRange, parseInt10, skillIndex } = require("./parser");
const { rankLine } = require("./analytics");

function collectCandidates(state, skill) {
  const candidates = [];
  for (let i = 0; i < state.users.length; i++) {
    const user = state.users[i];
    const slot = user.skills[skill];
    if (slot.attempts === 0) {
      continue;
    }
    candidates.push({ user: user, slot: slot });
  }
  return candidates;
}

function compareCandidates(a, b) {
  if (a.slot.points !== b.slot.points) {
    return b.slot.points - a.slot.points;
  }
  if (a.slot.attempts !== b.slot.attempts) {
    return a.slot.attempts - b.slot.attempts;
  }
  if (a.user.uid < b.user.uid) {
    return -1;
  }
  if (a.user.uid > b.user.uid) {
    return 1;
  }
  return 0;
}

function rankCommand(state, args) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const skill = skillIndex(args[0]);
  if (skill < 0) {
    return ["ERR SKILL"];
  }
  const limit = clampRange(parseInt10(args[1]), 1, 100);
  if (limit === null) {
    return ["ERR K"];
  }
  const candidates = collectCandidates(state, skill);
  if (candidates.length === 0) {
    return ["RANK EMPTY"];
  }
  candidates.sort(compareCandidates);
  const lines = [];
  let pos = 1;
  for (let i = 0; i < candidates.length; i++) {
    if (pos > limit) {
      break;
    }
    lines.push(rankLine(pos, candidates[i].user, candidates[i].slot));
    pos += 1;
  }
  return lines;
}

module.exports = { collectCandidates, compareCandidates, rankCommand };
