// Append-only mutation journal with inverse replay.
function createJournal() {
  const entries = [];

  function record(action, payload) {
    entries.push({ action, payload });
  }

  function depth() {
    return entries.length;
  }

  function rollback(registry, steps) {
    for (let i = 0; i < steps; i += 1) {
      const entry = entries.pop();
      if (entry.action === "account") registry.dropAccount(entry.payload);
      else if (entry.action === "record") registry.removeTransaction(entry.payload);
      else if (entry.action === "update") {
        const [txnId, oldAmount, oldCategory] = entry.payload;
        registry.reviseTransaction(txnId, oldAmount, oldCategory);
      } else if (entry.action === "remove") registry.addTransaction(entry.payload);
    }
    return entries.length;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
