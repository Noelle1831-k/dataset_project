"use strict";

const P = require("./parser");
const S = require("./store");
const Q = require("./query");

const GOAL_PREF = {
  strength: ["push", "pull", "legs"],
  endurance: ["cardio", "legs", "core"],
  weightloss: ["cardio", "core", "legs"],
  mobility: ["core", "pull", "legs"],
};

function score(exercise, member) {
  let diff = exercise.intensity - member.level;
  if (diff < 0) {
    diff = -diff;
  }
  let total = 1000 + (300 - 60 * diff);
  const minutes = exercise.minutes;
  if (minutes <= 30) {
    total += 150;
  } else if (minutes <= 60) {
    total += 75;
  } else {
    total += 25;
  }
  const prefs = GOAL_PREF[member.goal];
  for (let i = 0; i < prefs.length; i += 1) {
    if (prefs[i] === exercise.muscle) {
      total += 200;
      break;
    }
  }
  if (exercise.equip !== "none") {
    total += 250;
  }
  return total;
}

function pickBest(pool, member, chosenIds, remaining) {
  let best = null;
  let bestScore = -1;
  for (let i = 0; i < pool.length; i += 1) {
    const exercise = pool[i];
    if (chosenIds[exercise.id] === 1) {
      continue;
    }
    if (exercise.minutes > remaining) {
      continue;
    }
    const current = score(exercise, member);
    if (current > bestScore) {
      best = exercise;
      bestScore = current;
    } else if (current === bestScore && best !== null) {
      if (exercise.id < best.id) {
        best = exercise;
      }
    }
  }
  return best;
}

function buildPlan(store, member) {
  let remaining = member.budget;
  const chosen = [];
  const chosenIds = Object.create(null);
  const pool = Q.collectEligible(store, member, null);
  for (let m = 0; m < P.MUSCLES.length; m += 1) {
    if (chosen.length >= S.PLAN_LIMIT) {
      break;
    }
    const muscle = P.MUSCLES[m];
    let best = null;
    let bestScore = -1;
    for (let i = 0; i < pool.length; i += 1) {
      const exercise = pool[i];
      if (exercise.muscle !== muscle) {
        continue;
      }
      if (chosenIds[exercise.id] === 1) {
        continue;
      }
      if (exercise.minutes > remaining) {
        continue;
      }
      const current = score(exercise, member);
      if (current > bestScore) {
        best = exercise;
        bestScore = current;
      } else if (current === bestScore && best !== null) {
        if (exercise.id < best.id) {
          best = exercise;
        }
      }
    }
    if (best !== null) {
      chosen.push(best);
      chosenIds[best.id] = 1;
      remaining -= best.minutes;
    }
  }
  while (chosen.length < S.PLAN_LIMIT) {
    const best = pickBest(pool, member, chosenIds, remaining);
    if (best === null) {
      break;
    }
    chosen.push(best);
    chosenIds[best.id] = 1;
    remaining -= best.minutes;
  }
  return chosen;
}

function cmdPlan(store, toks) {
  if (toks.length !== 2) {
    return ["ERR BAD_ARGS"];
  }
  const memberId = toks[1];
  if (memberId.length === 0 || memberId.length > P.ID_LIMIT) {
    return ["ERR BAD_ID"];
  }
  if (S.findMember(store, memberId) === null) {
    return ["ERR NO_MEMBER"];
  }
  const member = S.findMember(store, memberId);
  if (!member.hasBudget) {
    return ["ERR NO_BUDGET"];
  }
  const plan = buildPlan(store, member);
  if (plan.length === 0) {
    return ["ERR NO_PLAN"];
  }
  let total = 0;
  for (let i = 0; i < plan.length; i += 1) {
    total += plan[i].minutes;
  }
  const lines = ["PLAN " + memberId + " " + String(plan.length) + " " + String(total)];
  for (let i = 0; i < plan.length; i += 1) {
    const exercise = plan[i];
    lines.push("EX " + exercise.id + " " + exercise.muscle + " " + String(exercise.minutes));
  }
  return lines;
}

function parseRankK(token) {
  if (token.length === 0 || token.length > 4) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return value;
}

function cmdRank(store, toks) {
  if (toks.length !== 3) {
    return ["ERR BAD_ARGS"];
  }
  const memberId = toks[1];
  if (memberId.length === 0 || memberId.length > P.ID_LIMIT) {
    return ["ERR BAD_ID"];
  }
  const k = parseRankK(toks[2]);
  if (k === null) {
    return ["ERR BAD_NUM"];
  }
  if (k < 1 || k > 20) {
    return ["ERR RANGE"];
  }
  const member = S.findMember(store, memberId);
  if (member === null) {
    return ["ERR NO_MEMBER"];
  }
  const pool = Q.collectEligible(store, member, null);
  const ordered = pool.slice();
  ordered.sort(function (left, right) {
    const a = score(left, member);
    const b = score(right, member);
    if (a !== b) {
      return b - a;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  const shown = ordered.slice(0, k);
  const lines = ["RANK " + memberId + " " + String(shown.length)];
  for (let i = 0; i < shown.length; i += 1) {
    const exercise = shown[i];
    lines.push(String(i + 1) + " " + exercise.id + " " + String(score(exercise, member)));
  }
  return lines;
}

module.exports = { GOAL_PREF, score, pickBest, buildPlan, cmdPlan, cmdRank };
