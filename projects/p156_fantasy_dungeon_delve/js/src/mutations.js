const store = require("./store");
const history = require("./history");

function blocked(game) {
  if (!game.ready) {
    return "ERR STATE";
  }
  if (game.dead) {
    return "ERR DEAD";
  }
  if (!history.canRecord(game)) {
    return "ERR LIMIT";
  }
  return null;
}

function addRoom(game, id, depth, threat, reward) {
  const problem = blocked(game);
  if (problem !== null) {
    return problem;
  }
  if (store.findRoom(game, id) !== null) {
    return "ERR EXISTS";
  }
  if (game.rooms.length >= game.capacity) {
    return "ERR FULL";
  }
  game.rooms.push(store.newRoom(id, depth, threat, reward));
  game.rooms.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  history.recordAdd(game, id);
  return "OK ADD " + id;
}

function updateRoom(game, id, threat, reward) {
  const problem = blocked(game);
  if (problem !== null) {
    return problem;
  }
  const room = store.findRoom(game, id);
  if (room === null) {
    return "ERR NOTFOUND";
  }
  if (room.status !== store.STATUS_UNEXPLORED) {
    return "ERR STATE";
  }
  history.recordUpdate(game, room);
  room.threat = threat;
  room.reward = reward;
  return "OK UPDATE " + id;
}

function removeRoom(game, id) {
  const problem = blocked(game);
  if (problem !== null) {
    return problem;
  }
  const room = store.findRoom(game, id);
  if (room === null) {
    return "ERR NOTFOUND";
  }
  history.recordRemove(game, room);
  store.removeRoom(game, id);
  return "OK REMOVE " + id;
}

function delve(game, id, power) {
  const problem = blocked(game);
  if (problem !== null) {
    return problem;
  }
  const room = store.findRoom(game, id);
  if (room === null) {
    return "ERR NOTFOUND";
  }
  if (room.status !== store.STATUS_UNEXPLORED) {
    return "ERR STATE";
  }
  history.recordDelve(game, room, game.gold, game.hp, game.dead);
  let loot = 0;
  let damage = 0;
  let result = "";
  if (power >= room.threat) {
    loot = room.reward + room.depth * 10;
    damage = Math.floor(room.threat / 4);
    room.status = store.STATUS_CLEARED;
    game.gold += loot;
    result = "CLEARED";
  } else {
    damage = room.threat - power;
    if (damage < 1) {
      damage = 1;
    }
    room.status = store.STATUS_FAILED;
    result = "FAILED";
  }
  game.hp -= damage;
  if (game.hp <= 0) {
    game.hp = 0;
    game.dead = true;
  }
  return "OK " + result + " " + id + " +" + loot + " -" + damage + " gold=" + game.gold + " hp=" + game.hp;
}

module.exports = { addRoom, updateRoom, removeRoom, delve };
