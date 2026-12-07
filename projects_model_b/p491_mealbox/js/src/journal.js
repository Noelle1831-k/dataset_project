const { DomainError } = require("./domain");

function createJournal() {
  const histories = new Map();

  function capture(user) {
    if (!histories.has(user.uid)) {
      histories.set(user.uid, []);
    }
    histories.get(user.uid).push({
      version: user.version,
      day: user.day,
      window: user.window,
      selections: new Map(user.selections),
    });
  }

  function restore(user) {
    const stack = histories.get(user.uid) || [];
    if (stack.length === 0) {
      throw new DomainError("EMPTY");
    }
    const snapshot = stack.pop();
    user.version = snapshot.version;
    user.day = snapshot.day;
    user.window = snapshot.window;
    user.selections = new Map(snapshot.selections);
    return snapshot;
  }

  function depth(uid) {
    return (histories.get(uid) || []).length;
  }

  return { capture, restore, depth };
}

module.exports = { createJournal };
