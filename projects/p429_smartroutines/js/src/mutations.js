const history = require("./history");
const ranking = require("./ranking");
const store = require("./store");

function addExercise(state, values) {
  if (store.getExercise(state, values.id) !== undefined) {
    return "EXISTS";
  }
  if (!history.canRecord(state)) {
    return "HISTORY_FULL";
  }
  const item = store.newExercise(values);
  state.exercises[item.id] = item;
  history.record(state, { kind: "EXADD", id: item.id });
  return null;
}

function updateExercise(state, id, minutes, intensity, calories) {
  const item = store.getExercise(state, id);
  if (item === undefined) {
    return "NOT_FOUND";
  }
  if (!history.canRecord(state)) {
    return "HISTORY_FULL";
  }
  const old = { minutes: item.minutes, intensity: item.intensity, calories: item.calories };
  history.record(state, { kind: "EXUPD", id, old });
  item.minutes = minutes;
  item.intensity = intensity;
  item.calories = calories;
  return null;
}

function deleteExercise(state, id) {
  const item = store.getExercise(state, id);
  if (item === undefined) {
    return "NOT_FOUND";
  }
  if (!history.canRecord(state)) {
    return "HISTORY_FULL";
  }
  history.record(state, { kind: "EXDEL", id, old: store.snapshotExercise(item) });
  delete state.exercises[id];
  return null;
}

function setProfile(state, values) {
  if (!history.canRecord(state)) {
    return "HISTORY_FULL";
  }
  const old = store.getUser(state, values.id);
  const saved = old === undefined ? null : store.snapshotUser(old);
  history.record(state, { kind: "PROFILE", id: values.id, old: saved });
  if (old === undefined) {
    state.users[values.id] = store.newUser(values);
  } else {
    old.level = values.level;
    old.goal = values.goal;
    old.maxMinutes = values.maxMinutes;
    old.equipment = values.equipment;
  }
  return null;
}

function generatePlan(state, uid, planId) {
  const user = store.getUser(state, uid);
  if (user === undefined) {
    return ["USER_NOT_FOUND", null];
  }
  if (store.getPlan(state, planId) !== undefined) {
    return ["DUP_PLAN", null];
  }
  const items = ranking.buildRoute(state, user);
  if (items.length === 0) {
    return ["NO_MATCH", null];
  }
  if (!history.canRecord(state)) {
    return ["HISTORY_FULL", null];
  }
  const minutes = items.reduce((total, item) => total + item.minutes, 0);
  const calories = items.reduce((total, item) => total + item.calories, 0);
  const plan = { id: planId, userId: uid, items, minutes, calories, completed: false };
  state.plans[planId] = plan;
  history.record(state, { kind: "GEN", id: planId });
  return [null, plan];
}

function logPlan(state, uid, planId, actualMinutes) {
  const user = store.getUser(state, uid);
  if (user === undefined) {
    return ["USER_NOT_FOUND", null];
  }
  const plan = store.getPlan(state, planId);
  if (plan === undefined) {
    return ["PLAN_NOT_FOUND", null];
  }
  if (plan.userId !== uid) {
    return ["PLAN_USER", null];
  }
  if (plan.completed) {
    return ["PLAN_DONE", null];
  }
  const earned = Math.floor(plan.calories * actualMinutes / plan.minutes);
  if (!history.canRecord(state)) {
    return ["HISTORY_FULL", null];
  }
  plan.completed = true;
  user.sessions += 1;
  user.totalMinutes += actualMinutes;
  user.totalCalories += earned;
  const itemIds = plan.items.map((item) => item.id);
  for (const exerciseId of itemIds) {
    const item = store.getExercise(state, exerciseId);
    if (item !== undefined) {
      item.popularity += 1;
    }
  }
  history.record(state, {
    kind: "LOG", id: planId, planId, itemIds, minutes: actualMinutes, calories: earned,
  });
  return [null, { earned }];
}

module.exports = { addExercise, updateExercise, deleteExercise, setProfile, generatePlan, logPlan };
