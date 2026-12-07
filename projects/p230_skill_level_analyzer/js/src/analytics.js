"use strict";

const TIER_NAMES = ["NOVICE", "INTERMEDIATE", "ADVANCED", "EXPERT", "MASTER"];

function difficulty(skill) {
  const weighted = skill.attr * 3 + skill.complexity * 5 + skill.progression * 2;
  return Math.floor(weighted / 10);
}

function tierFor(score) {
  if (score >= 80) {
    return "MASTER";
  } else if (score >= 60) {
    return "EXPERT";
  } else if (score >= 40) {
    return "ADVANCED";
  } else if (score >= 20) {
    return "INTERMEDIATE";
  }
  return "NOVICE";
}

function tierIndex(score) {
  if (score >= 80) {
    return 4;
  } else if (score >= 60) {
    return 3;
  } else if (score >= 40) {
    return 2;
  } else if (score >= 20) {
    return 1;
  }
  return 0;
}

function statistics(store) {
  const records = store.values();
  const count = records.length;
  if (count === 0) {
    return [0, 0, 0, 0, 0, 0, 0, 0, 0, 0];
  }
  const scores = [];
  const counts = [0, 0, 0, 0, 0];
  let total = 0;
  let minimum = 101;
  let maximum = 0;
  for (const skill of records) {
    const score = difficulty(skill);
    scores.push(score);
    total += score;
    if (score < minimum) {
      minimum = score;
    }
    if (score > maximum) {
      maximum = score;
    }
    counts[tierIndex(score)] += 1;
  }
  scores.sort((left, right) => left - right);
  const middle = Math.floor(count / 2);
  let median = scores[middle];
  if (count % 2 === 0) {
    median = Math.floor((scores[middle - 1] + scores[middle]) / 2);
  }
  const average = Math.floor(total / count);
  return [count, average, minimum, maximum, median, counts[0], counts[1], counts[2], counts[3], counts[4]];
}

module.exports = { TIER_NAMES, difficulty, tierFor, tierIndex, statistics };
