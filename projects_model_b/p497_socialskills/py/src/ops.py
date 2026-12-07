"""Stateful operation handlers and protocol-level policy rules."""
from lexer import command_of, expect_count, parse_int
from domain import build_member, canonical_skill, goal_allowed, practice_allowed, skill_index
from registry import Repository
from journal import JournalLog
from search import format_filter, format_leaderboard
from metrics import report_lines


class OperationEngine:
    """Dispatch validated commands against shared repository state."""

    def __init__(self):
        self.repository = Repository()
        self.journal = JournalLog()

    def execute(self, parts):
        """Return output lines and a stop flag for the CLI loop."""
        command = command_of(parts)
        if command in ("EXIT", "QUIT"):
            return [], True
        handlers = {
            "REGISTER": self.register,
            "PRACTICE": self.practice,
            "GOAL": self.goal,
            "REPORT": self.report,
            "FILTER": self.filter_members,
            "LEADERBOARD": self.leaderboard,
            "ROLLBACK": self.rollback,
        }
        if command not in handlers:
            return ["ERR CMD"], False
        return handlers[command](parts), False

    def register(self, parts):
        """Create a learner, journaling only after every check passes."""
        if not expect_count(parts, 4):
            return ["ERR ARG"]
        member = build_member(parts[1], parts[2], parts[3])
        if member is None:
            return ["ERR DOMAIN"]
        if self.repository.get(member.member_id) is not None:
            return ["ERR EXISTS"]
        self.journal.record(self.repository)
        self.repository.add(member)
        return [f"OK REGISTER id={member.member_id}"]

    def practice(self, parts):
        """Accumulate points and one completed session atomically."""
        if not expect_count(parts, 4):
            return ["ERR ARG"]
        skill = canonical_skill(parts[2])
        if skill is None:
            return ["ERR DOMAIN"]
        points = parse_int(parts[3], 0, 100)
        if points is None:
            return ["ERR ARG"]
        member = self.repository.get(parts[1])
        if member is None:
            return ["ERR NOT_FOUND"]
        index = skill_index(skill)
        if not practice_allowed(member, index, points):
            return ["ERR LIMIT"]
        self.journal.record(self.repository)
        member.skills[index] += points
        member.sessions += 1
        return [f"OK PRACTICE id={member.member_id} skill={skill} score={member.skills[index]} total={member.total()}"]

    def goal(self, parts):
        """Set or clear a fixed integer target for one skill."""
        if not expect_count(parts, 4):
            return ["ERR ARG"]
        skill = canonical_skill(parts[2])
        target = parse_int(parts[3], 0, 1000)
        if skill is None or target is None:
            return ["ERR DOMAIN"]
        member = self.repository.get(parts[1])
        if member is None:
            return ["ERR NOT_FOUND"]
        if not goal_allowed(target):
            return ["ERR RANGE"]
        self.journal.record(self.repository)
        member.goals[skill_index(skill)] = target
        return [f"OK GOAL id={member.member_id} skill={skill} target={target}"]

    def report(self, parts):
        """Render a member's scores, distribution, and goals."""
        if not expect_count(parts, 2):
            return ["ERR ARG"]
        member = self.repository.get(parts[1])
        return report_lines(member) if member is not None else ["ERR NOT_FOUND"]

    def filter_members(self, parts):
        """Filter a skill through inclusive bounds and stable ranking."""
        if not expect_count(parts, 4):
            return ["ERR ARG"]
        skill = canonical_skill(parts[1])
        low = parse_int(parts[2], 0, 1000)
        high = parse_int(parts[3], 0, 1000)
        if skill is None or low is None or high is None:
            return ["ERR DOMAIN"]
        if low > high:
            return ["ERR RANGE"]
        return format_filter(skill, self.repository.all(), low, high)

    def leaderboard(self, parts):
        """Rank at most K learners by a selected competency."""
        if not expect_count(parts, 3):
            return ["ERR ARG"]
        skill = canonical_skill(parts[1])
        limit = parse_int(parts[2], 1, 100)
        if skill is None or limit is None:
            return ["ERR DOMAIN"]
        return format_leaderboard(skill, self.repository.all(), limit)

    def rollback(self, parts):
        """Undo a validated number of recent mutations."""
        if not expect_count(parts, 2):
            return ["ERR ARG"]
        count = parse_int(parts[1], 0, 1000)
        if count is None:
            return ["ERR ARG"]
        applied, depth = self.journal.rollback(self.repository, count)
        return [f"OK ROLLBACK applied={applied} depth={depth}"]
