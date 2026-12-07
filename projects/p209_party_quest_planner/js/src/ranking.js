"use strict";

const parser = require("./parser");
const store = require("./store");

function scoreQuest(state, quest) {
  const need = quest.diff * 100;
  const power = store.teamPower(state, quest);
  const roles = store.roleCoverage(state, quest);
  let ratio = 0;
  if (need > 0) {
    ratio = Math.floor((power * 6000) / need);
  }
  if (ratio > 6000) {
    ratio = 6000;
  }
  let score = ratio + roles * 1000;
  if (score > 10000) {
    score = 10000;
  }
  let hint = "WEAK";
  if (score >= 8000) {
    hint = "READY";
  } else if (score >= 5000) {
    hint = "RISKY";
  }
  return { score, power, roles, need, hint };
}

function cmdEval(state, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const qid = parser.parseInteger(tokens[1]);
  if (qid === null) {
    return ["ERR ARG"];
  }
  if (!state.quests.has(qid)) {
    return ["ERR NOTFOUND"];
  }
  const quest = state.quests.get(qid);
  const info = scoreQuest(state, quest);
  return [
    `EVAL ${qid} SCORE ${info.score} POWER ${info.power} ROLES ${info.roles} NEED ${info.need} STATUS ${info.hint}`
  ];
}

function rankOpen(state, limit) {
  const rows = [];
  for (const qid of store.questIds(state)) {
    const quest = state.quests.get(qid);
    if (quest.status !== store.OPEN) {
      continue;
    }
    const info = scoreQuest(state, quest);
    rows.push({ qid, score: info.score, deadline: quest.deadline, hint: info.hint });
  }
  rows.sort((a, b) => {
    if (b.score !== a.score) {
      return b.score - a.score;
    }
    if (a.deadline !== b.deadline) {
      return a.deadline - b.deadline;
    }
    return a.qid - b.qid;
  });
  const lines = [];
  let shown = 0;
  for (const row of rows) {
    if (shown >= limit) {
      break;
    }
    shown += 1;
    lines.push(`RANK ${shown} ${row.qid} ${row.score} ${row.hint}`);
  }
  lines.push(`OK ${shown}`);
  return lines;
}

function cmdRank(state, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const limit = parser.parseInteger(tokens[1]);
  if (limit === null) {
    return ["ERR ARG"];
  }
  if (!parser.inRange(limit, 1, store.MAX_QUESTS)) {
    return ["ERR RANGE"];
  }
  return rankOpen(state, limit);
}

module.exports = {
  scoreQuest,
  cmdEval,
  cmdRank
};
