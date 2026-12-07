LIMIT = 1000000000
MAX_NAME = 31
MAX_VARS = 256
MAX_EXPR = 512


class CalcError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def checked(value):
    if value > LIMIT or value < -LIMIT:
        raise CalcError("OVERFLOW")
    return value


def trunc_div(a, b):
    if b == 0:
        raise CalcError("DIV_ZERO")
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q


def trunc_mod(a, b):
    if b == 0:
        raise CalcError("DIV_ZERO")
    r = abs(a) % abs(b)
    return -r if a < 0 else r


def safe_add(a, b):
    return checked(a + b)


def safe_sub(a, b):
    return checked(a - b)


def safe_mul(a, b):
    if a == 0 or b == 0:
        return 0
    if abs(a) > LIMIT // abs(b):
        raise CalcError("OVERFLOW")
    return a * b


def safe_pow(base, exponent):
    if exponent < 0:
        raise CalcError("DOMAIN")
    if exponent == 0:
        return 1
    if abs(base) > 1 and exponent > 30:
        raise CalcError("OVERFLOW")
    result = 1
    for _ in range(exponent):
        result = safe_mul(result, base)
    return result


def sin_milli(degrees):
    angle = degrees % 360
    if angle < 0:
        angle += 360
    sign = 1
    if angle > 180:
        angle -= 180
        sign = -1
    product = angle * (180 - angle)
    return sign * ((4000 * product) // (40500 - product))


def cos_milli(degrees):
    return sin_milli(degrees + 90)


def tan_milli(degrees):
    sine = sin_milli(degrees)
    cosine = cos_milli(degrees)
    if cosine == 0:
        raise CalcError("DOMAIN")
    return trunc_div(sine * 1000, cosine)


def log2_milli(value):
    if value < 1:
        raise CalcError("DOMAIN")
    result = 0
    while value > 1:
        value //= 2
        result += 1
    return result


def exp_milli(value):
    if value < 0 or value > 20:
        raise CalcError("DOMAIN")
    result = 1000
    for _ in range(value):
        result = result * 2718 // 1000
    return result


class ExprParser:
    def __init__(self, text, variables):
        self.text = text
        self.pos = 0
        self.variables = variables

    def skip(self):
        while self.pos < len(self.text) and self.text[self.pos].isspace():
            self.pos += 1

    def peek(self):
        self.skip()
        return self.text[self.pos] if self.pos < len(self.text) else ""

    def parse(self):
        value = self.parse_expr()
        self.skip()
        if self.pos != len(self.text):
            raise CalcError("BAD_EXPR")
        return value

    def parse_expr(self):
        value = self.parse_term()
        while True:
            ch = self.peek()
            if ch == "+":
                self.pos += 1
                value = safe_add(value, self.parse_term())
            elif ch == "-":
                self.pos += 1
                value = safe_sub(value, self.parse_term())
            else:
                return value

    def parse_term(self):
        value = self.parse_unary()
        while True:
            ch = self.peek()
            if ch == "*":
                self.pos += 1
                value = safe_mul(value, self.parse_unary())
            elif ch == "/":
                self.pos += 1
                value = trunc_div(value, self.parse_unary())
            elif ch == "%":
                self.pos += 1
                value = trunc_mod(value, self.parse_unary())
            else:
                return value

    def parse_unary(self):
        ch = self.peek()
        if ch == "-":
            self.pos += 1
            return checked(-self.parse_unary())
        if ch == "+":
            self.pos += 1
            return self.parse_unary()
        return self.parse_power()

    def parse_power(self):
        base = self.parse_primary()
        if self.peek() == "^":
            self.pos += 1
            return safe_pow(base, self.parse_unary())
        return base

    def parse_primary(self):
        ch = self.peek()
        if ch == "(":
            self.pos += 1
            value = self.parse_expr()
            if self.peek() != ")":
                raise CalcError("BAD_EXPR")
            self.pos += 1
            return value
        if ch.isdigit():
            start = self.pos
            while self.pos < len(self.text) and self.text[self.pos].isdigit():
                self.pos += 1
            value = int(self.text[start:self.pos])
            if value > LIMIT:
                raise CalcError("OVERFLOW")
            return value
        if ch.isalpha() or ch == "_":
            start = self.pos
            while self.pos < len(self.text) and (self.text[self.pos].isalnum() or self.text[self.pos] == "_"):
                self.pos += 1
            name = self.text[start:self.pos]
            if self.peek() == "(":
                return self.parse_call(name)
            if name not in self.variables:
                raise CalcError("UNKNOWN")
            return self.variables[name]
        raise CalcError("BAD_EXPR")

    def parse_call(self, name):
        self.pos += 1
        argument = self.parse_expr()
        if self.peek() != ")":
            raise CalcError("BAD_EXPR")
        self.pos += 1
        func = name.upper()
        if func == "ABS":
            return abs(argument)
        if func == "SQRT":
            if argument < 0:
                raise CalcError("DOMAIN")
            low, high = 0, 31623
            while low <= high:
                mid = (low + high) // 2
                if mid * mid <= argument:
                    low = mid + 1
                else:
                    high = mid - 1
            return high
        if func == "SIN":
            return sin_milli(argument)
        if func == "COS":
            return cos_milli(argument)
        if func == "TAN":
            return tan_milli(argument)
        if func == "LOG":
            return log2_milli(argument)
        if func == "EXP":
            return exp_milli(argument)
        raise CalcError("BAD_EXPR")


def evaluate_expression(text, variables):
    try:
        return ExprParser(text, variables).parse(), None
    except CalcError as error:
        return None, error.code


def split_command(line):
    text = line.strip()
    if not text:
        return "", ""
    index = 0
    while index < len(text) and not text[index].isspace():
        index += 1
    command = text[:index].upper()
    rest = text[index:].lstrip()
    return command, rest


def split_first(text):
    text = text.strip()
    if not text:
        return "", ""
    index = 0
    while index < len(text) and not text[index].isspace():
        index += 1
    return text[:index], text[index:].lstrip()


def valid_name(name):
    if not name or len(name) > MAX_NAME:
        return False
    if not (name[0].isalpha() or name[0] == "_"):
        return False
    for ch in name[1:]:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def parse_count(text):
    token, rest = split_first(text)
    if rest or not token.isdigit():
        return -1
    value = int(token)
    if value < 1 or value > MAX_VARS:
        return -1
    return value
