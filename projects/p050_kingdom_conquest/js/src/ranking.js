"use strict";

function targetScore(target) {
  return Math.floor((target.loot * 100) / (target.defense + 1));
}

function collect(kingdom) {
  const rows = [];
  for (const target of kingdom.targets) {
    if (target.conquered) {
      continue;
    }
    rows.push({
      id: target.id,
      name: target.name,
      score: targetScore(target),
      loot: target.loot,
      defense: target.defense,
    });
  }
  return rows;
}

function compareRows(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  return left.id - right.id;
}

function rank(kingdom, limit) {
  const rows = collect(kingdom).sort(compareRows);
  const lines = [];
  for (const row of rows) {
    if (lines.length >= limit) {
      break;
    }
    const position = lines.length + 1;
    lines.push(
      "RANK " + position + " id=" + row.id + " name=" + row.name +
      " score=" + row.score + " loot=" + row.loot + " defense=" + row.defense
    );
  }
  if (lines.length === 0) {
    return ["RANK EMPTY"];
  }
  return lines;
}

module.exports = { targetScore, collect, compareRows, rank };
