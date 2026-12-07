"use strict";

const lexer = require("./lexer");
const KINDS = ["art", "music", "dance", "story"];
const STATUSES = ["active", "archived"];

function createExpression(values) {
  return {
    id: values.id, title: values.title, kind: values.kind,
    region: values.region, duration: values.duration,
    score: values.score, status: values.status || "active",
  };
}

function cloneExpression(expr) {
  return Object.assign({}, expr);
}

function expressionLine(expr) {
  return `EXPR id=${expr.id} kind=${expr.kind} region=${expr.region} duration=${expr.duration} score=${expr.score} status=${expr.status} title=${expr.title}`;
}

function makeExpression(args) {
  const id = lexer.readText(args, "id", 24);
  if (id.code) return { value: null, code: id.code };
  const kind = lexer.readText(args, "kind", 8);
  if (kind.code) return { value: null, code: kind.code };
  if (!KINDS.includes(kind.value)) return { value: null, code: "ARG" };
  const region = lexer.readText(args, "region", 16);
  if (region.code) return { value: null, code: region.code };
  const duration = lexer.toInt(args.duration, 1, 600);
  if (duration.code) return { value: null, code: duration.code };
  const score = lexer.toInt(args.score, 0, 10000);
  if (score.code) return { value: null, code: score.code };
  const title = lexer.readText(args, "title", 32, false, "-");
  if (title.code) return { value: null, code: title.code };
  return { value: createExpression({
    id: id.value, title: title.value, kind: kind.value, region: region.value,
    duration: duration.value, score: score.value,
  }), code: null };
}

function mutateExpression(expr, args) {
  const updates = {};
  if ("score" in args) {
    const score = lexer.toInt(args.score, 0, 10000);
    if (score.code) return score.code;
    updates.score = score.value;
  }
  if ("duration" in args) {
    const duration = lexer.toInt(args.duration, 1, 600);
    if (duration.code) return duration.code;
    updates.duration = duration.value;
  }
  if ("status" in args) {
    const status = lexer.readText(args, "status", 8);
    if (status.code) return status.code;
    if (!STATUSES.includes(status.value)) return "ARG";
    updates.status = status.value;
  }
  if (Object.keys(updates).length === 0) return "ARG";
  Object.assign(expr, updates);
  return null;
}

module.exports = { KINDS, STATUSES, createExpression, cloneExpression, expressionLine, makeExpression, mutateExpression };
