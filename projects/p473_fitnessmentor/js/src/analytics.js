"use strict";

const P = require("./parser");
const S = require("./store");
const Q = require("./query");

function memberReport(store, member) {
  const sessions = S.sessionsFor(store, member.id);
  const count = sessions.length;
  let minutes = 0;
  let load = 0;
  let rpeSum = 0;
  const tally = Object.create(null);
  for (let i = 0; i < sessions.length; i += 1) {
    const sess = sessions[i];
    minutes += sess.minutes;
    load += sess.minutes * sess.rpe;
    rpeSum += sess.rpe;
    const muscle = Q.muscleOf(store, sess.exercise);
    if (muscle.length === 0) {
      continue;
    }
    if (tally[muscle] === undefined) {
      tally[muscle] = 1;
    } else {
      tally[muscle] += 1;
    }
  }
  let avgCenti = 0;
  if (count > 0) {
    avgCenti = Math.floor((rpeSum * 100) / count);
  }
  const unique = Q.distinctExercises(sessions);
  let bestMuscle = "NONE";
  let bestCount = 0;
  const keys = Object.keys(tally).sort();
  for (let i = 0; i < keys.length; i += 1) {
    if (tally[keys[i]] > bestCount) {
      bestMuscle = keys[i];
      bestCount = tally[keys[i]];
    }
  }
  const lines = [];
  lines.push("STATS " + member.id + " SESSIONS " + String(count));
  lines.push("STATS " + member.id + " MINUTES " + String(minutes));
  lines.push("STATS " + member.id + " LOAD " + String(load));
  lines.push("STATS " + member.id + " AVG_RPE_CENTI " + String(avgCenti));
  lines.push("STATS " + member.id + " UNIQUE " + String(unique));
  lines.push("STATS " + member.id + " TOP " + bestMuscle + " " + String(bestCount));
  return lines;
}

function globalReport(store) {
  let minutes = 0;
  for (let i = 0; i < store.sessions.length; i += 1) {
    minutes += store.sessions[i].minutes;
  }
  const lines = [];
  lines.push("STATS * EXERCISES " + String(S.exerciseCount(store)));
  lines.push("STATS * MEMBERS " + String(S.memberCount(store)));
  lines.push("STATS * SESSIONS " + String(store.sessions.length));
  lines.push("STATS * MINUTES " + String(minutes));
  return lines;
}

function cmdStats(store, toks) {
  if (toks.length !== 2) {
    return ["ERR BAD_ARGS"];
  }
  const target = toks[1];
  if (target === "*") {
    return globalReport(store);
  }
  if (!P.isToken(target, P.ID_LIMIT)) {
    return ["ERR BAD_ID"];
  }
  const member = S.findMember(store, target);
  if (member === null) {
    return ["ERR NO_MEMBER"];
  }
  return memberReport(store, member);
}

module.exports = { memberReport, globalReport, cmdStats };
