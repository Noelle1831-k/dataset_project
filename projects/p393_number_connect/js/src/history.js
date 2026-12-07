const MAX_HISTORY = 2048;

class History {
  constructor() {
    this.records = [];
    this.undos = 0;
    this.steps = 0;
  }

  clear() {
    this.records = [];
    this.undos = 0;
    this.steps = 0;
  }

  canPush() {
    return this.records.length < MAX_HISTORY;
  }

  recordSet(r, c, oldValue) {
    if (!this.canPush()) {
      return false;
    }
    this.records.push(["SET", r, c, oldValue]);
    return true;
  }

  recordStep(r, c, value) {
    if (!this.canPush()) {
      return false;
    }
    this.records.push(["STEP", r, c, value]);
    this.steps += 1;
    return true;
  }

  popRecord() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records.pop();
  }
}

function undoLast(store, hist) {
  const record = hist.popRecord();
  if (record === null) {
    return "ERR HISTORY_EMPTY";
  }
  const kind = record[0];
  if (kind === "SET") {
    store.put(record[1], record[2], record[3]);
  } else {
    store.popPath();
    hist.steps -= 1;
  }
  hist.undos += 1;
  return kind;
}

module.exports = { History, undoLast, MAX_HISTORY };
