from dataclasses import dataclass

UNIT = "unit"
INTEGRATION = "integration"
EDGE = "edge"
STRESS = "stress"
KIND_SET = {UNIT, INTEGRATION, EDGE, STRESS}


class DomainError(Exception):
    """An invariant or argument violation in the domain layer."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Suite:
    sid: str
    kind: str
    cases: int
    coverage: int

    def clone(self):
        return Suite(self.sid, self.kind, self.cases, self.coverage)


def build_suite(sid, kind, cases, coverage):
    if kind not in KIND_SET:
        raise DomainError("ARG")
    if not 1 <= cases <= 100000:
        raise DomainError("ARG")
    if not 0 <= coverage <= 10000:
        raise DomainError("ARG")
    return Suite(sid, kind, cases, coverage)


def update_suite(suite, cases=None, coverage=None):
    if cases is not None and not 1 <= cases <= 100000:
        raise DomainError("ARG")
    if coverage is not None and not 0 <= coverage <= 10000:
        raise DomainError("ARG")
    if cases is not None:
        suite.cases = cases
    if coverage is not None:
        suite.coverage = coverage
    return suite


def clone_rows(rows):
    return [row.clone() for row in rows]
