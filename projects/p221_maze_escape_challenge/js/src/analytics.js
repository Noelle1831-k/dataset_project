"use strict";

function statsLine(game) {
  const runs = game.runs;
  let totalTicks = 0;
  let totalMoves = 0;
  let bestTicks = 0;
  let worstTicks = 0;
  const levels = new Set();
  for (const run of runs) {
    levels.add(run.level);
    totalTicks += run.ticks;
    totalMoves += run.moves;
    if (bestTicks === 0 || run.ticks < bestTicks) {
      bestTicks = run.ticks;
    }
    if (run.ticks > worstTicks) {
      worstTicks = run.ticks;
    }
  }
  const average = runs.length > 0 ? Math.floor(totalTicks / runs.length) : 0;
  return `STATS runs=${runs.length} completed_levels=${levels.size} total_ticks=${totalTicks} total_moves=${totalMoves} avg_ticks=${average} best_ticks=${bestTicks} worst_ticks=${worstTicks}`;
}

module.exports = { statsLine };
