const { inRange, parseInteger, validName, validPlayerId } = require("./parser");

function doInit(state, history, args) {
  if (args.length !== 4) {
    return "ERR ARGS";
  }
  const count = parseInteger(args[0]);
  const baseMs = parseInteger(args[1]);
  const incMs = parseInteger(args[2]);
  const alertMs = parseInteger(args[3]);
  if (count === null || baseMs === null || incMs === null || alertMs === null) {
    return "ERR BAD_INT";
  }
  if (!inRange(count, 1, 12) || !inRange(baseMs, 1, 86400000)) {
    return "ERR RANGE";
  }
  if (!inRange(incMs, 0, 600000) || !inRange(alertMs, 0, baseMs)) {
    return "ERR RANGE";
  }
  state.reset(count, baseMs, incMs, alertMs);
  history.clear();
  return `OK INIT ${count} ${baseMs} ${incMs} ${alertMs}`;
}

function doName(state, history, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const playerId = parseInteger(args[0]);
  if (playerId === null) {
    return "ERR BAD_INT";
  }
  if (!validPlayerId(playerId, state.count)) {
    return "ERR NO_PLAYER";
  }
  if (!validName(args[1])) {
    return "ERR BAD_NAME";
  }
  history.push("NAME", state.snapshot());
  state.players[playerId - 1].name = args[1];
  return `OK NAME ${playerId} ${args[1]}`;
}

function doTick(state, history, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const tickMs = parseInteger(args[0]);
  if (tickMs === null) {
    return "ERR BAD_INT";
  }
  if (!inRange(tickMs, 0, 86400000)) {
    return "ERR RANGE";
  }
  if (state.paused) {
    return "ERR PAUSED";
  }
  const player = state.activePlayer();
  if (player.remaining === 0) {
    return "ERR TIME_UP";
  }
  const consumed = tickMs < player.remaining ? tickMs : player.remaining;
  if (consumed === 0) {
    return `OK TICK ${state.active + 1} 0 ${player.remaining} 0`;
  }
  history.push("TICK", state.snapshot());
  const oldRemaining = player.remaining;
  player.remaining -= consumed;
  player.used += consumed;
  let alert = 0;
  if (oldRemaining > state.alertMs && player.remaining <= state.alertMs) {
    state.alerts += 1;
    alert = 1;
  }
  return `OK TICK ${state.active + 1} ${consumed} ${player.remaining} ${alert}`;
}

function doPause(state, history, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  if (state.paused) {
    return "ERR ALREADY_PAUSED";
  }
  history.push("PAUSE", state.snapshot());
  state.paused = true;
  return "OK PAUSE";
}

function doResume(state, history, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  if (!state.paused) {
    return "ERR NOT_PAUSED";
  }
  history.push("RESUME", state.snapshot());
  state.paused = false;
  return "OK RESUME";
}

function doNext(state, history, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  if (state.paused) {
    return "ERR PAUSED";
  }
  history.push("NEXT", state.snapshot());
  const outgoing = state.active;
  const player = state.players[outgoing];
  player.remaining += state.incMs;
  player.turns += 1;
  state.active = (outgoing + 1) % state.count;
  return `OK NEXT ${outgoing + 1} ${state.active + 1} ${player.remaining}`;
}

module.exports = { doInit, doName, doTick, doPause, doResume, doNext };
