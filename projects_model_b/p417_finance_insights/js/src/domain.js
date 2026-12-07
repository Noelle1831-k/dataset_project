// Domain entities and validated builders.
const lex = require("./lexer");
const INCOME = "income";
const EXPENSE = "expense";

function createAccount(accountId, name) {
  return { accountId, name, income: 0, expense: 0, net: 0 };
}

function buildAccount(accountId, name) {
  if (!lex.validIdentifier(accountId) || !lex.validLabel(name)) {
    return { error: "BAD_ARG" };
  }
  return { account: createAccount(accountId, name) };
}

function createTransaction(txnId, accountId, amount, category, kind) {
  return { txnId, accountId, amount, category, kind,
    delta: kind === INCOME ? amount : -amount };
}

function buildTransaction(txnId, accountId, amountText, category, kindText) {
  const amount = lex.parseInteger(amountText, 1, lex.MAX_AMOUNT);
  const kind = lex.normalizeKind(kindText);
  if (!lex.validIdentifier(txnId) || !lex.validIdentifier(accountId)) {
    return { error: "BAD_ARG" };
  }
  if (amount === undefined) return { error: "BAD_AMOUNT" };
  if (!lex.validLabel(category)) return { error: "BAD_ARG" };
  if (kind === undefined) return { error: "BAD_KIND" };
  return { txn: createTransaction(txnId, accountId, amount, category.toLowerCase(), kind) };
}

module.exports = { INCOME, EXPENSE, buildAccount, buildTransaction };
