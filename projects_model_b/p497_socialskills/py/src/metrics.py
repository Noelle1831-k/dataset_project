"""Integer statistical rollups and canonical report formatting."""
from lexer import SKILLS


def mean_bp(member):
    """Express mean score as an exact scaled integer (points x 10000)."""
    return member.total() * 2500


def median_score(member):
    """Take the lower-middle pair sum for the fixed four-score vector."""
    ordered = sorted(member.skills)
    return (ordered[1] + ordered[2]) // 2


def extremes(member):
    """Resolve strongest and weakest with stable skill-order ties."""
    strongest = 0
    weakest = 0
    for index in range(1, len(SKILLS)):
        if member.skills[index] > member.skills[strongest]:
            strongest = index
        if member.skills[index] < member.skills[weakest]:
            weakest = index
    return SKILLS[strongest], SKILLS[weakest]


def report_lines(member):
    """Build every line for one member without floating-point arithmetic."""
    strong, weak = extremes(member)
    summary = (
        f"REPORT id={member.member_id} name={member.name} track={member.track} "
        f"sessions={member.sessions} total={member.total()} mean_bp={mean_bp(member)} "
        f"median={median_score(member)} strongest={strong} weakest={weak}"
    )
    lines = [summary]
    for index, skill in enumerate(SKILLS):
        lines.append(
            f"SKILL name={skill} score={member.skills[index]} "
            f"goal={member.goals[index]} achieved={1 if member.achieved(index) else 0}"
        )
    return lines


def summary_line(repository):
    """Provide a compact community rollup for diagnostics."""
    sessions, points = repository.totals()
    return f"SUMMARY members={repository.size()} sessions={sessions} points={points}"
