const STATUS_UNEXPLORED = 0;
const STATUS_CLEARED = 1;
const STATUS_FAILED = 2;
const STATUS_NAMES = ["unexplored", "cleared", "failed"];
const HISTORY_LIMIT = 1024;

function newRoom(id, depth, threat, reward, status = STATUS_UNEXPLORED) {
  return { id, depth, threat, reward, status };
}

function cloneRoom(room) {
  return newRoom(room.id, room.depth, room.threat, room.reward, room.status);
}

function newGame() {
  return {
    ready: false,
    gold: 0,
    hp: 0,
    capacity: 0,
    dead: false,
    rooms: [],
    history: [],
  };
}

function resetGame(game, gold, hp, capacity) {
  game.ready = true;
  game.gold = gold;
  game.hp = hp;
  game.capacity = capacity;
  game.dead = false;
  game.rooms = [];
  game.history = [];
}

function findRoom(game, id) {
  for (let i = 0; i < game.rooms.length; i += 1) {
    if (game.rooms[i].id === id) {
      return game.rooms[i];
    }
  }
  return null;
}

function insertRoom(game, room) {
  let index = 0;
  while (index < game.rooms.length && game.rooms[index].id < room.id) {
    index += 1;
  }
  if (index < game.rooms.length && game.rooms[index].id === room.id) {
    return false;
  }
  game.rooms.splice(index, 0, room);
  return true;
}

function removeRoom(game, id) {
  for (let i = 0; i < game.rooms.length; i += 1) {
    if (game.rooms[i].id === id) {
      const room = game.rooms[i];
      game.rooms.splice(i, 1);
      return room;
    }
  }
  return null;
}

function countStatus(game, status) {
  let total = 0;
  for (let i = 0; i < game.rooms.length; i += 1) {
    if (game.rooms[i].status === status) {
      total += 1;
    }
  }
  return total;
}

module.exports = {
  STATUS_UNEXPLORED,
  STATUS_CLEARED,
  STATUS_FAILED,
  STATUS_NAMES,
  HISTORY_LIMIT,
  newRoom,
  cloneRoom,
  newGame,
  resetGame,
  findRoom,
  insertRoom,
  removeRoom,
  countStatus,
};
