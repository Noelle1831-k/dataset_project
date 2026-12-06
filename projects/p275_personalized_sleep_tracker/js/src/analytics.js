"use strict";

const { bedDistance, logScore } = require("./ranking");
const { chronoIdeal, maxStreak } = require("./store");

function isqrt(value) {
  if (value <= 0) {
    return 0;
  }
  let low = 0;
  let high = value;
  while (low < high) {
    const mid = Math.floor((low + high + 1) / 2);
    if (mid * mid <= value) {
      low = mid;
    } else {
      high = mid - 1;
    }
  }
  return low;
}

function averages(user) {
  const count = user.logs.length;
  if (count === 0) {
    return { avgDur: 0, avgQ: 0, avgScore: 0, avgBed: 0, count: 0 };
  }
  let totalDur = 0;
  let totalQ = 0;
  let totalScore = 0;
  let totalBed = 0;
  for (const log of user.logs) {
    totalDur += log.duration();
    totalQ += log.quality;
    totalScore += logScore(user, log);
    totalBed += log.bed;
  }
  return {
    avgDur: Math.floor(totalDur / count),
    avgQ: Math.floor(totalQ / count),
    avgScore: Math.floor(totalScore / count),
    avgBed: Math.floor(totalBed / count),
    count: count,
  };
}

function bedSpread(user, meanBed) {
  const count = user.logs.length;
  if (count === 0) {
    return 0;
  }
  let squares = 0;
  for (const log of user.logs) {
    const delta = log.bed - meanBed;
    squares += delta * delta;
  }
  return isqrt(Math.floor(squares / count));
}

function bestLog(user) {
  let best = null;
  let bestScore = -1;
  for (const log of user.logs) {
    const score = logScore(user, log);
    if (score > bestScore || (score === bestScore && best !== null && log.lid < best.lid)) {
      best = log;
      bestScore = score;
    }
  }
  return { best: best, score: bestScore };
}

function handleStats(world, toks) {
  if (toks.length !== 2) {
    console.log("ERR SYNTAX");
    return;
  }
  const user = world.findUser(toks[1]);
  if (user === null) {
    console.log("ERR NOENT");
    return;
  }
  const stats = averages(user);
  if (stats.count === 0) {
    console.log("STAT " + user.uid + " 0 0 0 0 0 0 -1 0");
    return;
  }
  const spread = bedSpread(user, stats.avgBed);
  const streak = maxStreak(user);
  const chosen = bestLog(user);
  console.log("STAT " + user.uid + " " + stats.count + " " + stats.avgDur + " " +
              stats.avgQ + " " + stats.avgScore + " " + spread + " " + streak + " " +
              chosen.best.lid + " " + chosen.score);
}

function recommendations(user) {
  const stats = averages(user);
  if (stats.count === 0) {
    return [{ code: "NODATA", value: 0 }];
  }
  const issues = [];
  const delta = stats.avgDur - user.target;
  if (Math.abs(delta) > 60) {
    issues.push({ code: "DURATION", value: delta });
  }
  const timing = bedDistance(stats.avgBed, chronoIdeal(user.chrono));
  if (timing > 60) {
    issues.push({ code: "BEDTIME", value: stats.avgBed });
  }
  let totalCaf = 0;
  let totalEx = 0;
  for (const log of user.logs) {
    totalCaf += log.caffeine;
    totalEx += log.exercise;
  }
  const avgCaf = Math.floor(totalCaf / stats.count);
  const avgEx = Math.floor(totalEx / stats.count);
  if (avgCaf > 150) {
    issues.push({ code: "CAFFEINE", value: avgCaf });
  }
  if (avgEx < 30) {
    issues.push({ code: "EXERCISE", value: avgEx });
  }
  if (stats.avgQ < 65) {
    issues.push({ code: "QUALITY", value: stats.avgQ });
  }
  if (issues.length === 0) {
    issues.push({ code: "OPTIMAL", value: stats.avgScore });
  }
  return issues;
}

function handleRec(world, toks) {
  if (toks.length !== 2) {
    console.log("ERR SYNTAX");
    return;
  }
  const user = world.findUser(toks[1]);
  if (user === null) {
    console.log("ERR NOENT");
    return;
  }
  const issues = recommendations(user);
  for (const issue of issues) {
    console.log("REC " + user.uid + " " + issue.code + " " + issue.value);
  }
  console.log("END " + issues.length);
}

module.exports = { isqrt, averages, bedSpread, bestLog, handleStats, recommendations, handleRec };
