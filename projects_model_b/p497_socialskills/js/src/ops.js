// Stateful command handlers and protocol policy.
const { commandOf, expected, parseInteger } = require("./lexer");
const { buildMember, canonicalSkill, skillIndex, scoreTotal, practiceAllowed, goalAllowed } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { formatFilter, formatLeaderboard } = require("./search");
const { reportLines } = require("./metrics");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(parts) {
    if (!expected(parts, 4)) return ["ERR ARG"];
    const member = buildMember(parts[1], parts[2], parts[3]);
    if (member === null) return ["ERR DOMAIN"];
    if (registry.get(member.id) !== undefined) return ["ERR EXISTS"];
    journal.record(registry);
    registry.add(member);
    return ["OK REGISTER id=" + member.id];
  }

  function practice(parts) {
    if (!expected(parts, 4)) return ["ERR ARG"];
    const skill = canonicalSkill(parts[2]);
    if (skill === null) return ["ERR DOMAIN"];
    const points = parseInteger(parts[3], 0, 100);
    if (points === null) return ["ERR ARG"];
    const member = registry.get(parts[1]);
    if (member === undefined) return ["ERR NOT_FOUND"];
    const index = skillIndex(skill);
    if (!practiceAllowed(member, index, points)) return ["ERR LIMIT"];
    journal.record(registry);
    member.skills[index] += points;
    member.sessions += 1;
    return ["OK PRACTICE id=" + member.id + " skill=" + skill + " score=" + member.skills[index] + " total=" + scoreTotal(member)];
  }

  function goal(parts) {
    if (!expected(parts, 4)) return ["ERR ARG"];
    const skill = canonicalSkill(parts[2]);
    const target = parseInteger(parts[3], 0, 1000);
    if (skill === null || target === null) return ["ERR DOMAIN"];
    const member = registry.get(parts[1]);
    if (member === undefined) return ["ERR NOT_FOUND"];
    if (!goalAllowed(target)) return ["ERR RANGE"];
    journal.record(registry);
    member.goals[skillIndex(skill)] = target;
    return ["OK GOAL id=" + member.id + " skill=" + skill + " target=" + target];
  }

  function execute(parts) {
    const command = commandOf(parts);
    if (command === "EXIT" || command === "QUIT") return { ok: true, lines: [], stop: true };
    if (command === "REGISTER") return { ok: true, lines: register(parts), stop: false };
    if (command === "PRACTICE") return { ok: true, lines: practice(parts), stop: false };
    if (command === "GOAL") return { ok: true, lines: goal(parts), stop: false };
    if (command === "REPORT") return { ok: true, lines: reportCommand(parts), stop: false };
    if (command === "FILTER") return { ok: true, lines: filterCommand(parts), stop: false };
    if (command === "LEADERBOARD") return { ok: true, lines: leaderCommand(parts), stop: false };
    if (command === "ROLLBACK") return { ok: true, lines: rollbackCommand(parts), stop: false };
    return { ok: false, lines: ["ERR CMD"], stop: false };
  }

  function reportCommand(parts) {
    if (!expected(parts, 2)) return ["ERR ARG"];
    const member = registry.get(parts[1]);
    return member === undefined ? ["ERR NOT_FOUND"] : reportLines(member);
  }

  function filterCommand(parts) {
    if (!expected(parts, 4)) return ["ERR ARG"];
    const skill = canonicalSkill(parts[1]);
    const low = parseInteger(parts[2], 0, 1000);
    const high = parseInteger(parts[3], 0, 1000);
    if (skill === null || low === null || high === null) return ["ERR DOMAIN"];
    if (low > high) return ["ERR RANGE"];
    return formatFilter(skill, registry.values(), low, high);
  }

  function leaderCommand(parts) {
    if (!expected(parts, 3)) return ["ERR ARG"];
    const skill = canonicalSkill(parts[1]);
    const limit = parseInteger(parts[2], 1, 100);
    if (skill === null || limit === null) return ["ERR DOMAIN"];
    return formatLeaderboard(skill, registry.values(), limit);
  }

  function rollbackCommand(parts) {
    if (!expected(parts, 2)) return ["ERR ARG"];
    const count = parseInteger(parts[1], 0, 1000);
    if (count === null) return ["ERR ARG"];
    const result = journal.rollback(registry, count);
    return ["OK ROLLBACK applied=" + result.applied + " depth=" + result.depth];
  }

  return { execute, registry, journal };
}

module.exports = { createEngine };
