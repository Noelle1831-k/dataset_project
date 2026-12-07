"""Scientific domain constants, entities and integer math primitives."""
from dataclasses import dataclass

MAX_VALUE = 10 ** 12
SCALE = 10 ** 6
BANDS = ("ZERO", "SMALL", "MEDIUM", "LARGE")


@dataclass
class Variable:
    name: str
    value: int


@dataclass
class Calculation:
    calc_id: str
    expr: str
    value: int
    band: str


def band_of(value):
    """Classify a result by magnitude."""
    if value == 0:
        return "ZERO"
    magnitude = abs(value)
    if magnitude <= 100:
        return "SMALL"
    if magnitude <= 10000:
        return "MEDIUM"
    return "LARGE"


def trunc_div(a, b):
    """Integer division truncated toward zero."""
    if b == 0:
        raise ZeroDivisionError
    quotient = abs(a) // abs(b)
    return -quotient if (a < 0) != (b < 0) else quotient


def trunc_mod(a, b):
    """Remainder paired with trunc_div."""
    return a - trunc_div(a, b) * b


def isqrt(n):
    """Exact non-negative floor square root."""
    if n < 0:
        raise ValueError
    low, high = 0, min(n, 2000000)
    while low <= high:
        mid = (low + high) // 2
        if mid * mid <= n:
            low = mid + 1
        else:
            high = mid - 1
    return high


def pow_int(base, exponent):
    """Bounded non-negative integer exponentiation."""
    if exponent < 0 or exponent > 12:
        raise ValueError
    result = 1
    for _ in range(exponent):
        result *= base
        if abs(result) > MAX_VALUE:
            raise OverflowError
    return result


def log10_floor(n):
    """Integer floor of the base-10 logarithm."""
    if n <= 0:
        raise ValueError
    count = 0
    while n >= 10:
        n //= 10
        count += 1
    return count


def exp2(n):
    """Bounded 2 to the n."""
    if n < 0 or n > 30:
        raise ValueError
    return 1 << n


def sin_series(degrees):
    """Scaled sine series for an angle in [0, 90] degrees."""
    x = degrees * 17453
    x2 = (x * x) // SCALE
    term = x
    total = x
    sign = -1
    for k in range(1, 7):
        magnitude = (abs(term) * x2) // SCALE
        term = magnitude // ((2 * k) * (2 * k + 1))
        total += sign * term
        sign = -sign
    return total


def sin_deg(degrees):
    """Deterministic sine in millionths after degree normalization."""
    angle = degrees % 360
    if angle < 0:
        angle += 360
    if angle <= 90:
        value, negative = sin_series(angle), False
    elif angle <= 180:
        value, negative = sin_series(180 - angle), False
    elif angle <= 270:
        value, negative = sin_series(angle - 180), True
    else:
        value, negative = sin_series(360 - angle), True
    return -value if negative else value


def cos_deg(degrees):
    """Cosine through the sine phase shift."""
    return sin_deg(degrees + 90)
