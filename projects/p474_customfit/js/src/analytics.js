"use strict";

const query = require("./query");
const storelib = require("./store");

const CATEGORY_ORDER = ["strength", "cardio", "mobility"];

function longestStreak(days) {
  const ordered = Array.from(days).sort((left, right) => left - right);
  let longest = 0;
  let current = 0;
  let previous = null;
  for (const day of ordered) {
    if (previous !== null && day === previous + 1) {
      current += 1;
    } else {
      current = 1;
    }
    if (current > longest) {
      longest = current;
    }
    previous = day;
  }
  return longest;
}

function favoriteExercise(logs) {
  const totals = new Map();
  for (const log of logs) {
    const prior = totals.get(log.eid);
    totals.set(log.eid, (prior === undefined ? 0 : prior) + log.minutes);
  }
  const ids = Array.from(totals.keys()).sort();
  let bestEid = "-";
  let bestMinutes = 0;
  for (const eid of ids) {
    const amount = totals.get(eid);
    if (amount > bestMinutes) {
      bestEid = eid;
      bestMinutes = amount;
    }
  }
  return [bestEid, bestMinutes];
}

function computeStats(store, uid) {
  const logs = query.collectForUser(store, uid);
  const sessions = logs.length;
  let total = 0;
  const categories = { strength: 0, cardio: 0, mobility: 0 };
  const days = new Set();
  for (const log of logs) {
    total += log.minutes;
    days.add(log.day);
    const exercise = storelib.findExercise(store, log.eid);
    if (exercise !== null && categories[exercise.category] !== undefined) {
      categories[exercise.category] += 1;
    }
  }
  const average = sessions > 0 ? Math.floor(total / sessions) : 0;
  const [favoriteEid, favoriteMinutes] = favoriteExercise(logs);
  return {
    uid,
    sessions,
    total,
    average,
    streak: longestStreak(days),
    activeDays: days.size,
    categories,
    favoriteEid,
    favoriteMinutes,
  };
}

module.exports = { CATEGORY_ORDER, longestStreak, favoriteExercise, computeStats };
