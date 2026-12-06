"use strict";

const query = require("./query");
const ranking = require("./ranking");

function scoreState(state, optimal) {
  if (!state.won || optimal < 0) {
    return 0;
  }
  let excess = state.arrowCount - optimal;
  if (excess < 0) {
    excess = 0;
  }
  const penalty = excess * 40 + state.moves * 5;
  const score = 1000 - penalty;
  return score < 0 ? 0 : score;
}

function evalLine(state) {
  const trace = query.traceChain(state);
  const reachable = trace[0];
  const pathLength = trace[1];
  const optimal = ranking.optimalDistance(state);
  const score = scoreState(state, optimal);
  return "EVAL reachable=" + reachable + " path=" + pathLength +
    " won=" + (state.won ? 1 : 0) + " pos=" + (state.pos[0] + 1) + "," +
    (state.pos[1] + 1) + " moves=" + state.moves + " arrows=" +
    state.arrowCount + " optimal=" + optimal + " score=" + score;
}

function statsLine(state) {
  const optimal = ranking.optimalDistance(state);
  const score = scoreState(state, optimal);
  return "STATS commands=" + state.commands + " ok=" + state.valid +
    " err=" + state.errors + " levels=" + state.levels +
    " places=" + state.places + " rotates=" + state.rotates +
    " steps=" + state.steps + " undos=" + state.undos +
    " wins=" + state.wins + " arrows=" + state.arrowCount +
    " moves=" + state.moves + " walls=" + state.wallCount +
    " optimal=" + optimal + " score=" + score;
}

module.exports = { scoreState, evalLine, statsLine };
