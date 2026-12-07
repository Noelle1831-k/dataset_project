const { BOARD_SIZE, boardScore, boardEnergy } = require("./store");

function initGame(state, playerCount, target) {
  state.reset(playerCount, target);
  return state;
}

function simulateMove(player, steps, invest) {
  const cost = steps + invest;
  if (player.energy < cost) {
    return null;
  }
  const rawPosition = player.pos + steps;
  const lap = rawPosition >= BOARD_SIZE ? 1 : 0;
  const destination = rawPosition % BOARD_SIZE;
  let gain = boardScore(destination) + 2 * invest;
  if (lap === 1) {
    gain += 10;
  }
  let energy = player.energy - cost + boardEnergy(destination);
  if (lap === 1) {
    energy += 5;
  }
  if (energy < 0) {
    energy = 0;
  }
  return {
    from: player.pos,
    to: destination,
    gain,
    lap,
    energy,
    score: player.score + gain,
    steps,
    invest,
  };
}

function applyMove(state, pid, steps, invest) {
  const player = state.find(pid);
  if (player === undefined) {
    return { ok: false, error: "ERR NO_PLAYER" };
  }
  const plan = simulateMove(player, steps, invest);
  if (plan === null) {
    return { ok: false, error: "ERR RESOURCE" };
  }
  player.pos = plan.to;
  player.energy = plan.energy;
  player.score = plan.score;
  player.laps += plan.lap;
  player.moves += 1;
  return { ok: true, plan };
}

function dropPlayer(state, pid) {
  if (state.find(pid) === undefined) {
    return { ok: false, error: "ERR NO_PLAYER" };
  }
  state.remove(pid);
  return { ok: true, plan: { pid } };
}

module.exports = { initGame, simulateMove, applyMove, dropPlayer };
