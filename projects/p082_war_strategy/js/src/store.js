const MAX_TERRITORIES = 64;
const HISTORY_LIMIT = 64;

function makeTerritory(index) {
  return { owner: 0, garrison: 0, level: 0, value: 10 + (index * 7) % 20 };
}

function createGame(count, gold) {
  const terr = [];
  for (let index = 1; index <= count; index += 1) {
    terr.push(makeTerritory(index));
  }
  const capital = terr[0];
  capital.owner = 1;
  capital.garrison = 20;
  capital.value = 30;
  return { n: count, gold, turn: 0, terr, history: [] };
}

function validTid(game, tid) {
  if (tid === null || tid === undefined) {
    return false;
  }
  return tid >= 1 && tid <= game.n;
}

function adjacent(game, left, right) {
  if (left === right) {
    return false;
  }
  if (Math.abs(left - right) === 1) {
    return true;
  }
  if (game.n <= 2) {
    return false;
  }
  return (left === 1 && right === game.n) || (right === 1 && left === game.n);
}

function snapshot(game) {
  const cells = [];
  for (const territory of game.terr) {
    cells.push([territory.owner, territory.garrison, territory.level, territory.value]);
  }
  return { gold: game.gold, turn: game.turn, cells };
}

function restore(game, saved) {
  game.gold = saved.gold;
  game.turn = saved.turn;
  for (let index = 0; index < saved.cells.length; index += 1) {
    const cell = saved.cells[index];
    const territory = game.terr[index];
    territory.owner = cell[0];
    territory.garrison = cell[1];
    territory.level = cell[2];
    territory.value = cell[3];
  }
}

function ownedCount(game) {
  let total = 0;
  for (const territory of game.terr) {
    if (territory.owner === 1) {
      total += 1;
    }
  }
  return total;
}

function ownedSum(game, field) {
  let total = 0;
  for (const territory of game.terr) {
    if (territory.owner === 1) {
      total += territory[field];
    }
  }
  return total;
}

module.exports = {
  MAX_TERRITORIES, HISTORY_LIMIT, makeTerritory, createGame, validTid,
  adjacent, snapshot, restore, ownedCount, ownedSum,
};
