const S = require("./store");

function push_snapshot(engine) {
  const snapshot = S.clone_snapshot(engine);
  engine.history.push(snapshot);
  if (engine.history.length > S.MAX_HISTORY) {
    engine.history.shift();
  }
}

function history_depth(engine) {
  return engine.history.length;
}

function cmd_undo(engine, tokens) {
  if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  if (!engine.initialized || engine.history.length === 0) {
    return "ERR NO_UNDO";
  }
  const snapshot = engine.history.pop();
  S.restore_snapshot(engine, snapshot);
  return `OK UNDO day=${engine.day} animals=${S.animal_count(engine)}`;
}

function peek_day(engine) {
  if (engine.history.length === 0) {
    return null;
  }
  return engine.history[engine.history.length - 1].day;
}

module.exports = { push_snapshot, history_depth, cmd_undo, peek_day };
