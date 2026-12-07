// Indexed repository with aggregate counters.
const { INCOME } = require("./domain");

function createRegistry() {
  const accounts = new Map();
  const transactions = new Map();
  let createdAccounts = 0;
  let createdTxns = 0;

  function applyTotals(account, kind, amount, sign) {
    if (kind === INCOME) account.income += sign * amount;
    else account.expense += sign * amount;
    account.net = account.income - account.expense;
  }

  function account(accountId) { return accounts.get(accountId); }
  function transaction(txnId) { return transactions.get(txnId); }

  function addAccount(item) {
    if (accounts.has(item.accountId)) return false;
    accounts.set(item.accountId, item);
    createdAccounts += 1;
    return true;
  }

  function dropAccount(accountId) { return accounts.delete(accountId); }

  function addTransaction(txn) {
    const owner = accounts.get(txn.accountId);
    if (!owner || transactions.has(txn.txnId)) return false;
    transactions.set(txn.txnId, txn);
    createdTxns += 1;
    applyTotals(owner, txn.kind, txn.amount, 1);
    return true;
  }

  function removeTransaction(txnId) {
    const txn = transactions.get(txnId);
    if (!txn) return undefined;
    transactions.delete(txnId);
    applyTotals(accounts.get(txn.accountId), txn.kind, txn.amount, -1);
    return txn;
  }

  function reviseTransaction(txnId, amount, category) {
    const txn = transactions.get(txnId);
    if (!txn) return undefined;
    const owner = accounts.get(txn.accountId);
    applyTotals(owner, txn.kind, txn.amount, -1);
    txn.amount = amount;
    txn.category = category;
    txn.delta = txn.kind === INCOME ? amount : -amount;
    applyTotals(owner, txn.kind, amount, 1);
    return txn;
  }

  function txnsFor(accountId) {
    return Array.from(transactions.values()).filter((txn) => txn.accountId === accountId);
  }

  function allAccounts() { return Array.from(accounts.values()); }
  return { account, transaction, addAccount, dropAccount, addTransaction,
    removeTransaction, reviseTransaction, txnsFor, allAccounts,
    counters: () => ({ accounts: createdAccounts, txns: createdTxns }) };
}

module.exports = { createRegistry };
