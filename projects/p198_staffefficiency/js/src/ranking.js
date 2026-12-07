function efficiency(emp) {
  let score = 100;
  score += emp.skill * 3;
  score += emp.perf * 5;
  score += emp.completed * 8;
  score += emp.trainings * 2;
  score -= Math.floor(emp.wage / 100);
  return score;
}

function rankKey(emp) {
  return [-efficiency(emp), emp.id];
}

function ranked(state, limit) {
  const entries = [];
  for (const emp of state.employees) {
    entries.push([emp, efficiency(emp)]);
  }
  entries.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    return left[0].id - right[0].id;
  });
  if (limit < entries.length) {
    return entries.slice(0, limit);
  }
  return entries;
}

function topOne(state) {
  const entries = ranked(state, 1);
  if (entries.length === 0) {
    return null;
  }
  return entries[0];
}

function scoreBand(score) {
  if (score >= 700) {
    return "ELITE";
  }
  if (score >= 450) {
    return "STRONG";
  }
  if (score >= 250) {
    return "STEADY";
  }
  return "DEVELOPING";
}

module.exports = { efficiency, rankKey, ranked, topOne, scoreBand };
