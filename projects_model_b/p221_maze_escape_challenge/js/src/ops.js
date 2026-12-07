"use strict";

const domain = require("./domain");
const metrics = require("./metrics");
const search = require("./search");
const { ProtocolError } = require("./lexer");

function createEngine(registry, journal) {
  function find(runId) {
    const run = registry.get(runId);
    if (run === undefined) {
      throw new ProtocolError("NOT_FOUND");
    }
    return run;
  }

  function init(level, budget) {
    const run = registry.create(level, budget);
    return `OK INIT run=R${run.runId} level=${run.level} budget=${run.budget} ` +
      `size=${run.height}x${run.width} start=0,0 exit=${run.height - 1},${run.width - 1}`;
  }

  function move(runId, direction) {
    const run = find(runId);
    if (run.status !== domain.ACTIVE) {
      throw new ProtocolError("STATE");
    }
    const delta = { N: [-1, 0], E: [0, 1], S: [1, 0], W: [0, -1] };
    const row = run.posR + delta[direction][0];
    const col = run.posC + delta[direction][1];
    if (!domain.inBounds(run, row, col)) {
      throw new ProtocolError("BOUNDS");
    }
    const tile = domain.tileType(run, row, col);
    if (tile === "WALL") {
      throw new ProtocolError("WALL");
    }
    journal.record(run.runId, domain.snapshot(run));
    run.posR = row;
    run.posC = col;
    run.steps += 1;
    let cost = 1;
    if (tile === "TRAP") {
      run.traps += 1;
      cost += 2;
    }
    run.energy = Math.max(0, run.energy - cost);
    if (tile === "EXIT") {
      run.status = domain.ESCAPED;
    } else if (run.energy === 0) {
      run.status = domain.EXHAUSTED;
    } else {
      run.status = domain.ACTIVE;
    }
    let line = `OK MOVE run=R${run.runId} pos=${run.posR},${run.posC} tile=${tile} ` +
      `steps=${run.steps} energy=${run.energy} status=${run.status}`;
    if (run.status === domain.ESCAPED) {
      line += ` score=${metrics.scoreRun(run)}`;
    }
    return line;
  }

  function undo(runId, count) {
    const run = find(runId);
    if (!journal.canRevert(runId, count)) {
      throw new ProtocolError("EMPTY");
    }
    const replayed = journal.revert(runId, count);
    for (const saved of replayed) {
      domain.restore(run, saved);
    }
    return `OK UNDO run=R${run.runId} reverted=${replayed.length} pos=${run.posR},${run.posC} ` +
      `steps=${run.steps} energy=${run.energy} status=${run.status}`;
  }

  function inspect(runId, cell = null) {
    const run = find(runId);
    if (cell !== null) {
      if (!domain.inBounds(run, cell[0], cell[1])) {
        throw new ProtocolError("BOUNDS");
      }
      return `OK INSPECT run=R${run.runId} cell=${cell[0]},${cell[1]} ` +
        `type=${domain.tileType(run, cell[0], cell[1])}`;
    }
    return `OK INSPECT run=R${run.runId} pos=${run.posR},${run.posC} ` +
      `tile=${domain.tileType(run, run.posR, run.posC)} steps=${run.steps} ` +
      `energy=${run.energy} traps=${run.traps} status=${run.status}`;
  }

  function score(runId) {
    const run = find(runId);
    return `OK SCORE run=R${run.runId} value=${metrics.scoreRun(run)} status=${run.status} ` +
      `steps=${run.steps} energy=${run.energy} traps=${run.traps}`;
  }

  function stats() {
    const runs = registry.allRuns();
    const active = search.byStatus(runs, domain.ACTIVE).length;
    const escaped = search.byStatus(runs, domain.ESCAPED).length;
    const exhausted = search.byStatus(runs, domain.EXHAUSTED).length;
    const medianSteps = metrics.medianValue(runs.map((run) => run.steps));
    const p90Steps = metrics.percentile(runs.map((run) => run.steps), 90);
    const outliers = metrics.countOutliers(runs.map((run) => run.steps), medianSteps);
    const average = metrics.meanValue(runs.map((run) => metrics.scoreRun(run)));
    const top = metrics.formatRanking(search.rankRuns(runs, 3));
    return `OK STATS runs=${runs.length} active=${active} escaped=${escaped} ` +
      `exhausted=${exhausted} avg_score=${average} median_steps=${medianSteps} ` +
      `p90_steps=${p90Steps} outliers=${outliers} top=${top}`;
  }

  return { registry, journal, init, move, undo, inspect, score, stats };
}

module.exports = { createEngine };
