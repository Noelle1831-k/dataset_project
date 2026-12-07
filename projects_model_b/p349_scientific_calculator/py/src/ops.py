"""Expression parsing, evaluation and scientific policy rules."""
from domain import (MAX_VALUE, Calculation, band_of, cos_deg, exp2, isqrt,
                    log10_floor, pow_int, sin_deg, trunc_div, trunc_mod)
from lexer import LexError, normalized, parse_int, tokenize


class EvalError(Exception):
    """Evaluation failure carrying a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class ExpressionParser:
    """Recursive-descent integer expression evaluator."""

    def __init__(self, tokens, registry):
        self.tokens = tokens
        self.registry = registry
        self.position = 0

    def peek(self):
        return self.tokens[self.position]

    def take(self):
        token = self.tokens[self.position]
        self.position += 1
        return token

    def accept(self, text):
        if self.peek().text == text and self.peek().kind in ("OP", "LP", "RP"):
            self.position += 1
            return True
        return False

    def parse(self):
        value = self.parse_add()
        if self.peek().kind != "EOF":
            raise EvalError("SYNTAX")
        return value

    def parse_add(self):
        value = self.parse_mul()
        while self.peek().text in ("+", "-") and self.peek().kind == "OP":
            op = self.take().text
            right = self.parse_mul()
            value = self.checked(value + right) if op == "+" else self.checked(value - right)
        return value

    def parse_mul(self):
        value = self.parse_unary()
        while self.peek().text in ("*", "/", "%") and self.peek().kind == "OP":
            op = self.take().text
            right = self.parse_unary()
            if op == "*":
                if value != 0 and right != 0 and abs(value) > MAX_VALUE // abs(right):
                    raise EvalError("RANGE")
                value = self.checked(value * right)
            elif op == "/":
                if right == 0:
                    raise EvalError("MATH")
                value = self.checked(trunc_div(value, right))
            else:
                if right == 0:
                    raise EvalError("MATH")
                value = self.checked(trunc_mod(value, right))
        return value

    def parse_unary(self):
        if self.peek().text in ("+", "-") and self.peek().kind == "OP":
            op = self.take().text
            value = self.parse_unary()
            return value if op == "+" else self.checked(-value)
        return self.parse_power()

    def parse_power(self):
        base = self.parse_primary()
        if self.peek().text == "^" and self.peek().kind == "OP":
            self.take()
            exponent = self.parse_unary()
            try:
                return self.checked(pow_int(base, exponent))
            except ValueError:
                raise EvalError("RANGE")
            except OverflowError:
                raise EvalError("RANGE")
        return base

    def parse_primary(self):
        token = self.peek()
        if token.kind == "NUM":
            self.take()
            try:
                return self.checked(parse_int(token.text))
            except LexError:
                raise EvalError("SYNTAX")
        if token.kind == "IDENT":
            self.take()
            name = token.text
            if self.peek().kind == "LP":
                return self.parse_function(name.lower())
            variable = self.registry.get_variable(name)
            if variable is None:
                raise EvalError("NOT_FOUND")
            return variable.value
        if token.kind == "LP":
            self.take()
            value = self.parse_add()
            if not self.accept(")"):
                raise EvalError("SYNTAX")
            return value
        raise EvalError("SYNTAX")

    def parse_function(self, name):
        self.take()
        args = []
        if self.peek().kind != "RP":
            args.append(self.parse_add())
            while self.peek().kind == "COMMA":
                self.take()
                args.append(self.parse_add())
        if not self.accept(")"):
            raise EvalError("SYNTAX")
        return self.apply_function(name, args)

    def apply_function(self, name, args):
        count = len(args)
        if name in ("abs", "sqrt", "sin", "cos", "log", "exp"):
            if count != 1:
                raise EvalError("ARG")
            arg = args[0]
            if name == "abs":
                return self.checked(abs(arg))
            if name == "sqrt":
                if arg < 0:
                    raise EvalError("MATH")
                return isqrt(arg)
            if name == "sin":
                return sin_deg(arg)
            if name == "cos":
                return cos_deg(arg)
            if name == "log":
                if arg <= 0:
                    raise EvalError("MATH")
                return log10_floor(arg)
            if arg < 0 or arg > 30:
                raise EvalError("RANGE")
            return exp2(arg)
        if name in ("min", "max", "pow"):
            if count != 2:
                raise EvalError("ARG")
            if name == "min":
                return min(args)
            if name == "max":
                return max(args)
            try:
                return self.checked(pow_int(args[0], args[1]))
            except (ValueError, OverflowError):
                raise EvalError("RANGE")
        raise EvalError("NOT_FOUND")

    def checked(self, value):
        if abs(value) > MAX_VALUE:
            raise EvalError("RANGE")
        return value


def evaluate(registry, expression):
    """Evaluate expression text, returning canonical text and value."""
    try:
        tokens = tokenize(expression)
    except LexError:
        raise EvalError("SYNTAX")
    if len(tokens) <= 1:
        raise EvalError("SYNTAX")
    value = ExpressionParser(tokens, registry).parse()
    return normalized(tokens), value


def build_calculation(calc_id, expr, value):
    """Create a validated calculation entity."""
    return Calculation(calc_id, expr, value, band_of(value))
