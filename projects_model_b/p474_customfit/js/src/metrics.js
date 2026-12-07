"use strict";

const { readInt, validId } = require("./lexer");

function rounds(values) {
  if (values.length === 0) {
    return { mean: 0, median: 0, p90: 0, min: 0, max: 0 };
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  const total = ordered.reduce((sum, value) => sum + value, 0);
  const mean = Math.floor(total / size);
  let median;
  if (size % 2 === 1) {
    median = ordered[Math.floor(size / 2)];
  } else {
    median = Math.floor((ordered[size / 2 - 1] + ordered[size / 2]) / 2);
  }
  const rank = Math.floor((90 * size + 99) / 100) - 1;
  return { mean, median, p90: ordered[rank], min: ordered[0], max: ordered[size - 1] };
}

function reportUser(repo, args) {
  for (const key of Object.keys(args)) {
    if (key !== "user") return ["ERR FIELD"];
  }
  if (args.user === undefined) return ["ERR VALUE"];
  if (!validId(args.user)) return ["ERR VALUE"];
  const user = repo.getUser(args.user);
  if (!user) return ["ERR NOT_FOUND"];
  let loads = [];
  let planId = "none";
  let state = "NONE";
  if (user.plan) {
    loads = user.plan.sessions.map((session) => session.load);
    planId = user.plan.planId;
    state = user.plan.revision === user.revision ? "ACTIVE" : "STALE";
  }
  const stats = rounds(loads);
  const totalLoad = user.plan ? user.plan.totalLoad : 0;
  const score = Math.floor(totalLoad * user.adherence / 100);
  const lines = [
    "OK REPORT " + args.user,
    "PROFILE id=" + user.userId + " level=" + user.level + " goal=" + user.goal +
      " days=" + user.days + " minutes=" + user.minutes + " equipment=" + user.equipment +
      " adherence=" + user.adherence,
    "PLAN " + planId + " sessions=" + loads.length + " rest=" + (7 - user.days) +
      " weekly=" + (user.plan ? user.plan.weeklyMinutes : 0) + " load=" + totalLoad +
      " state=" + state,
    "LOAD mean=" + stats.mean + " median=" + stats.median + " p90=" + stats.p90 +
      " min=" + stats.min + " max=" + stats.max,
    "SCORE value=" + score,
    "PROGRESS user=" + user.revision + " plan=" + (user.plan ? user.plan.revision : 0),
  ];
  if (!user.plan) {
    lines.push("ALERT NO_PLAN");
  } else if (state === "STALE") {
    lines.push("ALERT PLAN_STALE");
  }
  if (user.adherence < 40) lines.push("ALERT LOW_ADHERENCE");
  if (totalLoad >= 150) lines.push("ALERT HIGH_LOAD");
  return lines;
}

module.exports = { rounds, reportUser };
