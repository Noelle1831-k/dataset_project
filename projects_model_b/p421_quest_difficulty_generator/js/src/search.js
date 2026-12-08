"use strict";
// Predicate selection, stable multi-key sorting, and filter output.
const { GRADES } = require("./domain");
const { reject, intField, requireKeys } = require("./lexer");

function selectQuests(repository, fields) {
  requireKeys(fields, ["tier", "min_score", "max_score", "grade"]);
  const tier = intField(fields, "tier", 1, 5, undefined);
  const minimum = intField(fields, "min_score", 0, 9999, undefined);
  const maximum = intField(fields, "max_score", 0, 9999, undefined);
  const grade = Object.hasOwn(fields, "grade") ? fields.grade : undefined;
  if (grade !== undefined && !GRADES.includes(grade)) reject("BAD_ARG");
  if (minimum !== undefined && maximum !== undefined && minimum > maximum) reject("BAD_ARG");

  const matches = repository.all().filter((quest) => {
    if (tier !== undefined && quest.tier !== tier) return false;
    if (minimum !== undefined && quest.score < minimum) return false;
    if (maximum !== undefined && quest.score > maximum) return false;
    if (grade !== undefined && quest.grade !== grade) return false;
    return true;
  });
  matches.sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    if (left.qid < right.qid) return -1;
    if (left.qid > right.qid) return 1;
    return 0;
  });
  return matches;
}

function renderFilter(repository, fields) {
  const matches = selectQuests(repository, fields);
  const lines = [`OK FILTER count=${matches.length}`];
  for (const quest of matches) {
    lines.push(`QUEST id=${quest.qid} score=${quest.score} grade=${quest.grade} tier=${quest.tier}`);
  }
  return { lines, stop: false };
}

module.exports = { selectQuests, renderFilter };
