"use strict";
// Integer rollups and report formatting.
const { reject, parseId, requireKeys } = require("./lexer");

function summarize(scores) {
  const ordered = scores.slice().sort((left, right) => left - right);
  const count = ordered.length;
  if (count === 0) return { count: 0, mean: 0, median: 0, p90: 0, min: 0, max: 0 };
  let total = 0;
  for (const value of ordered) total += value;
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? ordered[middle]
    : Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
  const rank = Math.floor((90 * count + 99) / 100);
  return {
    count,
    mean: Math.floor(total / count),
    median,
    p90: ordered[rank - 1],
    min: ordered[0],
    max: ordered[count - 1],
  };
}

function renderReport(repository, fields) {
  requireKeys(fields, ["id"]);
  if (Object.hasOwn(fields, "id")) {
    const qid = parseId(fields.id);
    const quest = repository.get(qid);
    if (quest === undefined) reject("NOT_FOUND");
    return {
      lines: [`OK REPORT id=${qid} score=${quest.score} grade=${quest.grade} power=${quest.power} skill=${quest.skill} time=${quest.time} tier=${quest.tier}`],
      stop: false,
    };
  }
  const stats = summarize(repository.all().map((quest) => quest.score));
  return {
    lines: [`OK REPORT count=${stats.count} mean=${stats.mean} median=${stats.median} p90=${stats.p90} min=${stats.min} max=${stats.max}`],
    stop: false,
  };
}

module.exports = { summarize, renderReport };
