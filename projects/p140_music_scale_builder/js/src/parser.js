const MAX_ID_LEN = 16;
const INT_LIMIT = 1000000;
const INT_CHARS = 12;

function tokenize(line) {
  const tokens = [];
  let current = "";
  for (let index = 0; index < line.length; index += 1) {
    const ch = line[index];
    if (ch.charCodeAt(0) <= 32) {
      if (current) {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current) {
    tokens.push(current);
  }
  return tokens;
}

function parseInteger(token) {
  if (!token || token.length > INT_CHARS) {
    return null;
  }
  let sign = 1;
  let start = 0;
  if (token[0] === "+" || token[0] === "-") {
    if (token[0] === "-") {
      sign = -1;
    }
    start = 1;
  }
  if (start >= token.length) {
    return null;
  }
  let value = 0;
  for (let index = start; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > INT_LIMIT + 1) {
      return null;
    }
  }
  return sign * value;
}

function validId(token) {
  if (!token || token.length > MAX_ID_LEN) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code >= 97 && code <= 122) {
      continue;
    }
    if (code >= 48 && code <= 57) {
      continue;
    }
    if (code === 95) {
      continue;
    }
    return false;
  }
  return true;
}

function failure(req) {
  return "ERR " + (req.error || "SYNTAX");
}

class Request {
  constructor(tokens) {
    this.tokens = tokens;
    this.error = null;
  }

  arity(expected) {
    if (this.tokens.length !== expected) {
      this.error = "SYNTAX";
      return false;
    }
    return true;
  }

  ident(index) {
    if (!validId(this.tokens[index])) {
      this.error = "SYNTAX";
      return null;
    }
    return this.tokens[index];
  }

  integer(index) {
    const value = parseInteger(this.tokens[index]);
    if (value === null) {
      this.error = "SYNTAX";
      return null;
    }
    return value;
  }

  ranged(index, low, high) {
    const value = this.integer(index);
    if (value === null) {
      return null;
    }
    if (value < low || value > high) {
      this.error = "DOMAIN";
      return null;
    }
    return value;
  }
}

module.exports = { tokenize, parseInteger, validId, failure, Request, MAX_ID_LEN };
