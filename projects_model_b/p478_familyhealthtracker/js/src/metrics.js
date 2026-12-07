"use strict";

const { roleName } = require("./domain");

function bmiTenths(member) {
  return Math.floor((member.weight10 * 10000) /
    (member.heightCm * member.heightCm));
}

function healthScore(member) {
  let score = 100;
  const bmi = bmiTenths(member);
  if (bmi >= 300) {
    score -= 20;
  } else if (bmi > 249) {
    score -= Math.min(20, Math.floor(((bmi - 249) * 10) / 50));
  } else if (bmi < 185) {
    score -= Math.min(20, Math.floor(((185 - bmi) * 10) / 50));
  }
  if (member.bpSys !== null) {
    if (member.bpSys >= 140) {
      score -= 20;
    } else if (member.bpSys >= 130) {
      score -= 10;
    }
  }
  if (member.bpDia !== null) {
    if (member.bpDia >= 90) {
      score -= 20;
    } else if (member.bpDia >= 80) {
      score -= 10;
    }
  }
  if (member.steps === null) {
    score -= 5;
  } else if (member.goal > 0 && member.steps >= member.goal) {
    score += 10;
  } else if (member.goal > 0 && member.steps * 2 < member.goal) {
    score -= 10;
  }
  return Math.max(0, Math.min(100, score));
}

function metricValue(member, metric) {
  if (metric === "score") {
    return healthScore(member);
  }
  if (metric === "bmi") {
    return bmiTenths(member);
  }
  if (metric === "steps") {
    return member.steps === null ? -1 : member.steps;
  }
  if (metric === "weight") {
    return member.weight10;
  }
  return member.logs;
}

function formatTenths(value) {
  return `${Math.floor(value / 10)}.${value % 10}`;
}

function metricText(member, metric) {
  if (metric === "bmi") {
    return formatTenths(bmiTenths(member));
  }
  if (metric === "weight") {
    return formatTenths(member.weight10);
  }
  return String(metricValue(member, metric));
}

function rankLine(position, member, metric) {
  const score = healthScore(member);
  if (metric === "score") {
    return `RANK pos=${position} id=${member.id} score=${score}`;
  }
  return `RANK pos=${position} id=${member.id} ${metric}=${metricText(member, metric)} score=${score}`;
}

function memberReport(member, appointments, nextDay) {
  let bp = "--/--";
  if (member.bpSys !== null && member.bpDia !== null) {
    bp = `${member.bpSys}/${member.bpDia}`;
  }
  const steps = member.steps === null ? "--" : String(member.steps);
  const nextText = nextDay === null ? "--" : String(nextDay);
  return `REPORT id=${member.id} name=${member.name} age=${member.age} role=${roleName(member.role)} bmi=${formatTenths(bmiTenths(member))} score=${healthScore(member)} logs=${member.logs} goal=${member.goal} weight=${formatTenths(member.weight10)} height=${member.heightCm} bp=${bp} steps=${steps} next_appt=${nextText} appts=${appointments}`;
}

function rollup(members) {
  if (members.length === 0) {
    return [0, 0, 0, 0];
  }
  const scores = members.map((member) => healthScore(member))
    .sort((left, right) => left - right);
  let total = 0;
  for (const score of scores) {
    total += score;
  }
  const mean = Math.floor(total / scores.length);
  const middle = Math.floor(scores.length / 2);
  const median = scores.length % 2 === 0
    ? Math.floor((scores[middle - 1] + scores[middle]) / 2)
    : scores[middle];
  const p90 = scores[Math.floor((9 * (scores.length - 1)) / 10)];
  let outliers = 0;
  for (const score of scores) {
    if (score < 60) {
      outliers += 1;
    }
  }
  return [mean, median, p90, outliers];
}

function summaryLine(members) {
  const [mean, median, p90, outliers] = rollup(members);
  return `SUMMARY count=${members.length} mean_score=${mean} median_score=${median} p90_score=${p90} outliers=${outliers}`;
}

module.exports = {
  bmiTenths,
  healthScore,
  metricValue,
  formatTenths,
  rankLine,
  memberReport,
  rollup,
  summaryLine,
};
