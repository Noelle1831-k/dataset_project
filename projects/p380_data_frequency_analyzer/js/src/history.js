const store = require("./store");

const ACT_NEW = 1;
const ACT_ADD = 2;
const ACT_DEL = 3;
const ACT_SET = 4;

function push(app, kind, dsIndex, slot, oldValue, newValue) {
  app.hist.push({ kind, ds: dsIndex, slot, old: oldValue, new: newValue });
}

function undoOne(app) {
  if (app.hist.length === 0) {
    return false;
  }
  const action = app.hist.pop();
  const dsIndex = action.ds;
  if (action.kind === ACT_NEW) {
    store.removeDs(app, dsIndex);
    return true;
  }
  if (dsIndex < 0 || dsIndex >= app.sets.length) {
    return true;
  }
  const ds = app.sets[dsIndex];
  if (action.kind === ACT_ADD) {
    store.removeAt(ds, action.slot);
  } else if (action.kind === ACT_DEL) {
    store.insertAt(ds, action.slot, action.old);
  } else if (action.kind === ACT_SET) {
    store.setAt(ds, action.slot, action.old);
  }
  return true;
}

function undoMany(app, count) {
  if (count > app.hist.length) {
    return -1;
  }
  let applied = 0;
  while (applied < count) {
    if (!undoOne(app)) {
      break;
    }
    applied += 1;
  }
  return applied;
}

module.exports = { ACT_NEW, ACT_ADD, ACT_DEL, ACT_SET, push, undoOne, undoMany };
