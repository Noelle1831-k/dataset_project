function playerAt(state, playerId) {
  if (playerId < 1 || playerId > state.count) {
    return null;
  }
  return state.players[playerId - 1];
}

function pausedValue(state) {
  if (state.paused) {
    return 1;
  }
  return 0;
}

function formatStatus(state, history) {
  const player = playerAt(state, state.active + 1);
  if (player === null) {
    return "ERR NO_PLAYER";
  }
  return [
    "STATUS",
    state.count,
    state.active + 1,
    player.name,
    player.remaining,
    pausedValue(state),
    state.alerts,
    history.depth(),
  ].join(" ");
}

module.exports = { playerAt, pausedValue, formatStatus };
