"use strict";

function medianValue(values) {
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  let index = Math.floor(values.length * percent / 100);
  if (index >= values.length) {
    index = values.length - 1;
  }
  return values[index];
}

function renderStats(registry) {
  const athletes = registry.all();
  const count = athletes.length;
  const lines = [`STATS athletes=${count} sports=${registry.sportsCount()} ` +
    `matches=${registry.totalMatches()}`];
  if (count === 0) {
    lines.push("METRIC avg_skill_bp=0 median_skill=0 p90_skill=0 outliers=0");
    lines.push("LEADER id=0 matches=0 skill=0");
    return lines;
  }
  const skills = athletes.map((athlete) => athlete.skill).sort((a, b) => a - b);
  const totalSkill = skills.reduce((total, value) => total + value, 0);
  const averageBp = Math.floor(totalSkill * 100 / count);
  const median = medianValue(skills);
  const p90 = percentile(skills, 90);
  let outliers = 0;
  for (const value of skills) {
    if (Math.abs(value - median) >= 3) {
      outliers += 1;
    }
  }
  lines.push(`METRIC avg_skill_bp=${averageBp} median_skill=${median} ` +
    `p90_skill=${p90} outliers=${outliers}`);
  const leader = athletes.slice().sort((a, b) =>
    b.matches - a.matches || b.skill - a.skill || a.id - b.id)[0];
  lines.push(`LEADER id=${leader.id} matches=${leader.matches} skill=${leader.skill}`);
  const bySport = {};
  for (const athlete of athletes) {
    bySport[athlete.sport] = (bySport[athlete.sport] || 0) + 1;
  }
  for (const sport of Object.keys(bySport).sort()) {
    lines.push(`SPORT ${sport} ${bySport[sport]}`);
  }
  return lines;
}

module.exports = { medianValue, percentile, renderStats };
