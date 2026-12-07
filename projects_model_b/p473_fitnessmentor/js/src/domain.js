// Fitness domain constants, entity factories, and invariant checks.
const { asChoice, asId, asInt } = require("./lexer");

const GOALS = ["strength", "endurance", "mobility"];
const EQUIPMENT = ["none", "bands", "dumbbells", "barbell", "bench"];
const MUSCLES = ["upper", "lower", "core", "full", "cardio"];
const MUSCLE_ORDER = ["cardio", "core", "full", "lower", "upper"];
const METRICS = ["points", "minutes", "sessions"];
const GOAL_WEIGHTS = {
  strength: { upper: 40, lower: 40, core: 25, full: 20, cardio: 5 },
  endurance: { upper: 10, lower: 30, core: 20, full: 20, cardio: 40 },
  mobility: { upper: 10, lower: 20, core: 40, full: 35, cardio: 5 },
};

function createProfile(user, goal, level, equipment, minutes) {
  const musclePoints = {};
  for (const muscle of MUSCLES) {
    musclePoints[muscle] = 0;
  }
  return {
    user, goal, level, equipment, minutes,
    sessions: 0, points: 0, totalMinutes: 0, totalReps: 0, totalEffort: 0,
    effortHist: [0, 0, 0, 0, 0, 0], musclePoints,
  };
}

function createExercise(ex, name, muscle, equipment, level, minutes, intensity) {
  return { ex, name, muscle, equipment, level, minutes, intensity };
}

function cloneProfile(profile) {
  if (profile === null || profile === undefined) {
    return null;
  }
  const copy = createProfile(profile.user, profile.goal, profile.level,
    profile.equipment, profile.minutes);
  copy.sessions = profile.sessions;
  copy.points = profile.points;
  copy.totalMinutes = profile.totalMinutes;
  copy.totalReps = profile.totalReps;
  copy.totalEffort = profile.totalEffort;
  copy.effortHist = profile.effortHist.slice();
  for (const muscle of MUSCLES) {
    copy.musclePoints[muscle] = profile.musclePoints[muscle];
  }
  return copy;
}

function buildProfile(args) {
  return createProfile(
    asId(args, "user"),
    asChoice(args, "goal", GOALS),
    asInt(args, "level", 1, 5),
    asChoice(args, "equipment", EQUIPMENT),
    asInt(args, "minutes", 10, 180),
  );
}

function buildExercise(args) {
  return createExercise(
    asId(args, "ex"),
    asId(args, "name"),
    asChoice(args, "muscle", MUSCLES),
    asChoice(args, "equipment", EQUIPMENT),
    asInt(args, "level", 1, 5),
    asInt(args, "minutes", 5, 60),
    asInt(args, "intensity", 1, 5),
  );
}

function isCompatible(profile, exercise) {
  const gearOk = exercise.equipment === "none"
    || exercise.equipment === profile.equipment;
  return gearOk && exercise.level <= profile.level + 1;
}

module.exports = {
  GOALS, EQUIPMENT, MUSCLES, MUSCLE_ORDER, METRICS, GOAL_WEIGHTS,
  createProfile, createExercise, cloneProfile, buildProfile, buildExercise,
  isCompatible,
};
