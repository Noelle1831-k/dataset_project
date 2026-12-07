"use strict";

const {
  COLORS, TOOLS, ORDER_MIN, ORDER_MAX, WEIGHT_MIN, WEIGHT_MAX,
  decodeFields, inRange, parseInteger, validId, validLabel, errLine,
} = require("./lexer");
const { buildNotebook, buildPage, buildIdea, withUpdates } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

const PAGE_IDEA_CAP = 64;
const ALERT_THRESHOLD = 2000;

function createOperationEngine() {
  const engine = {
    registry: createRegistry(),
    journal: createJournal(),

    handle(verb, fields) {
      const routes = {
        NOTEBOOK: engine.cmdNotebook,
        PAGE: engine.cmdPage,
        IDEA: engine.cmdIdea,
        UPDATE: engine.cmdUpdate,
        REMOVE: engine.cmdRemove,
        ROLLBACK: engine.cmdRollback,
      };
      const handler = routes[verb];
      if (handler === undefined) {
        return [errLine("SYNTAX")];
      }
      return handler.call(engine, fields);
    },

    decode(fields, required, optional = []) {
      const result = decodeFields(fields, required, optional);
      return result.error === null
        ? { data: result.data, error: null }
        : { data: null, error: result.error };
    },

    pageTotal(pageId) {
      let total = 0;
      for (const idea of engine.registry.pageIdeas(pageId)) {
        total += idea.weight;
      }
      return total;
    },

    alert(pageId, before, after) {
      if (before < ALERT_THRESHOLD && ALERT_THRESHOLD <= after) {
        return ["ALERT page=" + pageId + " total=" + after];
      }
      return [];
    },

    cmdNotebook(fields) {
      const parsed = engine.decode(fields, ["id", "title", "color"]);
      if (parsed.error !== null) {
        return [parsed.error];
      }
      const data = parsed.data;
      if (!validId(data.id) || !validLabel(data.title)) {
        return [errLine("ARG")];
      }
      if (COLORS.indexOf(data.color) < 0) {
        return [errLine("COLOR", "color=" + data.color)];
      }
      if (engine.registry.notebook(data.id) !== undefined) {
        return [errLine("DUP", "id=" + data.id)];
      }
      if (engine.registry.capacityLeft("notebook") < 1) {
        return [errLine("LIMIT")];
      }
      engine.journal.record("NOTEBOOK", engine.registry);
      engine.registry.addNotebook(buildNotebook(data.id, data.title, data.color));
      return ["OK NOTEBOOK id=" + data.id + " color=" + data.color];
    },

    cmdPage(fields) {
      const parsed = engine.decode(fields, ["id", "nb", "order", "title"]);
      if (parsed.error !== null) {
        return [parsed.error];
      }
      const data = parsed.data;
      const order = parseInteger(data.order);
      if (!validId(data.id) || !validLabel(data.title)) {
        return [errLine("ARG")];
      }
      if (!inRange(order, ORDER_MIN, ORDER_MAX)) {
        return [errLine("ARG")];
      }
      if (engine.registry.notebook(data.nb) === undefined) {
        return [errLine("NOTFOUND", "id=" + data.nb)];
      }
      if (engine.registry.page(data.id) !== undefined) {
        return [errLine("DUP", "id=" + data.id)];
      }
      if (engine.registry.capacityLeft("page") < 1) {
        return [errLine("LIMIT")];
      }
      engine.journal.record("PAGE", engine.registry);
      engine.registry.addPage(buildPage(data.id, data.nb, order, data.title));
      return ["OK PAGE id=" + data.id + " nb=" + data.nb + " order=" + order];
    },

    cmdIdea(fields) {
      const parsed = engine.decode(fields, ["id", "page", "tool", "weight", "label", "color"]);
      if (parsed.error !== null) {
        return [parsed.error];
      }
      const data = parsed.data;
      const weight = parseInteger(data.weight);
      if (!validId(data.id) || !validLabel(data.label)) {
        return [errLine("ARG")];
      }
      if (!inRange(weight, WEIGHT_MIN, WEIGHT_MAX)) {
        return [errLine("ARG")];
      }
      if (TOOLS.indexOf(data.tool) < 0) {
        return [errLine("TOOL", "tool=" + data.tool)];
      }
      if (COLORS.indexOf(data.color) < 0) {
        return [errLine("COLOR", "color=" + data.color)];
      }
      const page = engine.registry.page(data.page);
      if (page === undefined) {
        return [errLine("NOTFOUND", "id=" + data.page)];
      }
      if (engine.registry.idea(data.id) !== undefined) {
        return [errLine("DUP", "id=" + data.id)];
      }
      if (engine.registry.pageIdeas(page.pageId).length >= PAGE_IDEA_CAP) {
        return [errLine("LIMIT")];
      }
      if (engine.registry.capacityLeft("idea") < 1) {
        return [errLine("LIMIT")];
      }
      const before = engine.pageTotal(page.pageId);
      engine.journal.record("IDEA", engine.registry);
      const idea = buildIdea(data.id, page.pageId, data.tool, weight, data.label, data.color, 0);
      engine.registry.addIdea(idea);
      const lines = ["OK IDEA id=" + idea.ideaId + " page=" + page.pageId + " weight=" + weight];
      return lines.concat(engine.alert(page.pageId, before, before + weight));
    },

    cmdUpdate(fields) {
      const parsed = engine.decode(fields, ["id"], ["weight", "label", "color", "tool"]);
      if (parsed.error !== null) {
        return [parsed.error];
      }
      const data = parsed.data;
      if (Object.keys(data).length === 1) {
        return [errLine("ARG")];
      }
      const changes = {};
      if (Object.prototype.hasOwnProperty.call(data, "weight")) {
        const weight = parseInteger(data.weight);
        if (!inRange(weight, WEIGHT_MIN, WEIGHT_MAX)) {
          return [errLine("ARG")];
        }
        changes.weight = weight;
      }
      if (Object.prototype.hasOwnProperty.call(data, "label")) {
        if (!validLabel(data.label)) {
          return [errLine("ARG")];
        }
        changes.label = data.label;
      }
      if (Object.prototype.hasOwnProperty.call(data, "color")) {
        if (COLORS.indexOf(data.color) < 0) {
          return [errLine("COLOR", "color=" + data.color)];
        }
        changes.color = data.color;
      }
      if (Object.prototype.hasOwnProperty.call(data, "tool")) {
        if (TOOLS.indexOf(data.tool) < 0) {
          return [errLine("TOOL", "tool=" + data.tool)];
        }
        changes.tool = data.tool;
      }
      const idea = engine.registry.idea(data.id);
      if (idea === undefined) {
        return [errLine("NOTFOUND", "id=" + data.id)];
      }
      const before = engine.pageTotal(idea.pageId);
      engine.journal.record("UPDATE", engine.registry);
      const updated = withUpdates(idea, changes);
      engine.registry.ideas.set(idea.ideaId, updated);
      const delta = updated.weight - idea.weight;
      const after = before + delta;
      const lines = ["OK UPDATE id=" + updated.ideaId + " weight=" + updated.weight +
        " delta=" + delta];
      return lines.concat(engine.alert(idea.pageId, before, after));
    },

    cmdRemove(fields) {
      const kinds = ["idea", "page", "notebook"];
      const allowed = new Set(kinds);
      const data = require("./lexer").gather(fields, allowed);
      if (data === null) {
        return [errLine("SYNTAX")];
      }
      const present = kinds.filter((kind) => Object.prototype.hasOwnProperty.call(data, kind));
      if (present.length !== 1) {
        return [errLine("ARG")];
      }
      const kind = present[0];
      const target = data[kind];
      if (!validId(target)) {
        return [errLine("ARG")];
      }
      let found = false;
      if (kind === "idea") {
        found = engine.registry.idea(target) !== undefined;
      } else if (kind === "page") {
        found = engine.registry.page(target) !== undefined;
      } else {
        found = engine.registry.notebook(target) !== undefined;
      }
      if (!found) {
        return [errLine("NOTFOUND", "id=" + target)];
      }
      engine.journal.record("REMOVE", engine.registry);
      let removed = 0;
      if (kind === "idea") {
        removed = engine.registry.removeIdea(target);
      } else if (kind === "page") {
        removed = engine.registry.removePage(target);
      } else {
        removed = engine.registry.removeNotebook(target);
      }
      return ["OK REMOVE kind=" + kind + " id=" + target + " items=" + removed];
    },

    cmdRollback(fields) {
      const parsed = engine.decode(fields, ["steps"]);
      if (parsed.error !== null) {
        return [parsed.error];
      }
      const steps = parseInteger(parsed.data.steps);
      if (steps === null || steps < 1) {
        return [errLine("ARG")];
      }
      const restored = engine.journal.rollback(steps);
      if (restored === null) {
        return [errLine("STATE")];
      }
      engine.registry = restored;
      return ["OK ROLLBACK steps=" + steps + " seq=" + restored.seq +
        " history=" + engine.journal.depth()];
    },
  };
  return engine;
}

module.exports = { createOperationEngine, PAGE_IDEA_CAP, ALERT_THRESHOLD };
