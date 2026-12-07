// Exact integer statistical rollups and report rendering.
const { SKILLS } = require("./lexer");
const { scoreTotal, goalAchieved } = require("./domain");

function meanBp(member) {
  return scoreTotal(member) * 2500;
}

function medianScore(member) {
  const ordered = member.skills.slice().sort((left, right) => left - right);
  return Math.floor((ordered[1] + ordered[2]) / 2);
}

function extremes(member) {
  let strongest = 0;
  let weakest = 0;
  for (let index = 1; index < SKILLS.length; index += 1) {
    if (member.skills[index] > member.skills[strongest]) strongest = index;
    if (member.skills[index] < member.skills[weakest]) weakest = index;
  }
  return { strong: SKILLS[strongest], weak: SKILLS[weakest] };
}

function reportLines(member) {
  const picked = extremes(member);
  const lines = [
    "REPORT id=" + member.id + " name=" + member.name + " track=" + member.track +
    " sessions=" + member.sessions + " total=" + scoreTotal(member) +
    " mean_bp=" + meanBp(member) + " median=" + medianScore(member) +
    " strongest=" + picked.strong + " weakest=" + picked.weak,
  ];
  for (let index = 0; index < SKILLS.length; index += 1) {
    lines.push("SKILL name=" + SKILLS[index] + " score=" + member.skills[index] +
      " goal=" + member.goals[index] + " achieved=" + (goalAchieved(member, index) ? 1 : 0));
  }
  return lines;
}

function summaryLine(registry) {
  const values = registry.totals();
  return "SUMMARY members=" + registry.size() + " sessions=" + values.sessions + " points=" + values.points;
}

module.exports = { meanBp, medianScore, extremes, reportLines, summaryLine };
