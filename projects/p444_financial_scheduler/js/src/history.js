const { dropRow, putRow } = require("./store");

function historyDepth(stack) {
  return stack.length;
}

function pushRecord(stack, record) {
  if (record !== null && record !== undefined) {
    stack.push(record);
  }
}

function applyInverse(store, record) {
  const ident = record.id;
  if (record.op === "ADD") {
    dropRow(store, ident);
  } else if (record.op === "UPDATE") {
    putRow(store, record.prev);
  } else if (record.op === "DELETE") {
    putRow(store, record.prev);
  }
}

function undoLast(store, stack) {
  if (stack.length === 0) {
    return null;
  }
  const record = stack.pop();
  applyInverse(store, record);
  return record;
}

module.exports = { historyDepth, pushRecord, applyInverse, undoLast };
