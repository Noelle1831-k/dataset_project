const MAX_HISTORY = 4096;

function canRecord(state) {
  return state.history.length < MAX_HISTORY;
}

function record(state, action) {
  state.history.push(action);
}

function undo(state) {
  if (state.history.length === 0) {
    return [null, "EMPTY_HISTORY"];
  }
  const action = state.history.pop();
  const id = action.id;
  if (action.kind === "EXADD") {
    delete state.exercises[id];
  } else if (action.kind === "EXUPD") {
    const item = state.exercises[id];
    if (item !== undefined) {
      item.minutes = action.old.minutes;
      item.intensity = action.old.intensity;
      item.calories = action.old.calories;
    }
  } else if (action.kind === "EXDEL") {
    state.exercises[id] = action.old;
  } else if (action.kind === "PROFILE") {
    if (action.old === null) {
      delete state.users[id];
    } else {
      state.users[id] = action.old;
    }
  } else if (action.kind === "GEN") {
    delete state.plans[id];
  } else if (action.kind === "LOG") {
    const plan = state.plans[action.planId];
    const user = state.users[id];
    if (plan !== undefined) {
      plan.completed = false;
    }
    if (user !== undefined) {
      user.sessions -= 1;
      user.totalMinutes -= action.minutes;
      user.totalCalories -= action.calories;
    }
    for (const exerciseId of action.itemIds) {
      const item = state.exercises[exerciseId];
      if (item !== undefined && item.popularity > 0) {
        item.popularity -= 1;
      }
    }
  }
  return [action.kind, id];
}

module.exports = { canRecord, record, undo };
