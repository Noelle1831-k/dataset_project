const LIMIT = 1000000000;
const MAX_NAME = 31;
const MAX_VARS = 256;

class CalcError extends Error {
    constructor(code) {
        super(code);
        this.code = code;
    }
}

function checked(value) {
    if (value > LIMIT || value < -LIMIT) {
        throw new CalcError("OVERFLOW");
    }
    return value;
}

function truncDiv(a, b) {
    if (b === 0) {
        throw new CalcError("DIV_ZERO");
    }
    const q = Math.floor(Math.abs(a) / Math.abs(b));
    return ((a < 0) !== (b < 0)) ? -q : q;
}

function truncMod(a, b) {
    if (b === 0) {
        throw new CalcError("DIV_ZERO");
    }
    const r = Math.abs(a) % Math.abs(b);
    return a < 0 ? -r : r;
}

function safeAdd(a, b) {
    return checked(a + b);
}

function safeSub(a, b) {
    return checked(a - b);
}

function safeMul(a, b) {
    if (a === 0 || b === 0) {
        return 0;
    }
    if (Math.abs(a) > Math.floor(LIMIT / Math.abs(b))) {
        throw new CalcError("OVERFLOW");
    }
    return a * b;
}

function safePow(base, exponent) {
    if (exponent < 0) {
        throw new CalcError("DOMAIN");
    }
    if (exponent === 0) {
        return 1;
    }
    if (Math.abs(base) > 1 && exponent > 30) {
        throw new CalcError("OVERFLOW");
    }
    let result = 1;
    for (let i = 0; i < exponent; i += 1) {
        result = safeMul(result, base);
    }
    return result;
}

function sinMilli(degrees) {
    let angle = degrees % 360;
    if (angle < 0) {
        angle += 360;
    }
    let sign = 1;
    if (angle > 180) {
        angle -= 180;
        sign = -1;
    }
    const product = angle * (180 - angle);
    return sign * Math.floor((4000 * product) / (40500 - product));
}

function cosMilli(degrees) {
    return sinMilli(degrees + 90);
}

function tanMilli(degrees) {
    const sine = sinMilli(degrees);
    const cosine = cosMilli(degrees);
    if (cosine === 0) {
        throw new CalcError("DOMAIN");
    }
    return truncDiv(sine * 1000, cosine);
}

function log2Milli(value) {
    if (value < 1) {
        throw new CalcError("DOMAIN");
    }
    let result = 0;
    while (value > 1) {
        value = Math.floor(value / 2);
        result += 1;
    }
    return result;
}

function expMilli(value) {
    if (value < 0 || value > 20) {
        throw new CalcError("DOMAIN");
    }
    let result = 1000;
    for (let i = 0; i < value; i += 1) {
        result = Math.floor((result * 2718) / 1000);
    }
    return result;
}

class ExprParser {
    constructor(text, variables) {
        this.text = text;
        this.pos = 0;
        this.variables = variables;
    }

    skip() {
        while (this.pos < this.text.length && /\s/.test(this.text[this.pos])) {
            this.pos += 1;
        }
    }

    peek() {
        this.skip();
        return this.pos < this.text.length ? this.text[this.pos] : "";
    }

    parse() {
        const value = this.parseExpr();
        this.skip();
        if (this.pos !== this.text.length) {
            throw new CalcError("BAD_EXPR");
        }
        return value;
    }

    parseExpr() {
        let value = this.parseTerm();
        while (true) {
            const ch = this.peek();
            if (ch === "+") {
                this.pos += 1;
                value = safeAdd(value, this.parseTerm());
            } else if (ch === "-") {
                this.pos += 1;
                value = safeSub(value, this.parseTerm());
            } else {
                return value;
            }
        }
    }

    parseTerm() {
        let value = this.parseUnary();
        while (true) {
            const ch = this.peek();
            if (ch === "*") {
                this.pos += 1;
                value = safeMul(value, this.parseUnary());
            } else if (ch === "/") {
                this.pos += 1;
                value = truncDiv(value, this.parseUnary());
            } else if (ch === "%") {
                this.pos += 1;
                value = truncMod(value, this.parseUnary());
            } else {
                return value;
            }
        }
    }

    parseUnary() {
        const ch = this.peek();
        if (ch === "-") {
            this.pos += 1;
            return checked(-this.parseUnary());
        }
        if (ch === "+") {
            this.pos += 1;
            return this.parseUnary();
        }
        return this.parsePower();
    }

