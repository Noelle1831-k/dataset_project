const { simulateMove } = require("./mutations");

function sortPlayers(players) {
  return players.slice().sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return left.pid - right.pid;
  });
}

function comparePlans(left, right, target) {
  const leftFinish = left.score >= target ? 1 : 0;
  const rightFinish = right.score >= target ? 1 : 0;
  if (leftFinish !== rightFinish) {
    return leftFinish - rightFinish;
  }
  if (left.score !== right.score) {
    return left.score - right.score;
  }
  if (left.energy !== right.energy) {
    return left.energy - right.energy;
  }
  if (left.steps !== right.steps) {
    return right.steps - left.steps;
  }
  return right.invest - left.invest;
}

function chooseStrategy(state, pid) {
  const player = state.find(pid);
  if (player === undefined) {
    return null;
  }
  let best = null;
  for (let steps = 1; steps <= 6; steps += 1) {
    const room = player.energy - steps;
    if (room < 0) {
      continue;
    }
    const limit = Math.min(10, room);
    for (let invest = 0; invest <= limit; invest += 1) {
      const plan = simulateMove(player, steps, invest);
      if (plan === null) {
        continue;
      }
      if (best === null || comparePlans(plan, best, state.target) > 0) {
        best = plan;
      }
    }
  }
  if (best === null) {
    return {
      steps: 0,
      invest: 0,
      score: player.score,
      energy: player.energy,
      code: "WAIT",
    };
  }
  let code = "BUILD";
  if (best.score >= state.target) {
    code = "FINISH";
  } else if (best.lap === 1) {
    code = "LAP";
  } else if (best.energy <= 3) {
    code = "RISK";
  } else if (best.gain >= 8) {
    code = "BONUS";
  }
  return {
    steps: best.steps,
    invest: best.invest,
    score: best.score,
    energy: best.energy,
    code,
  };
}

function bestPlayer(players) {
  const ordered = sortPlayers(players);
  return ordered.length === 0 ? null : ordered[0];
}

module.exports = { sortPlayers, comparePlans, chooseStrategy, bestPlayer };
