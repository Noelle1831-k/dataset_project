const HISTORY_LIMIT = 30;

function cloneItems(items) {
  const copy = [];
  for (let i = 0; i < items.length; i += 1) {
    const it = items[i];
    copy.push({
      id: it.id,
      kind: it.kind,
      level: it.level,
      workers: it.workers,
      active: it.active,
    });
  }
  return copy;
}

function snapshot(state) {
  return {
    turn: state.turn,
    gold: state.gold,
    food: state.food,
    faith: state.faith,
    famine: state.famine,
    nextId: state.nextId,
    items: cloneItems(state.items),
  };
}

function restore(state, snap) {
  state.turn = snap.turn;
  state.gold = snap.gold;
  state.food = snap.food;
  state.faith = snap.faith;
  state.famine = snap.famine;
  state.nextId = snap.nextId;
  state.items = cloneItems(snap.items);
}

function push(state) {
  const stack = state.history;
  if (stack.length >= HISTORY_LIMIT) {
    stack.shift();
  }
  stack.push(snapshot(state));
}

function discardLast(state) {
  if (state.history.length > 0) {
    state.history.pop();
  }
}

function undo(state) {
  const stack = state.history;
  if (stack.length === 0) {
    return "ERR EMPTY_HISTORY";
  }
  const snap = stack.pop();
  restore(state, snap);
  return "OK UNDO";
}

function historyDepth(state) {
  let depth = 0;
  for (let i = 0; i < state.history.length; i += 1) {
    depth += 1;
  }
  return depth;
}

module.exports = { HISTORY_LIMIT, cloneItems, snapshot, restore, push, discardLast, undo, historyDepth };
