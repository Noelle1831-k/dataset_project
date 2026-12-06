function makeStore() {
  return { exercises: {}, users: {}, plans: {}, history: [] };
}

function getExercise(state, id) {
  return state.exercises[id];
}

function getUser(state, id) {
  return state.users[id];
}

function getPlan(state, id) {
  return state.plans[id];
}

function newUser(values) {
  return {
    id: values.id, level: values.level, goal: values.goal,
    maxMinutes: values.maxMinutes, equipment: values.equipment,
    sessions: 0, totalMinutes: 0, totalCalories: 0,
  };
}

function newExercise(values) {
  return { ...values, popularity: 0 };
}

function snapshotExercise(item) {
  return {
    id: item.id, name: item.name, category: item.category,
    minutes: item.minutes, intensity: item.intensity,
    equipment: item.equipment, calories: item.calories, popularity: item.popularity,
  };
}

function snapshotUser(user) {
  return { ...user };
}

function globalCounts(state) {
  let completed = 0;
  let minutes = 0;
  let calories = 0;
  Object.values(state.plans).forEach((plan) => {
    if (plan.completed) {
      completed += 1;
    }
  });
  Object.values(state.users).forEach((user) => {
    minutes += user.totalMinutes;
    calories += user.totalCalories;
  });
  const exerciseCount = Object.keys(state.exercises).length;
  return [exerciseCount, Object.keys(state.users).length, Object.keys(state.plans).length, completed, minutes, calories];
}

module.exports = { makeStore, getExercise, getUser, getPlan, newUser, newExercise, snapshotExercise, snapshotUser, globalCounts };
