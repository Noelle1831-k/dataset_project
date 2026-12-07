function collectStats(engine) {
  let totalBytes = 0;
  let denied = 0;
  for (const event of engine.events) {
    totalBytes += event.bytes;
    if (event.action === "deny") {
      denied += 1;
    }
  }
  let pending = 0;
  for (const alert of engine.alerts) {
    if (!alert.acked) {
      pending += 1;
    }
  }
  const values = engine.events.map((event) => event.bytes);
  values.sort((left, right) => left - right);
  let average = 0;
  let median = 0;
  if (values.length > 0) {
    average = Math.floor(totalBytes / values.length);
    median = values[Math.floor((values.length - 1) / 2)];
  }
  return {
    events: engine.events.length,
    rules: engine.rules.length,
    alerts: engine.alerts.length,
    pending,
    bytes: totalBytes,
    avg: average,
    median,
    deny: denied,
  };
}

function formatStats(stats) {
  return "OK STATS events=" + stats.events + " rules=" + stats.rules +
    " alerts=" + stats.alerts + " pending=" + stats.pending +
    " bytes=" + stats.bytes + " avg=" + stats.avg +
    " median=" + stats.median + " deny=" + stats.deny;
}

function cmdStats(engine, tokens, out) {
  if (tokens.length !== 1) {
    out.push("ERR SYNTAX");
    return;
  }
  out.push(formatStats(collectStats(engine)));
}

module.exports = { collectStats, formatStats, cmdStats };
