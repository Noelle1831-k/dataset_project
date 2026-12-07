// Recursive-descent expression evaluation and calculation policies.
const { MAX_VALUE, buildCalculation, cosDeg, exp2, isqrt, log10Floor,
  powInt, sinDeg, truncDiv, truncMod } = require("./domain");
const { LexError, normalized, parseIntStrict, tokenize } = require("./lexer");

class EvalError extends Error {
  constructor(code) {
    super(code);
    this.name = "EvalError";
    this.code = code;
  }
}

function createParser(tokens, registry) {
  let position = 0;

  function peek() { return tokens[position]; }
  function take() { return tokens[position++]; }
  function accept(text) {
    const token = peek();
    if (token.text === text && ["OP", "LP", "RP"].includes(token.kind)) {
      position += 1;
      return true;
    }
    return false;
  }
  function checked(value) {
    if (Math.abs(value) > MAX_VALUE) throw new EvalError("RANGE");
    return value;
  }
  function applyFunction(name, args) {
    const count = args.length;
    if (["abs", "sqrt", "sin", "cos", "log", "exp"].includes(name)) {
      if (count !== 1) throw new EvalError("ARG");
      const arg = args[0];
      if (name === "abs") return checked(Math.abs(arg));
      if (name === "sqrt") {
        if (arg < 0) throw new EvalError("MATH");
        return isqrt(arg);
      }
      if (name === "sin") return sinDeg(arg);
      if (name === "cos") return cosDeg(arg);
      if (name === "log") {
        if (arg <= 0) throw new EvalError("MATH");
        return log10Floor(arg);
      }
      if (arg < 0 || arg > 30) throw new EvalError("RANGE");
      return exp2(arg);
    }
    if (["min", "max", "pow"].includes(name)) {
      if (count !== 2) throw new EvalError("ARG");
      if (name === "min") return Math.min(args[0], args[1]);
      if (name === "max") return Math.max(args[0], args[1]);
      try {
        return checked(powInt(args[0], args[1]));
      } catch (error) {
        throw new EvalError("RANGE");
      }
    }
    throw new EvalError("NOT_FOUND");
  }
  function parsePrimary() {
    const token = peek();
    if (token.kind === "NUM") {
      take();
      try { return checked(parseIntStrict(token.text)); }
      catch (error) { throw new EvalError("SYNTAX"); }
    }
    if (token.kind === "IDENT") {
      take();
      if (peek().kind === "LP") return parseFunction(token.text.toLowerCase());
      const variable = registry.getVariable(token.text);
      if (variable === undefined) throw new EvalError("NOT_FOUND");
      return variable.value;
    }
    if (token.kind === "LP") {
      take();
      const value = parseAdd();
      if (!accept(")")) throw new EvalError("SYNTAX");
      return value;
    }
    throw new EvalError("SYNTAX");
  }
  function parseFunction(name) {
    take();
    const args = [];
    if (peek().kind !== "RP") {
      args.push(parseAdd());
      while (peek().kind === "COMMA") {
        take();
        args.push(parseAdd());
      }
    }
    if (!accept(")")) throw new EvalError("SYNTAX");
    return applyFunction(name, args);
  }
  function parsePower() {
    const base = parsePrimary();
    if (peek().text === "^" && peek().kind === "OP") {
      take();
      const exponent = parseUnary();
      try { return checked(powInt(base, exponent)); }
      catch (error) { throw new EvalError("RANGE"); }
    }
    return base;
  }
  function parseUnary() {
    if (["+", "-"].includes(peek().text) && peek().kind === "OP") {
      const op = take().text;
      const value = parseUnary();
      return op === "+" ? value : checked(-value);
    }
    return parsePower();
  }
  function parseMul() {
    let value = parseUnary();
    while (["*", "/", "%"].includes(peek().text) && peek().kind === "OP") {
      const op = take().text;
      const right = parseUnary();
      if (op === "*") {
        if (value !== 0 && Math.abs(value) > MAX_VALUE / Math.abs(right)) {
          throw new EvalError("RANGE");
        }
        value = checked(value * right);
      } else if (op === "/") {
        if (right === 0) throw new EvalError("MATH");
        value = checked(truncDiv(value, right));
      } else {
        if (right === 0) throw new EvalError("MATH");
        value = checked(truncMod(value, right));
      }
    }
    return value;
  }
  function parseAdd() {
    let value = parseMul();
    while (["+", "-"].includes(peek().text) && peek().kind === "OP") {
      const op = take().text;
      const right = parseMul();
      value = op === "+" ? checked(value + right) : checked(value - right);
    }
    return value;
  }
  function parse() {
    const value = parseAdd();
    if (peek().kind !== "EOF") throw new EvalError("SYNTAX");
    return value;
  }
  return { parse };
}

function evaluate(registry, expression) {
  let tokens;
  try { tokens = tokenize(expression); }
  catch (error) { throw new EvalError("SYNTAX"); }
  if (tokens.length <= 1) throw new EvalError("SYNTAX");
  const value = createParser(tokens, registry).parse();
  return { expr: normalized(tokens), value };
}

module.exports = { EvalError, evaluate, buildCalculation };
