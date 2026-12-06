const { MAX_HISTORY } = require("./store");

function pushSnapshot(stack, colony) {
  if (stack.length >= MAX_HISTORY) {
    stack.shift();
  }
  stack.push(colony.clone());
}

function canUndo(stack) {
  return stack.length > 0;
}

function restoreSnapshot(stack) {
  if (stack.length === 0) {
    return null;
  }
  return stack.pop();
}

function clearHistory(stack) {
  stack.length = 0;
  return 0;
}

function historyDepth(stack) {
  return stack.length;
}

function undoResult(colony, stack) {
  const depth = historyDepth(stack);
  return `UNDO turn=${colony.turn} structures=${colony.structures.length} depth=${depth}`;
}

module.exports = {
  pushSnapshot,
  canUndo,
  restoreSnapshot,
  clearHistory,
  historyDepth,
  undoResult,
};
