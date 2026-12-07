// Stateful operations, policy thresholds, and mutation snapshots.
const { buildExercise, buildProfile } = require("./domain");
const { asInt, requireKeys } = require("./lexer");
const { buildPlan } = require("./search");

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function carryTotals(target, source) {
  if (source === null || source === undefined) {
    return;
  }
  target.sessions = source.sessions;
  target.points = source.points;
  target.totalMinutes = source.totalMinutes;
  target.totalReps = source.totalReps;
  target.totalEffort = source.totalEffort;
  target.effortHist = source.effortHist.slice();
  for (const muscle of Object.keys(source.musclePoints)) {
    target.musclePoints[muscle] = source.musclePoints[muscle];
  }
}

function register(registry, journal, args) {
  requireKeys(args, ["user", "goal", "level", "equipment", "minutes"]);
  const fresh = buildProfile(args);
  const old = registry.getProfile(fresh.user);
  journal.recordProfile(old, fresh.user);
  carryTotals(fresh, old);
  registry.upsertProfile(fresh);
  return [`OK REGISTER user=${fresh.user} goal=${fresh.goal} level=${fresh.level} minutes=${fresh.minutes}`];
}

function addExercise(registry, journal, args) {
  requireKeys(args, ["ex", "name", "muscle", "equipment", "level", "minutes", "intensity"]);
  const exercise = buildExercise(args);
  if (registry.getExercise(exercise.ex) !== undefined) {
    throw new DomainError("DUPLICATE");
  }
  journal.recordLibrary(registry.exerciseCount());
  registry.addExercise(exercise);
  return [`OK ADDEX ex=${exercise.ex} muscle=${exercise.muscle} equipment=${exercise.equipment} level=${exercise.level} minutes=${exercise.minutes} intensity=${exercise.intensity}`];
}

function generatePlan(registry, args) {
  requireKeys(args, ["user"]);
  const profile = registry.getProfile(args.user);
  if (profile === undefined) {
    throw new DomainError("NOT_FOUND");
  }
  const result = buildPlan(registry, profile);
  if (result.items.length === 0) {
    throw new DomainError("NO_MATCH");
  }
  const lines = [`PLAN user=${profile.user} goal=${profile.goal} minutes=${result.totalMinutes} count=${result.items.length} score=${result.totalScore}`];
  for (const item of result.items) {
    lines.push(`ITEM slot=${item.slot} ex=${item.exercise.ex} muscle=${item.exercise.muscle} minutes=${item.exercise.minutes} intensity=${item.exercise.intensity} score=${item.score}`);
  }
  return lines;
}

function logSession(registry, journal, args) {
  requireKeys(args, ["user", "ex", "reps", "effort"]);
  const reps = asInt(args, "reps", 1, 100);
  const effort = asInt(args, "effort", 1, 5);
  const profile = registry.getProfile(args.user);
  const exercise = registry.getExercise(args.ex);
  if (profile === undefined || exercise === undefined) {
    throw new DomainError("NOT_FOUND");
  }
  const points = Math.floor((exercise.intensity * 10 + reps) * effort / 5);
  journal.recordProfile(profile, profile.user);
  const previousPoints = profile.points;
  profile.sessions += 1;
  profile.points += points;
  profile.totalMinutes += exercise.minutes;
  profile.totalReps += reps;
  profile.totalEffort += effort;
  profile.effortHist[effort] += 1;
  profile.musclePoints[exercise.muscle] += points;
  const lines = [`OK LOG user=${profile.user} ex=${exercise.ex} points=${points} sessions=${profile.sessions} total_points=${profile.points}`];
  if (points >= 40) {
    lines.push(`ALERT user=${profile.user} code=HIGH_EFFORT value=${points}`);
  }
  if (previousPoints < 500 && profile.points >= 500) {
    lines.push(`ALERT user=${profile.user} code=MILESTONE value=${profile.points}`);
  }
  return lines;
}

module.exports = { DomainError, register, addExercise, generatePlan, logSession };
