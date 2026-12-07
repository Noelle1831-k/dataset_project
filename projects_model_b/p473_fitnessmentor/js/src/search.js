// Predicate filtering, canonical ranking, plan fill, and top-K queries.
const { GOAL_WEIGHTS, isCompatible } = require("./domain");

function exerciseScore(profile, exercise) {
  const weight = GOAL_WEIGHTS[profile.goal][exercise.muscle];
  const levelGap = Math.abs(profile.level - exercise.level);
  let score = 100 + weight + exercise.intensity * 15 + (5 - levelGap) * 10;
  if (exercise.equipment === "none") {
    score += 5;
  } else if (exercise.equipment === profile.equipment) {
    score += 15;
  }
  return score;
}

function compareUsers(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function candidates(registry, profile) {
  const eligible = registry.exerciseValues().filter((exercise) => isCompatible(profile, exercise));
  eligible.sort((left, right) => {
    const scoreDelta = exerciseScore(profile, right) - exerciseScore(profile, left);
    if (scoreDelta !== 0) {
      return scoreDelta;
    }
    if (right.intensity !== left.intensity) {
      return right.intensity - left.intensity;
    }
    if (left.minutes !== right.minutes) {
      return left.minutes - right.minutes;
    }
    return compareUsers(left.ex, right.ex);
  });
  return eligible.map((exercise) => ({ exercise, score: exerciseScore(profile, exercise) }));
}

function buildPlan(registry, profile) {
  const selected = [];
  const muscleCounts = Object.create(null);
  let remaining = profile.minutes;
  for (const candidate of candidates(registry, profile)) {
    if (selected.length >= 6 || candidate.exercise.minutes > remaining) {
      continue;
    }
    const count = muscleCounts[candidate.exercise.muscle] || 0;
    if (count >= 2) {
      continue;
    }
    selected.push(candidate);
    muscleCounts[candidate.exercise.muscle] = count + 1;
    remaining -= candidate.exercise.minutes;
  }
  let totalScore = 0;
  let totalMinutes = 0;
  for (const item of selected) {
    totalScore += item.score;
    totalMinutes += item.exercise.minutes;
  }
  const items = selected.map((item, index) => ({
    slot: index + 1, exercise: item.exercise, score: item.score,
  }));
  return { items, totalMinutes, totalScore };
}

function metricValue(profile, metric) {
  if (metric === "points") {
    return profile.points;
  }
  if (metric === "minutes") {
    return profile.totalMinutes;
  }
  return profile.sessions;
}

function leaderboard(registry, metric, limit) {
  const ordered = registry.orderedProfiles().sort((left, right) => {
    const valueDelta = metricValue(right, metric) - metricValue(left, metric);
    if (valueDelta !== 0) {
      return valueDelta;
    }
    return compareUsers(left.user, right.user);
  });
  return ordered.slice(0, limit).map((profile, index) => ({
    position: index + 1,
    profile,
    value: metricValue(profile, metric),
  }));
}

module.exports = { exerciseScore, candidates, buildPlan, metricValue, leaderboard };
