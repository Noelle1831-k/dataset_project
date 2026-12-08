// Stateful domain operations, scoring policy and alert thresholds.
const { MAX_CHARS, MAX_PARTIES, MAX_MEMBERS, buildCharacter, buildParty, statInRange, tierInRange } = require("./domain");
const { checkKeys, intArg, roleArg, validId } = require("./lexer");

const ALERT_POWER_FLOOR = 300;
const ALERT_ROLE_FLOOR = 3;
const SYNERGY_BAND = 200;
const HARMONY_WEIGHT = 40;
const ROLE_WEIGHT = 150;
const POWER_WEIGHT = 2;

function failure(code, detail) {
  return { ok: false, line: `ERR ${code} ${detail}` };
}

function success(line) {
  return { ok: true, line };
}

function evaluateParty(party, members) {
  const n = members.length;
  let totalPower = 0;
  let totalSync = 0;
  for (let i = 0; i < n; i += 1) {
    totalPower += members[i].power;
    totalSync += members[i].synergy;
  }
  const avgPower = Math.floor(totalPower / n);
  const avgSync = Math.floor(totalSync / n);
  const roleSet = new Set();
  members.forEach((ch) => roleSet.add(ch.role));
  let harmony = 0;
  for (let i = 0; i < n; i += 1) {
    for (let j = i + 1; j < n; j += 1) {
      if (Math.abs(members[i].synergy - members[j].synergy) <= SYNERGY_BAND) {
        harmony += 1;
      }
    }
  }
  const score = avgPower * POWER_WEIGHT + avgSync + roleSet.size * ROLE_WEIGHT + harmony * HARMONY_WEIGHT;
  return { pid: party.pid, score, avgPower, avgSync, roles: roleSet.size, harmony, members: n };
}

function alertsFor(metrics) {
  const tags = [];
  if (metrics.avgPower < ALERT_POWER_FLOOR) {
    tags.push("LOW_POWER");
  }
  if (metrics.roles < ALERT_ROLE_FLOOR) {
    tags.push("ROLE_IMBALANCE");
  }
  if (metrics.harmony === 0 && metrics.members >= 2) {
    tags.push("NO_SYNERGY");
  }
  return tags.length === 0 ? "NONE" : tags.join("+");
}

function renderEval(metrics) {
  return `OK EVAL pid=${metrics.pid} score=${metrics.score} avg_power=${metrics.avgPower} avg_sync=${metrics.avgSync} roles=${metrics.roles} harmony=${metrics.harmony} members=${metrics.members} alerts=${alertsFor(metrics)}`;
}

function createOperationEngine(registry, journal) {
  function register(args) {
    const keys = checkKeys(args, ["cid", "role", "power", "synergy", "tier"]);
    if (!keys.ok) {
      return failure("SYNTAX", `key=${keys.extra}`);
    }
    if (!validId(args.cid)) {
      return failure("BAD_ARG", "cid");
    }
    const role = roleArg(args);
    if (!role.ok) {
      return failure("BAD_ARG", "role");
    }
    const power = intArg(args, "power");
    if (!power.ok || !statInRange(power.value)) {
      return failure("BAD_ARG", "power");
    }
    const synergy = intArg(args, "synergy");
    if (!synergy.ok || !statInRange(synergy.value)) {
      return failure("BAD_ARG", "synergy");
    }
    const tier = intArg(args, "tier");
    if (!tier.ok || !tierInRange(tier.value)) {
      return failure("BAD_ARG", "tier");
    }
    if (registry.findChar(args.cid) !== undefined) {
      return failure("DUP_ID", `cid=${args.cid}`);
    }
    if (registry.state.chars.length >= MAX_CHARS && registry.slotFor(args.cid) < 0) {
      return failure("FULL", "roster");
    }
    const ch = buildCharacter(args.cid, role.role, power.value, synergy.value, tier.value);
    if (ch === null) {
      return failure("BAD_ARG", "record");
    }
    journal.record(registry);
    registry.addChar(ch);
    return success(`OK REGISTER cid=${args.cid} role=${role.role} total=${registry.countChars()}`);
  }

  function update(args) {
    const keys = checkKeys(args, ["cid", "field", "value"]);
    if (!keys.ok) {
      return failure("SYNTAX", `key=${keys.extra}`);
    }
    if (!validId(args.cid)) {
      return failure("BAD_ARG", "cid");
    }
    const field = args.field;
    if (field !== "power" && field !== "synergy" && field !== "tier") {
      return failure("BAD_FIELD", `field=${field === undefined ? "-" : field}`);
    }
    const value = intArg(args, "value");
    if (!value.ok) {
      return failure("BAD_ARG", "value");
    }
    if (field === "tier") {
      if (!tierInRange(value.value)) {
        return failure("BAD_ARG", "tier_range");
      }
    } else if (!statInRange(value.value)) {
      return failure("BAD_ARG", `${field}_range`);
    }
    const ch = registry.findChar(args.cid);
    if (ch === undefined) {
      return failure("NOT_FOUND", `cid=${args.cid}`);
    }
    journal.record(registry);
    ch[field] = value.value;
    return success(`OK UPDATE cid=${args.cid} field=${field} value=${value.value}`);
  }

  function remove(args) {
    const keys = checkKeys(args, ["cid"]);
    if (!keys.ok) {
      return failure("SYNTAX", `key=${keys.extra}`);
    }
    if (!validId(args.cid)) {
      return failure("BAD_ARG", "cid");
    }
    if (registry.findChar(args.cid) === undefined) {
      return failure("NOT_FOUND", `cid=${args.cid}`);
    }
    journal.record(registry);
    const touched = registry.dropChar(args.cid);
    return success(`OK REMOVE cid=${args.cid} parties_touched=${touched} total=${registry.countChars()}`);
  }

  function form(args) {
    const keys = checkKeys(args, ["pid", "members"]);
    if (!keys.ok) {
      return failure("SYNTAX", `key=${keys.extra}`);
    }
    if (!validId(args.pid)) {
      return failure("BAD_ARG", "pid");
    }
    if (args.members === undefined || args.members === "") {
      return failure("BAD_ARG", "members");
    }
    const members = args.members.split(",");
    for (let i = 0; i < members.length; i += 1) {
      if (!validId(members[i])) {
        return failure("BAD_ARG", `member=${members[i]}`);
      }
    }
    if (members.length < 1 || members.length > MAX_MEMBERS) {
      return failure("RANGE", `members=${members.length}`);
    }
    const seen = new Set();
    for (let i = 0; i < members.length; i += 1) {
      if (seen.has(members[i])) {
        return failure("DUP_MEMBER", `cid=${members[i]}`);
      }
      if (registry.findChar(members[i]) === undefined) {
        return failure("BAD_MEMBER", `cid=${members[i]}`);
      }
      seen.add(members[i]);
    }
    if (registry.findParty(args.pid) !== undefined) {
      return failure("DUP_PARTY", `pid=${args.pid}`);
    }
    if (registry.state.parties.length >= MAX_PARTIES) {
      return failure("FULL", "parties");
    }
    const party = buildParty(args.pid, members);
    if (party === null) {
      return failure("BAD_ARG", "party");
    }
    journal.record(registry);
    registry.addParty(party);
    return success(`OK FORM pid=${args.pid} members=${members.length}`);
  }

  return { register, update, remove, form };
}

module.exports = { ALERT_POWER_FLOOR, SYNERGY_BAND, failure, success, evaluateParty, alertsFor, renderEval, createOperationEngine };