    parsePower() {
        const base = this.parsePrimary();
        if (this.peek() === "^") {
            this.pos += 1;
            return safePow(base, this.parseUnary());
        }
        return base;
    }

    parsePrimary() {
        const ch = this.peek();
        if (ch === "(") {
            this.pos += 1;
            const value = this.parseExpr();
            if (this.peek() !== ")") {
                throw new CalcError("BAD_EXPR");
            }
            this.pos += 1;
            return value;
        }
        if (/[0-9]/.test(ch)) {
            const start = this.pos;
            while (this.pos < this.text.length && /[0-9]/.test(this.text[this.pos])) {
                this.pos += 1;
            }
            const value = parseInt(this.text.slice(start, this.pos), 10);
            if (value > LIMIT) {
                throw new CalcError("OVERFLOW");
            }
            return value;
        }
        if (/[A-Za-z_]/.test(ch)) {
            const start = this.pos;
            while (this.pos < this.text.length && /[A-Za-z0-9_]/.test(this.text[this.pos])) {
                this.pos += 1;
            }
            const name = this.text.slice(start, this.pos);
            if (this.peek() === "(") {
                return this.parseCall(name);
            }
            if (!this.variables.has(name)) {
                throw new CalcError("UNKNOWN");
            }
            return this.variables.get(name);
        }
        throw new CalcError("BAD_EXPR");
    }

    parseCall(name) {
        this.pos += 1;
        const argument = this.parseExpr();
        if (this.peek() !== ")") {
            throw new CalcError("BAD_EXPR");
        }
        this.pos += 1;
        const func = name.toUpperCase();
        if (func === "ABS") {
            return Math.abs(argument);
        }
        if (func === "SQRT") {
            if (argument < 0) {
                throw new CalcError("DOMAIN");
            }
            let low = 0;
            let high = 31623;
            while (low <= high) {
                const mid = Math.floor((low + high) / 2);
                if (mid * mid <= argument) {
                    low = mid + 1;
                } else {
                    high = mid - 1;
                }
            }
            return high;
        }
        if (func === "SIN") {
            return sinMilli(argument);
        }
        if (func === "COS") {
            return cosMilli(argument);
        }
        if (func === "TAN") {
            return tanMilli(argument);
        }
        if (func === "LOG") {
            return log2Milli(argument);
        }
        if (func === "EXP") {
            return expMilli(argument);
        }
        throw new CalcError("BAD_EXPR");
    }
}

function evaluateExpression(text, variables) {
    try {
        return { value: new ExprParser(text, variables).parse(), err: null };
    } catch (error) {
        return { value: null, err: error.code || "BAD_EXPR" };
    }
}

function splitCommand(line) {
    const text = line.trim();
    if (!text) {
        return { command: "", rest: "" };
    }
    let index = 0;
    while (index < text.length && !/\s/.test(text[index])) {
        index += 1;
    }
    return {
        command: text.slice(0, index).toUpperCase(),
        rest: text.slice(index).trimStart(),
    };
}

function splitFirst(text) {
    const trimmed = text.trim();
    if (!trimmed) {
        return { token: "", rest: "" };
    }
    let index = 0;
    while (index < trimmed.length && !/\s/.test(trimmed[index])) {
        index += 1;
    }
    return { token: trimmed.slice(0, index), rest: trimmed.slice(index).trimStart() };
}

function validName(name) {
    if (!name || name.length > MAX_NAME) {
        return false;
    }
    return /^[A-Za-z_][A-Za-z0-9_]*$/.test(name);
}

function parseCount(text) {
    const split = splitFirst(text);
    if (split.rest || !/^[0-9]+$/.test(split.token)) {
        return -1;
    }
    const value = parseInt(split.token, 10);
    if (value < 1 || value > MAX_VARS) {
        return -1;
    }
    return value;
}

module.exports = {
    LIMIT,
    MAX_NAME,
    MAX_VARS,
    CalcError,
    checked,
    truncDiv,
    truncMod,
    safeAdd,
    safeSub,
    safeMul,
    safePow,
    sinMilli,
    cosMilli,
    tanMilli,
    log2Milli,
    expMilli,
    evaluateExpression,
    splitCommand,
    splitFirst,
    validName,
    parseCount,
};
