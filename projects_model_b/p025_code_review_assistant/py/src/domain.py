from dataclasses import dataclass
from lexer import LANGS, RULE_RE, parse_int, validate_id

SEVERITIES = ("LOW", "MEDIUM", "HIGH", "CRITICAL")
WEIGHTS = {"LOW": 10, "MEDIUM": 25, "HIGH": 50, "CRITICAL": 90}
SEVERITY_RANK = {"LOW": 1, "MEDIUM": 2, "HIGH": 3, "CRITICAL": 4}


@dataclass(slots=True)
class FileRecord:
    file_id: str
    lang: str
    loc: int


@dataclass(slots=True)
class IssueRecord:
    issue_id: str
    file_id: str
    rule: str
    severity: str
    line: int

    @property
    def weight(self):
        return WEIGHTS[self.severity]


def build_file(file_id, lang, loc_text):
    fid = validate_id(file_id)
    if lang not in LANGS:
        raise ValueError("ARG")
    return FileRecord(fid, lang, parse_int(loc_text, 1, 1000000))


def build_issue(issue_id, file_id, rule, severity, line_text, file_loc):
    iid = validate_id(issue_id)
    fid = validate_id(file_id)
    if not RULE_RE.match(rule or ""):
        raise ValueError("ARG")
    if severity not in SEVERITIES:
        raise ValueError("ARG")
    line = parse_int(line_text, 1, 1000000)
    if line > file_loc:
        raise ValueError("RANGE")
    return IssueRecord(iid, fid, rule, severity, line)


def change_severity(value):
    if value not in SEVERITIES:
        raise ValueError("ARG")
    return value


def change_line(value, file_loc):
    line = parse_int(value, 1, file_loc)
    return line
