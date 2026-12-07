// Stateful command policy and protocol rendering.
const { buildAccount, buildTransaction } = require("./domain");
const lex = require("./lexer");
const search = require("./search");
const metrics = require("./metrics");
const { createJournal } = require("./journal");

function createOperationEngine(registry) {
  const journal = createJournal();

  function account(args) {
    if (!lex.commandArity("ACCOUNT", args.length)) return ["ERR SYNTAX"];
    const built = buildAccount(args[0], args[1]);
    if (built.error) return [`ERR ${built.error}`];
    if (!registry.addAccount(built.account)) return ["ERR ACCOUNT_DUP"];
    journal.record("account", built.account.accountId);
    return [`OK ACCOUNT ${built.account.accountId} ${built.account.name}`];
  }

  function record(args) {
    if (!lex.commandArity("RECORD", args.length)) return ["ERR SYNTAX"];
    const built = buildTransaction(args[0], args[1], args[2], args[3], args[4]);
    if (built.error) return [`ERR ${built.error}`];
    if (!registry.account(built.txn.accountId)) return ["ERR ACCOUNT_NOT_FOUND"];
    if (!registry.addTransaction(built.txn)) return ["ERR TXN_DUP"];
    journal.record("record", built.txn.txnId);
    return [`OK RECORD ${built.txn.txnId} ${built.txn.delta} ${registry.account(built.txn.accountId).net}`];
  }

  function update(args) {
    if (!lex.commandArity("UPDATE", args.length)) return ["ERR SYNTAX"];
    const txn = registry.transaction(args[0]);
    const amount = lex.parseInteger(args[1], 1, lex.MAX_AMOUNT);
    if (amount === undefined) return ["ERR BAD_AMOUNT"];
    if (!lex.validLabel(args[2])) return ["ERR BAD_ARG"];
    if (!txn) return ["ERR TXN_NOT_FOUND"];
    journal.record("update", [txn.txnId, txn.amount, txn.category]);
    registry.reviseTransaction(txn.txnId, amount, args[2].toLowerCase());
    return [`OK UPDATE ${txn.txnId} ${txn.delta} ${registry.account(txn.accountId).net}`];
  }

  function remove(args) {
    if (!lex.commandArity("REMOVE", args.length)) return ["ERR SYNTAX"];
    const txn = registry.transaction(args[0]);
    if (!txn) return ["ERR TXN_NOT_FOUND"];
    journal.record("remove", txn);
    registry.removeTransaction(txn.txnId);
    return [`OK REMOVE ${txn.txnId} ${registry.account(txn.accountId).net}`];
  }

  function rollback(args) {
    if (!lex.commandArity("ROLLBACK", args.length)) return ["ERR SYNTAX"];
    const steps = lex.parseInteger(args[0], 1, 1000000000);
    if (steps === undefined) return ["ERR BAD_ARG"];
    if (journal.depth() === 0) return ["ERR EMPTY_JOURNAL"];
    if (steps > journal.depth()) return ["ERR BAD_ARG"];
    const remaining = journal.rollback(registry, steps);
    return [`OK ROLLBACK ${steps} ${remaining}`];
  }

  function applyFilter(args) {
    if (!lex.commandArity("FILTER", args.length)) return ["ERR SYNTAX"];
    const owner = registry.account(args[0]);
    if (!owner) return ["ERR ACCOUNT_NOT_FOUND"];
    let kind = args[1].toLowerCase();
    if (kind !== "all") {
      kind = lex.normalizeKind(kind);
      if (kind === undefined) return ["ERR BAD_KIND"];
    }
    const low = lex.parseInteger(args[2], 0, lex.MAX_AMOUNT);
    const high = lex.parseInteger(args[3], 0, lex.MAX_AMOUNT);
    if (low === undefined || high === undefined || low > high) return ["ERR BAD_RANGE"];
    return search.renderFilter(search.filterTransactions(registry.txnsFor(owner.accountId), kind, low, high));
  }

  function report(args) {
    if (args.length === 2 && args[0].toLowerCase() === "top") {
      const limit = lex.parseInteger(args[1], 1, 20);
      if (limit === undefined) return ["ERR BAD_ARG"];
      return metrics.renderRankings(search.rankAccounts(registry.allAccounts(), limit));
    }
    if (args.length !== 1) return ["ERR SYNTAX"];
    const owner = registry.account(args[0]);
    if (!owner) return ["ERR ACCOUNT_NOT_FOUND"];
    return [metrics.renderAccountReport(owner, registry.txnsFor(owner.accountId))];
  }

  return { journal, account, record, update, remove, rollback, filter: applyFilter, report };
}

module.exports = { createOperationEngine };
