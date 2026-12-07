"use strict";

const parser = require("./parser");

function rankCompare(left, right) {
  if (left.elapsed !== right.elapsed) {
    return right.elapsed - left.elapsed;
  }
  return left.tid - right.tid;
}

function topTasks(store, limit) {
  const ordered = store.ordered();
  ordered.sort(rankCompare);
  const picked = [];
  let index = 0;
  while (index < ordered.length && index < limit) {
    picked.push(ordered[index]);
    index += 1;
  }
  return picked;
}

function runRank(store, args) {
  if (args.length !== 1) {
    return { ok: false, line: "ERR ARGS" };
  }
  const limit = parser.parseRange(args[0], 0, 1000000);
  if (!limit.ok) {
    return { ok: false, line: limit.error };
  }
  const picked = topTasks(store, limit.value);
  const lines = [];
  let position = 1;
  for (let index = 0; index < picked.length; index += 1) {
    const task = picked[index];
    lines.push("R " + position + " " + task.tid + " " + task.elapsed);
    position += 1;
  }
  lines.push("END " + picked.length);
  return { ok: true, line: lines.join("\n") };
}

module.exports = {
  rankCompare: rankCompare,
  topTasks: topTasks,
  runRank: runRank
};
