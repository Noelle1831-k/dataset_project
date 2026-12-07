// Predicate scans, stable ordering, and bounded top-K rendering.
const { SKILLS } = require("./lexer");

function scoreOf(member, skill) {
  return member.skills[SKILLS.indexOf(skill)];
}

function compareIds(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function ranked(members, skill) {
  return members.slice().sort((left, right) => {
    const delta = scoreOf(right, skill) - scoreOf(left, skill);
    return delta !== 0 ? delta : compareIds(left, right);
  });
}

function inRange(members, skill, low, high) {
  const selected = members.filter((member) => {
    const score = scoreOf(member, skill);
    return score >= low && score <= high;
  });
  return ranked(selected, skill);
}

function formatFilter(skill, members, low, high) {
  const selected = inRange(members, skill, low, high);
  const lines = ["FILTER skill=" + skill + " count=" + selected.length];
  for (const member of selected) {
    lines.push("MEMBER id=" + member.id + " score=" + scoreOf(member, skill));
  }
  return lines;
}

function formatLeaderboard(skill, members, limit) {
  const ordered = ranked(members, skill);
  const top = ordered.slice(0, limit);
  const lines = ["LEADERBOARD skill=" + skill + " entries=" + top.length];
  let position = 1;
  for (const member of top) {
    lines.push("RANK pos=" + position + " id=" + member.id + " score=" + scoreOf(member, skill));
    position += 1;
  }
  return lines;
}

module.exports = { scoreOf, compareIds, ranked, inRange, formatFilter, formatLeaderboard };
