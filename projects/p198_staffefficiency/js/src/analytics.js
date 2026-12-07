const ranking = require("./ranking");
const store = require("./store");

function medianValue(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = [];
  for (const value of values) {
    ordered.push(value);
  }
  ordered.sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function analyze(state) {
  const count = state.employees.length;
  let skillSum = 0;
  let perfSum = 0;
  let completedSum = 0;
  let trainingSum = 0;
  let best = 0;
  const skills = [];
  for (const emp of state.employees) {
    skillSum += emp.skill;
    perfSum += emp.perf;
    completedSum += emp.completed;
    trainingSum += emp.trainings;
    skills.push(emp.skill);
    const score = ranking.efficiency(emp);
    if (score > best) {
      best = score;
    }
  }
  let avgSkill = 0;
  let avgPerf = 0;
  if (count > 0) {
    avgSkill = Math.floor(skillSum / count);
    avgPerf = Math.floor(perfSum / count);
  }
  return {
    count,
    budget: state.budget,
    capacity: state.capacity,
    step: state.step,
    avgSkill,
    avgPerf,
    medianSkill: medianValue(skills),
    wage: store.totalWage(state),
    active: store.activeTasks(state),
    completed: completedSum,
    trainings: trainingSum,
    best,
  };
}

function statsLine(state) {
  const data = analyze(state);
  return `OK STATS ${data.count} ${data.budget} ${data.capacity} ` +
    `${data.step} ${data.avgSkill} ${data.avgPerf} ` +
    `${data.medianSkill} ${data.wage} ${data.active} ` +
    `${data.completed} ${data.trainings} ${data.best}`;
}

module.exports = { medianValue, analyze, statsLine };
