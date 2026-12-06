"use strict";

const SKILL_SPAN = 10;
const SCORE_OVERLAP_WEIGHT = 2;
const SCORE_PROXIMITY_WEIGHT = 100;


function scoreOf(overlap, gap) {
  let proximity = SKILL_SPAN - gap;
  if (proximity < 0) {
    proximity = 0;
  }
  return overlap * SCORE_OVERLAP_WEIGHT + proximity * SCORE_PROXIMITY_WEIGHT;
}


function compareRows(first, second) {
  if (first.score !== second.score) {
    return second.score - first.score;
  }
  if (first.overlap !== second.overlap) {
    return second.overlap - first.overlap;
  }
  if (first.gap !== second.gap) {
    return first.gap - second.gap;
  }
  if (first.pid < second.pid) {
    return -1;
  }
  if (first.pid > second.pid) {
    return 1;
  }
  return 0;
}


function sortRows(rows) {
  const ordered = rows.slice();
  ordered.sort(compareRows);
  return ordered;
}


function insertRanked(ordered, row, limit) {
  let pos = 0;
  while (pos < ordered.length) {
    if (compareRows(row, ordered[pos]) < 0) {
      break;
    }
    pos += 1;
  }
  if (pos >= limit) {
    return ordered;
  }
  ordered.splice(pos, 0, row);
  while (ordered.length > limit) {
    ordered.pop();
  }
  return ordered;
}


function takeTop(rows, limit) {
  if (limit <= 0) {
    return [];
  }
  if (rows.length <= limit) {
    return sortRows(rows);
  }
  let ordered = [];
  for (let i = 0; i < rows.length; i += 1) {
    ordered = insertRanked(ordered, rows[i], limit);
  }
  return ordered;
}


module.exports = { SKILL_SPAN, scoreOf, compareRows, sortRows, insertRanked, takeTop };
