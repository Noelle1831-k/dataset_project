function recordAction(state, action, player, previousBudget, previousSkill) {
  state.history.push({
    action,
    player,
    budget: previousBudget,
    skill: previousSkill,
  });
}

function handleUndo(state, parts) {
  if (!state.initialized) {
    return ["ERR NO_INIT"];
  }
  if (parts.length !== 1) {
    return ["ERR BAD_ARGS"];
  }
  if (state.history.length === 0) {
    return ["ERR NO_HISTORY"];
  }
  const entry = state.history.pop();
  const action = entry.action;
  const player = entry.player;
  if (action === "ADD") {
    const index = state.findIndex(player.id);
    if (index < 0) {
      return ["ERR STATE_ERROR"];
    }
    state.removeAt(index);
    state.budget = entry.budget;
  } else if (action === "SIGN") {
    const current = state.find(player.id);
    if (current === null) {
      return ["ERR STATE_ERROR"];
    }
    current.signed = false;
    state.budget = entry.budget;
  } else if (action === "RELEASE") {
    if (state.find(player.id) !== null) {
      return ["ERR STATE_ERROR"];
    }
    const restored = player.copy();
    restored.signed = true;
    state.addPlayer(restored);
    state.budget = entry.budget;
  } else if (action === "TRAIN") {
    const current = state.find(player.id);
    if (current === null) {
      return ["ERR STATE_ERROR"];
    }
    current.skill = entry.skill;
    state.budget = entry.budget;
  } else {
    return ["ERR STATE_ERROR"];
  }
  return ["OK " + action];
}

module.exports = { recordAction, handleUndo };
