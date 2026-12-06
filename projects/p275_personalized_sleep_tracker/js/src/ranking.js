"use strict";

const { parseInteger } = require("./parser");
const { clamp, chronoIdeal, maxStreak } = require("./store");

function bedDistance(bed, ideal) {
  let dist = Math.abs(bed - ideal);
  if (dist > 720) {
    dist = 1440 - dist;
  }
  return dist;
}

function logScore(user, log) {
  const dev = Math.abs(log.duration() - user.target);
  const durScore = clamp(100 - Math.floor((dev * 100) / 240), 0, 100);
  const timing = bedDistance(log.bed, chronoIdeal(user.chrono));
  const timScore = clamp(100 - Math.floor((timing * 100) / 180), 0, 100);
  const base = Math.floor((durScore * 4 + timScore * 2 + log.quality * 4) / 10);
  const bonus = Math.min(Math.floor(log.exercise / 16), 10);
  const penalty = Math.min(Math.floor(log.caffeine / 20), 15);
  return clamp(base + bonus - penalty, 0, 100);
}

function userAverage(user) {
  if (user.logs.length === 0) {
    return 0;
  }
  let total = 0;
  for (const log of user.logs) {
    total += logScore(user, log);
  }
  return Math.floor(total / user.logs.length);
}

function rankedUsers(world) {
  const users = [];
  for (const user of world.users.values()) {
    if (user.logs.length > 0) {
      users.push(user);
    }
  }
  users.sort((left, right) => {
    if (left.uid < right.uid) {
      return -1;
    }
    if (left.uid > right.uid) {
      return 1;
    }
    return 0;
  });
  users.sort((left, right) => {
    const gap = userAverage(right) - userAverage(left);
    if (gap !== 0) {
      return gap;
    }
    return maxStreak(right) - maxStreak(left);
  });
  return users;
}

function handleRank(world, toks) {
  if (toks.length !== 2) {
    console.log("ERR SYNTAX");
    return;
  }
  const limit = parseInteger(toks[1]);
  if (limit === null) {
    console.log("ERR SYNTAX");
    return;
  }
  if (limit < 1 || limit > 50) {
    console.log("ERR DOMAIN");
    return;
  }
  const users = rankedUsers(world);
  let shown = 0;
  while (shown < users.length && shown < limit) {
    const user = users[shown];
    console.log("RANK " + (shown + 1) + " " + user.uid + " " +
                userAverage(user) + " " + user.logs.length);
    shown += 1;
  }
  console.log("END " + shown);
}

module.exports = { bedDistance, logScore, userAverage, rankedUsers, handleRank };
