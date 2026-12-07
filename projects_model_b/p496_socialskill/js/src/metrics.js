"use strict";

const domain = require("./domain");

function average(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function adviceCode(pct) {
  if (pct < 2500) return "START_SMALL";
  if (pct < 5000) return "BUILD_ROUTINE";
  if (pct < 7500) return "SEEK_FEEDBACK";
  return "SHARE_EXPERIENCE";
}

function evaluateMetrics(registry, uid) {
  const user = registry.get(uid);
  const total = domain.totalPoints(user);
  const goalTotal = domain.totalGoal(user);
  const totalPct = domain.skillPct(total, goalTotal);
  const lines = [
    "USER " + user.uid + " " + user.name + " focus=" + user.focus +
      " level=" + domain.levelFor(total),
  ];
  for (const skill of domain.SKILLS) {
    const pct = domain.skillPct(user.points[skill], user.goals[skill]);
    lines.push("SKILL " + skill + " pts=" + user.points[skill] + " goal=" +
      user.goals[skill] + " pct=" + pct);
  }
  lines.push("TOTAL pts=" + total + " goal=" + goalTotal + " pct=" + totalPct);
  const weak = domain.weakestSkill(user);
  const gap = Math.max(0, user.goals[weak.skill] - user.points[weak.skill]);
  lines.push("FOCUS " + weak.skill + " gap=" + gap + " pct=" + weak.pct);
  lines.push("ADVICE " + weak.skill + " " + adviceCode(weak.pct));
  const totals = registry.allUsers().map((member) => domain.totalPoints(member));
  lines.push("COMMUNITY members=" + totals.length + " mean=" + average(totals) +
    " median=" + median(totals));
  return lines;
}

module.exports = { average, median, adviceCode, evaluateMetrics };
