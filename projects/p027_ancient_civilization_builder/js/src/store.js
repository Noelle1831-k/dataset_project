const COSTS = {
  HOUSE: { gold: 20, faith: 0 },
  TEMPLE: { gold: 35, faith: 10 },
  MARKET: { gold: 30, faith: 0 },
};

function newState() {
  return {
    init: false,
    turn: 0,
    gold: 0,
    food: 0,
    faith: 0,
    famine: 0,
    nextId: 1,
    items: [],
    history: [],
  };
}

function resetState(state, gold, food, faith) {
  state.init = true;
  state.turn = 0;
  state.gold = gold;
  state.food = food;
  state.faith = faith;
  state.famine = 0;
  state.nextId = 1;
  state.items = [];
  state.history = [];
}

function makeItem(id, kind, workers) {
  return { id, kind, level: 1, workers, active: true };
}

function findItem(state, id) {
  const items = state.items;
  for (let i = 0; i < items.length; i += 1) {
    if (items[i].id === id) {
      return items[i];
    }
  }
  return null;
}

function addItem(state, kind, workers) {
  const id = state.nextId;
  state.nextId = id + 1;
  const item = makeItem(id, kind, workers);
  state.items.push(item);
  return item;
}

module.exports = { COSTS, newState, resetState, makeItem, findItem, addItem };
