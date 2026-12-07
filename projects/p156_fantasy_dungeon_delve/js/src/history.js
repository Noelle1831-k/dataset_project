const store = require("./store");

function canRecord(game) {
  return game.history.length < store.HISTORY_LIMIT;
}

function recordAdd(game, id) {
  game.history.push({ kind: "add", id });
}

function recordUpdate(game, room) {
  game.history.push({ kind: "update", id: room.id, threat: room.threat, reward: room.reward });
}

function recordRemove(game, room) {
  game.history.push({ kind: "remove", id: room.id, room: store.cloneRoom(room) });
}

function recordDelve(game, room, gold, hp, dead) {
  game.history.push({ kind: "delve", id: room.id, status: room.status, gold, hp, dead });
}

function undo(game) {
  if (game.history.length === 0) {
    return "ERR LIMIT";
  }
  const action = game.history.pop();
  const kind = action.kind;
  const id = action.id;
  if (kind === "add") {
    store.removeRoom(game, id);
  } else if (kind === "update") {
    const room = store.findRoom(game, id);
    if (room === null) {
      return "ERR STATE";
    }
    room.threat = action.threat;
    room.reward = action.reward;
  } else if (kind === "remove") {
    store.insertRoom(game, store.cloneRoom(action.room));
  } else if (kind === "delve") {
    const room = store.findRoom(game, id);
    if (room === null) {
      return "ERR STATE";
    }
    room.status = action.status;
    game.gold = action.gold;
    game.hp = action.hp;
    game.dead = action.dead;
  } else {
    return "ERR STATE";
  }
  return "OK UNDO " + kind.toUpperCase() + " " + id;
}

module.exports = { canRecord, recordAdd, recordUpdate, recordRemove, recordDelve, undo };
