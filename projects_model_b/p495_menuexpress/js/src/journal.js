// Factory for a LIFO journal storing inverse updates and entity snapshots.
const { cloneMenu } = require("./domain");

function createJournal() {
  const entries = [];
  let sequence = 0;

  function push(kind, key, previous = null) {
    sequence += 1;
    entries.push({ kind, key, previous });
  }

  function recordRegister(rid) {
    push("RESTAURANT", rid);
  }

  function recordDish(did) {
    push("DISH", did);
  }

  function recordBuild(mid) {
    push("MENU", mid);
  }

  function recordUpdate(menu) {
    push("MENU_UPDATE", menu.mid, cloneMenu(menu));
  }

  function depth() {
    return entries.length;
  }

  function getSequence() {
    return sequence;
  }

  function rollback(steps, repository) {
    let applied = 0;
    while (applied < steps && entries.length > 0) {
      const record = entries.pop();
      if (record.kind === "RESTAURANT") {
        repository.removeRestaurant(record.key);
      } else if (record.kind === "DISH") {
        repository.removeDish(record.key);
      } else if (record.kind === "MENU") {
        repository.removeMenu(record.key);
      } else if (record.kind === "MENU_UPDATE") {
        repository.restoreMenu(record.previous);
      }
      applied += 1;
    }
    return applied;
  }

  return { recordRegister, recordDish, recordBuild, recordUpdate,
    depth, getSequence, rollback };
}

module.exports = { createJournal };
