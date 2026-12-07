// Stateful referee operations: stepping, flagging, rollback and state rendering.
const domain = require("./domain");
const { LexError } = require("./lexer");

function createOperationEngine(registry, journal) {
  let match = null;

  function attached() {
    return match !== null;
  }

  function requireMatch() {
    if (match === null) {
      throw new LexError("STATE", "no match");
    }
    return match;
  }

  function initMatch(home, away, mode) {
    if (match !== null) {
      throw new LexError("DUP", "INIT");
    }
    const fresh = domain.createMatch(home, away, mode);
    if (fresh === null) {
      throw new LexError("ARG", "teams");
    }
    match = fresh;
    registry.bind(match);
    journal.record("INIT", null, match, 0);
    return `OK INIT ${home} ${away} ${mode}`;
  }

  function step(count) {
    const current = requireMatch();
    const incidents = count * domain.MODE_WEIGHT[current.mode];
    journal.push(domain.snapshotMatch(current), "STEP");
    const baseTick = current.tick;
    current.tick = baseTick + count;
    for (let offset = 0; offset < incidents; offset += 1) {
      const ident = (baseTick + offset) % 2 === 0 ? current.home : current.away;
      const team = registry.lookup(ident);
      team.discipline += 20;
      domain.clampDiscipline(team);
    }
    journal.record("STEP", null, current, incidents);
    return `OK STEP ${current.tick} ${incidents}`;
  }

  function flag(ident, kind) {
    const current = requireMatch();
    const team = registry.lookup(ident);
    if (team === undefined) {
      throw new LexError("NOTFOUND", ident);
    }
    journal.push(domain.snapshotMatch(current), "FLAG");
    const penalty = domain.penaltyFor(kind, current.mode);
    const before = team.discipline;
    team.discipline += penalty;
    domain.clampDiscipline(team);
    current.flags += 1;
    let escalated = 0;
    if (kind === "FOUL") {
      team.fouls += 1;
      current.fouls += 1;
    } else if (kind === "OFFSIDE") {
      team.offsides += 1;
    } else if (kind === "TIME") {
      team.times += 1;
    } else if (kind === "CARD") {
      team.cards += 1;
      current.cards += 1;
      if (team.cards % domain.CARDS_THRESHOLD === 0) {
        team.discipline += domain.CARD_ESCALATION;
        domain.clampDiscipline(team);
        escalated = 1;
      }
    } else if (kind === "GOAL") {
      team.goals += 1;
      current.goals += 1;
    }
    if (before < domain.ALERT_THRESHOLD && team.discipline >= domain.ALERT_THRESHOLD) {
      current.alerts += 1;
      escalated = 1;
    }
    journal.record("FLAG", ident, current, penalty);
    return `OK FLAG ${ident} ${kind} disc=${team.discipline} cards=${team.cards} goals=${team.goals} esc=${escalated}`;
  }

  function undo() {
    requireMatch();
    const snap = journal.pop();
    if (snap === null) {
      throw new LexError("EMPTY", "UNDO");
    }
    domain.restoreMatch(match, snap);
    journal.record("UNDO", null, match, 0);
    return `OK UNDO ${match.tick}`;
  }

  function state() {
    const current = requireMatch();
    const home = registry.lookup(current.home);
    const away = registry.lookup(current.away);
    return `STATE tick=${current.tick} mode=${current.mode} ` +
      `${current.home}=${home.goals}/${home.discipline} ${current.away}=${away.goals}/${away.discipline}`;
  }

  function getMatch() {
    return match;
  }

  return { initMatch, step, flag, undo, state, attached, getMatch };
}

module.exports = { createOperationEngine };
