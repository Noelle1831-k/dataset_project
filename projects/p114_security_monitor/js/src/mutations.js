const {
  MAX_ALERTS,
  parseIdent,
  parsePort,
  parseBytes,
  parseAction,
  parseSeverity,
  parseThreshold,
} = require("./parser");
const {
  recordEventAdd,
  recordEventUpdate,
  recordRuleAdd,
  recordScan,
  recordAck,
} = require("./history");

function ruleMatches(rule, event) {
  if (rule.pattern === "*") {
    return true;
  }
  return event.src.includes(rule.pattern);
}

function cmdEvent(engine, tokens, out) {
  if (tokens.length !== 7) {
    out.push("ERR SYNTAX");
    return;
  }
  const eventId = parseIdent(tokens[1]);
  const src = parseIdent(tokens[2]);
  const dst = parseIdent(tokens[3]);
  const port = parsePort(tokens[4]);
  const byteCount = parseBytes(tokens[5]);
  const action = parseAction(tokens[6]);
  if ([eventId, src, dst, port, byteCount, action].some((v) => v === null)) {
    out.push("ERR ARG");
    return;
  }
  const event = { id: eventId, src, dst, port, bytes: byteCount, action };
  const index = engine.findEvent(eventId);
  if (index >= 0) {
    if (!recordEventUpdate(engine, index, engine.events[index])) {
      out.push("ERR CAPACITY");
      return;
    }
    engine.events[index] = event;
  } else {
    if (!engine.eventCapacity()) {
      out.push("ERR CAPACITY");
      return;
    }
    if (!recordEventAdd(engine, engine.events.length)) {
      out.push("ERR CAPACITY");
      return;
    }
    engine.events.push(event);
  }
  out.push("OK EVENT " + eventId);
}

function cmdRule(engine, tokens, out) {
  if (tokens.length !== 5) {
    out.push("ERR SYNTAX");
    return;
  }
  const ruleId = parseIdent(tokens[1]);
  const pattern = parseIdent(tokens[2]);
  const severity = parseSeverity(tokens[3]);
  const threshold = parseThreshold(tokens[4]);
  if ([ruleId, pattern, severity, threshold].some((v) => v === null)) {
    out.push("ERR ARG");
    return;
  }
  if (engine.findRule(ruleId) >= 0) {
    out.push("ERR DUPLICATE");
    return;
  }
  if (!engine.ruleCapacity()) {
    out.push("ERR CAPACITY");
    return;
  }
  if (!recordRuleAdd(engine, engine.rules.length)) {
    out.push("ERR CAPACITY");
    return;
  }
  engine.rules.push({ id: ruleId, pattern, severity, threshold });
  out.push("OK RULE " + ruleId);
}

function matchPairs(engine, known) {
  const pairs = [];
  for (const event of engine.events) {
    for (const rule of engine.rules) {
      const key = event.id + "\u0000" + rule.id;
      if (known.has(key)) {
        continue;
      }
      if (ruleMatches(rule, event) && event.bytes >= rule.threshold) {
        pairs.push({ event, rule });
      }
    }
  }
  return pairs;
}

function cmdScan(engine, tokens, out) {
  if (tokens.length !== 1) {
    out.push("ERR SYNTAX");
    return;
  }
  const known = new Set();
  for (const alert of engine.alerts) {
    known.add(alert.event_id + "\u0000" + alert.rule_id);
  }
  const pairs = matchPairs(engine, known);
  if (engine.alerts.length + pairs.length > MAX_ALERTS) {
    out.push("ERR CAPACITY");
    return;
  }
  if (!recordScan(engine, engine.alerts.length)) {
    out.push("ERR CAPACITY");
    return;
  }
  for (const pair of pairs) {
    engine.alerts.push({
      id: "A" + engine.nextAlert,
      event_id: pair.event.id,
      rule_id: pair.rule.id,
      severity: pair.rule.severity,
      bytes: pair.event.bytes,
      acked: false,
    });
    engine.nextAlert += 1;
  }
  out.push("OK SCAN " + pairs.length);
}

function cmdAck(engine, tokens, out) {
  if (tokens.length !== 2) {
    out.push("ERR SYNTAX");
    return;
  }
  const alertId = parseIdent(tokens[1]);
  if (alertId === null) {
    out.push("ERR ARG");
    return;
  }
  const index = engine.findAlert(alertId);
  if (index < 0) {
    out.push("ERR NOT_FOUND");
    return;
  }
  if (engine.alerts[index].acked) {
    out.push("ERR ALREADY_ACKED");
    return;
  }
  if (!recordAck(engine, index)) {
    out.push("ERR CAPACITY");
    return;
  }
  engine.alerts[index].acked = true;
  out.push("OK ACK " + alertId);
}

module.exports = { ruleMatches, cmdEvent, cmdRule, cmdScan, cmdAck };
