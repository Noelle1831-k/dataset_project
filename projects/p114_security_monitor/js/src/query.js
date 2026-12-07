const { parseAction, parseRange } = require("./parser");

function cmdList(engine, tokens, out) {
  if (tokens.length < 2) {
    out.push("ERR SYNTAX");
    return;
  }
  if (tokens[1] === "events") {
    listEvents(engine, tokens, out);
  } else if (tokens[1] === "alerts") {
    listAlerts(engine, tokens, out);
  } else {
    out.push("ERR SYNTAX");
  }
}

function listEvents(engine, tokens, out) {
  if (tokens.length !== 5) {
    out.push("ERR SYNTAX");
    return;
  }
  const low = parseRange(tokens[2]);
  const high = parseRange(tokens[3]);
  const action = tokens[4];
  if (low === null || high === null) {
    out.push("ERR ARG");
    return;
  }
  if (low > high) {
    out.push("ERR RANGE");
    return;
  }
  if (action !== "*" && parseAction(action) === null) {
    out.push("ERR ARG");
    return;
  }
  const selected = [];
  for (const event of engine.events) {
    if (event.bytes < low || event.bytes > high) {
      continue;
    }
    if (action !== "*" && event.action !== action) {
      continue;
    }
    selected.push(event);
  }
  out.push("OK EVENTS " + selected.length);
  for (const event of selected) {
    out.push(
      "E " + event.id + " " + event.src + " " + event.dst + " " +
      event.port + " " + event.bytes + " " + event.action
    );
  }
}

function listAlerts(engine, tokens, out) {
  if (tokens.length !== 3) {
    out.push("ERR SYNTAX");
    return;
  }
  const mode = tokens[2];
  if (mode !== "all" && mode !== "pending") {
    out.push("ERR ARG");
    return;
  }
  const selected = [];
  for (const alert of engine.alerts) {
    if (mode === "pending" && alert.acked) {
      continue;
    }
    selected.push(alert);
  }
  out.push("OK ALERTS " + selected.length);
  for (const alert of selected) {
    const status = alert.acked ? "acked" : "pending";
    out.push(
      "A " + alert.id + " " + alert.event_id + " " + alert.rule_id + " " +
      alert.severity + " " + alert.bytes + " " + status
    );
  }
}

function queryCount(engine, action) {
  let count = 0;
  for (const event of engine.events) {
    if (action === "*" || event.action === action) {
      count += 1;
    }
  }
  return count;
}

module.exports = { cmdList, listEvents, listAlerts, queryCount };
