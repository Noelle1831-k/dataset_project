"use strict";

const { parseInteger } = require("./parser");

function recommendScore(task) {
  const bonus = task.duration <= 60 ? 50 : 0;
  return task.priority * 1000 + (100 - task.progress) * 5 + bonus;
}

function recommendKey(task) {
  return [-recommendScore(task), task.duration, task.id];
}

function compareKeys(left, right) {
  let i = 0;
  while (i < left.length) {
    if (left[i] < right[i]) {
      return -1;
    }
    if (left[i] > right[i]) {
      return 1;
    }
    i += 1;
  }
  return 0;
}

function rankTasks(store, k) {
  return store
    .ordered()
    .sort((a, b) => compareKeys(recommendKey(a), recommendKey(b)))
    .slice(0, k);
}

function doRecommend(store, args, emit) {
  if (args.length !== 1) {
    emit("ERR ARGS");
    return;
  }
  const k = parseInteger(args[0]);
  if (k === null || k < 0) {
    emit("ERR BAD_INT");
    return;
  }
  const picked = rankTasks(store, k);
  emit(`RECOMMEND ${picked.length}`);
  let rank = 0;
  for (const task of picked) {
    rank += 1;
    emit(`REC ${rank} ${task.id} ${recommendScore(task)} ${task.title}`);
  }
}

module.exports = { doRecommend, recommendScore, recommendKey, rankTasks };
