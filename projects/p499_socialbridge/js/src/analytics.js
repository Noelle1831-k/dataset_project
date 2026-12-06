"use strict";

const store = require("./store");

function topField(state) {
  if (state.profiles.size === 0) {
    return "none";
  }
  const counts = new Map();
  for (const profile of state.profiles.values()) {
    const field = profile.field;
    counts.set(field, (counts.get(field) || 0) + 1);
  }
  const fields = Array.from(counts.keys());
  fields.sort((left, right) => {
    if (left < right) {
      return -1;
    }
    if (left > right) {
      return 1;
    }
    return 0;
  });
  let best = "none";
  let bestCount = -1;
  for (const field of fields) {
    const count = counts.get(field);
    if (count > bestCount) {
      best = field;
      bestCount = count;
    }
  }
  return best;
}

function computeStats(state) {
  let users = 0;
  let pros = 0;
  let students = 0;
  let scoreTotal = 0;
  let capTotal = 0;
  for (const profile of state.profiles.values()) {
    users += 1;
    scoreTotal += profile.score;
    if (profile.role === "pro") {
      pros += 1;
      capTotal += profile.cap;
    } else {
      students += 1;
    }
  }
  let pending = 0;
  let accepted = 0;
  let declined = 0;
  for (const req of state.requests.values()) {
    if (req.status === "pending") {
      pending += 1;
    } else if (req.status === "accepted") {
      accepted += 1;
    } else {
      declined += 1;
    }
  }
  const resolved = accepted + declined;
  const average = users > 0 ? Math.floor(scoreTotal / users) : 0;
  const rate = resolved > 0 ? Math.floor((accepted * 10000) / resolved) : 0;
  const fill = capTotal > 0 ? Math.floor((accepted * 10000) / capTotal) : 0;
  return {
    users, pros, students, requests: state.requests.size, pending,
    accepted, declined, messages: state.messages.size, average,
    topField: topField(state), rate, fill,
  };
}

function runStats(state, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  const value = computeStats(state);
  return "STATS users=" + String(value.users) +
    " pros=" + String(value.pros) +
    " students=" + String(value.students) +
    " requests=" + String(value.requests) +
    " pending=" + String(value.pending) +
    " accepted=" + String(value.accepted) +
    " declined=" + String(value.declined) +
    " messages=" + String(value.messages) +
    " avg_score=" + String(value.average) +
    " top_field=" + value.topField +
    " accept_rate=" + String(value.rate) +
    " fill=" + String(value.fill);
}

module.exports = {
  topField,
  computeStats,
  runStats,
};
