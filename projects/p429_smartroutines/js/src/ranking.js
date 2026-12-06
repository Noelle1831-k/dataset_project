const parser = require("./parser");

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  return left > right ? 1 : 0;
}

function candidateScore(item, user) {
  let score = parser.goalBonus(user.goal, item.category);
  score += 50 - 10 * Math.abs(item.intensity - user.level);
  if (item.equipment === user.equipment) {
    score += 20;
  }
  return score;
}

function eligibleItems(state, user) {
  const result = [];
  const limit = parser.equipmentTier(user.equipment);
  for (const item of Object.values(state.exercises)) {
    if (parser.equipmentTier(item.equipment) <= limit) {
      result.push({ ...item, score: candidateScore(item, user) });
    }
  }
  result.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.intensity !== right.intensity) {
      return right.intensity - left.intensity;
    }
    return compareIds(left.id, right.id);
  });
  return result;
}

function buildRoute(state, user) {
  const candidates = eligibleItems(state, user);
  let remaining = user.maxMinutes;
  const chosen = [];
  for (const item of candidates) {
    if (chosen.length >= 8) {
      break;
    }
    if (item.minutes > remaining) {
      continue;
    }
    chosen.push({
      id: item.id, name: item.name, category: item.category, minutes: item.minutes,
      intensity: item.intensity, equipment: item.equipment, calories: item.calories,
      popularity: item.popularity,
    });
    remaining -= item.minutes;
  }
  return chosen;
}

function topExercises(state, count, category) {
  let items = Object.values(state.exercises);
  if (category !== undefined) {
    items = items.filter((item) => item.category === category);
  }
  items.sort((left, right) => {
    if (left.popularity !== right.popularity) {
      return right.popularity - left.popularity;
    }
    if (left.intensity !== right.intensity) {
      return right.intensity - left.intensity;
    }
    return compareIds(left.id, right.id);
  });
  return items.slice(0, count);
}

module.exports = { candidateScore, eligibleItems, buildRoute, topExercises };
