"use strict";

const { buildShape, shapeArea } = require("./domain");
const { parseInteger, requireKeys } = require("./lexer");

function failure(code) {
  return ["ERR " + code];
}

function has(args, key) {
  return Object.prototype.hasOwnProperty.call(args, key);
}

function createOperations(registry, journal) {
  return {
    register(args) {
      const built = buildShape(args);
      if (built.error !== null) {
        return failure(built.error);
      }
      const shape = built.shape;
      if (registry.get(shape.ident) !== null) {
        return failure("EXISTS");
      }
      if (!registry.add(shape)) {
        return failure("FULL");
      }
      const version = journal.commit(registry);
      return ["OK REGISTER id=" + shape.ident + " version=" + version +
        " area=" + shapeArea(shape)];
    },

    transform(args) {
      if (!has(args, "id") || !has(args, "op")) {
        return failure("ARG");
      }
      const ident = args.id;
      const op = args.op;
      let allowed = ["id", "op"];
      if (op === "move") {
        allowed = allowed.concat(["dx", "dy"]);
      } else if (op === "scale") {
        allowed.push("factor");
      } else if (op === "rotate") {
        allowed.push("angle");
      } else if (op === "skew") {
        allowed.push("sx");
      } else if (op === "distort") {
        allowed.push("amount");
      } else {
        return failure("ARG");
      }
      const badKey = requireKeys(args, allowed, []);
      if (badKey !== null) {
        return failure(badKey);
      }
      const shape = registry.get(ident);
      if (shape === null) {
        return failure("NOT_FOUND");
      }
      if (op === "move") {
        if (!has(args, "dx") && !has(args, "dy")) {
          return failure("ARG");
        }
        const dx = parseInteger(has(args, "dx") ? args.dx : "0", -10000, 10000);
        const dy = parseInteger(has(args, "dy") ? args.dy : "0", -10000, 10000);
        if (dx === null || dy === null) {
          return failure("ARG");
        }
        shape.x += dx;
        shape.y += dy;
      } else if (op === "scale") {
        const factor = parseInteger(args.factor, 10, 400);
        if (factor === null) {
          return failure("ARG");
        }
        shape.scale = factor;
      } else if (op === "rotate") {
        const angle = parseInteger(args.angle, -3600, 3600);
        if (angle === null) {
          return failure("ARG");
        }
        shape.rot = ((shape.rot + angle) % 360 + 360) % 360;
      } else if (op === "skew") {
        const skew = parseInteger(args.sx, -80, 80);
        if (skew === null) {
          return failure("ARG");
        }
        shape.skew = skew;
      } else {
        const amount = parseInteger(args.amount, 0, 50);
        if (amount === null) {
          return failure("ARG");
        }
        shape.distort = amount;
      }
      shape.transforms += 1;
      const version = journal.commit(registry);
      return ["OK TRANSFORM id=" + shape.ident + " op=" + op + " version=" +
        version + " area=" + shapeArea(shape)];
    },

    remove(args) {
      const badKey = requireKeys(args, ["id"], ["id"]);
      if (badKey !== null) {
        return failure(badKey);
      }
      const shape = registry.remove(args.id);
      if (shape === null) {
        return failure("NOT_FOUND");
      }
      const version = journal.commit(registry);
      return ["OK REMOVE id=" + shape.ident + " version=" + version];
    },

    rollback(args) {
      const badKey = requireKeys(args, ["version"], ["version"]);
      if (badKey !== null) {
        return failure(badKey);
      }
      const target = parseInteger(args.version, 0, journal.currentVersion());
      if (target === null || !journal.restore(registry, target)) {
        return failure("VERSION");
      }
      return ["OK ROLLBACK version=" + journal.currentVersion() +
        " shapes=" + registry.count()];
    },
  };
}

module.exports = { createOperations };
