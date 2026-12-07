"use strict";

const parser = require("./parser");
const query = require("./query");

function urgencyScore(task) {
  const deadlinePart = Math.floor(task.deadline / 10);
  const durationPart = Math.floor(task.duration / 2);
  return task.priority * 10000 - deadlinePart - durationPart;
}

function compareRank(a, b) {
  const scoreA = urgencyScore(a);
  const scoreB = urgencyScore(b);
  if (scoreA !== scoreB) {
    return scoreB - scoreA;
  }
  if (a.deadline !== b.deadline) {
    return a.deadline - b.deadline;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function ranked(state, limit) {
  const tasks = query.pendingTasks(state).sort(compareRank);
  const chosen = tasks.slice(0, limit);
  const lines = ["RANK " + chosen.length];
  for (let index = 0; index < chosen.length; index += 1) {
    const task = chosen[index];
    const score = urgencyScore(task);
    lines.push("R " + (index + 1) + " " + task.id + " " + task.priority +
      " " + task.duration + " " + task.deadline + " " + score);
  }
  return lines;
}

function rankCommand(state, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const limit = parser.parseUint(tokens[1], 1, 500);
  if (limit === null) {
    return ["ERR ARG"];
  }
  return ranked(state, limit);
}

module.exports = {
  urgencyScore: urgencyScore,
  compareRank: compareRank,
  ranked: ranked,
  rankCommand: rankCommand,
};
