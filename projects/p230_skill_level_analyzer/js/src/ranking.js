"use strict";

const analytics = require("./analytics");

function rankKey(skill) {
  return [-analytics.difficulty(skill), skill.skillId, skill.name];
}

function topSkills(store, limit) {
  const ordered = store.values();
  ordered.sort((left, right) => {
    const leftScore = analytics.difficulty(left);
    const rightScore = analytics.difficulty(right);
    if (leftScore !== rightScore) {
      return rightScore - leftScore;
    }
    return left.skillId - right.skillId;
  });
  if (limit < ordered.length) {
    return ordered.slice(0, limit);
  }
  return ordered;
}

function positionRows(store, limit) {
  const rows = [];
  const chosen = topSkills(store, limit);
  let position = 1;
  for (const skill of chosen) {
    const score = analytics.difficulty(skill);
    rows.push([position, skill, score, analytics.tierFor(score)]);
    position += 1;
  }
  return rows;
}

module.exports = { rankKey, topSkills, positionRows };
