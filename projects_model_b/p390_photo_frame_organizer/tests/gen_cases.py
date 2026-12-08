"""Deterministic case generator for the Photo Frame Organizer cohort."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def reg(ident: str, theme: str = "walnut", width: int = 320,
        height: int = 240, rating: int = 50, status: str = "active",
        tags: str = "", name: str | None = None) -> str:
    label = name or f"frame{ident}"
    return (f"REGISTER id={ident} name={label} theme={theme} width={width} "
            f"height={height} rating={rating} status={status} tags={tags}")


def add(ident: str, theme: str, width: int, height: int,
        rating: int, status: str = "active", tags: str = "") -> str:
    """Register a generated identifier with a compact metadata recipe."""
    return reg(ident, theme, width, height, rating, status, tags)


def base_cases() -> list[tuple[str, str, str, str]]:
    """Return the eighteen deterministic non-stress case recipes."""
    rows: list[tuple[str, str, str, str]] = []
    rows.append(("01_smoke_basic", "smoke",
                 "\n".join([
                     "REGISTER id=oak1 name=oak theme=rustic width=400 height=300 rating=72 tags=wood,classic",
                     "REGISTER id=gold2 name=gold theme=baroque width=200 height=250 rating=91 tags=gold,ornate",
                     "INSPECT id=oak1",
                     "FILTER theme=rustic sort=rating order=desc",
                     "LEADERBOARD metric=rating top=2",
                     "EXIT",
                 ]), "Two registers, one inspect, filtered result, and rating board."))
    rows.append(("02_smoke_workflow", "smoke",
                 "\n".join([
                     add("a1", "modern", 300, 300, 60, tags="black,thin"),
                     add("b2", "modern", 600, 400, 85, tags="black,wide"),
                     add("c3", "vintage", 250, 200, 40, tags="sepia"),
                     "UPDATE id=b2 rating=70 status=retired",
                     "REMOVE id=c3",
                     "FILTER theme=modern sort=width order=asc",
                     "ROLLBACK version=2",
                     "INSPECT id=b2",
                     "EXIT",
                 ]), "Register-update-remove-filter-rollback smoke sequence."))
    rows.append(("03_func_register_inspect", "functional",
                 "\n".join([
                     add("r100", "minimal", 100, 150, 0),
                     add("r101", "studio", 800, 600, 100, tags="large,matte"),
                     add("r102", "desk", 500, 500, 44, "retired", "small,wood"),
                     "INSPECT id=r100", "INSPECT id=r101", "INSPECT id=r102",
                     "EXIT",
                 ]), "Required fields, defaults, explicit status, and all inspect records."))
    rows.append(("04_func_update_fields", "functional",
                 "\n".join([
                     add("u1", "raw", 300, 300, 20, tags="old,plain"),
                     "UPDATE id=u1 name=polished theme=gallery width=750 height=500 rating=88 tags=shine,new",
                     "INSPECT id=u1",
                     "UPDATE id=u1 status=retired",
                     "FILTER status=retired",
                     "EXIT",
                 ]), "Every mutable field update, then status-filter visibility."))
    rows.append(("05_func_remove_lifecycle", "functional",
                 "\n".join([
                     add("del1", "alpha", 100, 100, 10),
                     add("keep2", "beta", 200, 200, 20),
                     "REMOVE id=del1",
                     "FILTER",
                     "REGISTER id=del1 name=again theme=gamma width=300 height=300 rating=30",
                     "REMOVE id=del1",
                     "REMOVE id=keep2",
                     "FILTER",
                     "EXIT",
                 ]), "Removal, reuse of a freed id, and shrinking catalog state."))
    rows.append(("06_func_filter_ranges", "functional",
                 "\n".join([
                     add("f1", "nature", 120, 180, 25, tags="green"),
                     add("f2", "nature", 300, 300, 55, tags="green,wide"),
                     add("f3", "city", 640, 480, 75, tags="urban"),
                     add("f4", "nature", 900, 700, 95, tags="green,large"),
                     add("f5", "studio", 200, 200, 55),
                     "FILTER min_width=180 max_width=700 min_height=180 max_height=600",
                     "FILTER theme=nature min_rating=50 max_rating=96 tag=green sort=area order=desc limit=2",
                     "EXIT",
                 ]), "Range predicates, tag membership, area sorting, and limit."))
    rows.append(("07_func_sort_ties", "functional",
                 "\n".join([
                     add("t4", "tie", 400, 300, 60),
                     add("t2", "tie", 300, 400, 60),
                     add("t6", "tie", 600, 200, 60),
                     add("t1", "tie", 100, 100, 90),
                     add("t8", "other", 800, 800, 60),
                     "FILTER sort=rating order=desc",
                     "FILTER sort=rating order=asc limit=4",
                     "FILTER sort=width order=desc limit=3",
                     "EXIT",
                 ]), "Primary descending sorts with deterministic ascending-id ties."))
    rows.append(("08_func_leaderboards", "functional",
                 "\n".join([
                     add("L1", "board", 100, 100, 99),
                     add("L2", "board", 500, 400, 80),
                     add("L3", "board", 900, 900, 80),
                     add("L4", "board", 300, 800, 70),
                     "LEADERBOARD metric=rating top=4",
                     "LEADERBOARD metric=area top=3",
                     "LEADERBOARD metric=width top=2",
                     "EXIT",
                 ]), "Three leaderboard metrics, value ties, and top-K truncation."))
    rows.append(("09_func_rollback_chain", "functional",
                 "\n".join([
                     add("v1", "one", 100, 100, 10),
                     add("v2", "two", 200, 200, 20),
                     add("v3", "three", 300, 300, 30),
                     "UPDATE id=v2 rating=99",
                     "REMOVE id=v3",
                     "ROLLBACK version=4",
                     "FILTER",
                     "ROLLBACK version=2",
                     "INSPECT id=v3",
                     "ROLLBACK version=0",
                     "FILTER",
                     "LEADERBOARD top=2",
                     "EXIT",
                 ]), "Snapshots across register/update/remove and chained restoration."))
    rows.append(("10_func_cross_command", "functional",
                 "\n".join([
                     add("x1", "mix", 200, 300, 30, tags="a,b"),
                     add("x2", "mix", 500, 300, 70, tags="b,c"),
                     "UPDATE id=x1 rating=95 tags=b,d",
                     "FILTER tag=b sort=rating order=desc",
                     "LEADERBOARD metric=area top=2",
                     "ROLLBACK version=1",
                     "INSPECT id=x1",
                     "REGISTER id=x3 name=new theme=mix width=100 height=100 rating=5",
                     "FILTER sort=id",
                     "EXIT",
                 ]), "Cross-command state, tag replacement, and post-rollback creation."))
    rows.append(("11_edge_empty", "boundary",
                 "\n".join([
                     "", "   ",
                     "FILTER",
                     "FILTER theme=missing",
                     "LEADERBOARD metric=area top=1",
                     "ROLLBACK version=0",
                     "INSPECT id=none",
                     "EXIT",
                 ]), "Blank lines and empty-catalog queries with zero-valued statistics."))
    rows.append(("12_edge_thresholds", "boundary",
                 "\n".join([
                     add("e1", "edge", 1, 1, 0),
                     add("e2", "edge", 2000, 2000, 100),
                     add("e3", "edge", 1, 2000, 50),
                     add("e4", "edge", 2000, 1, 50),
                     "FILTER min_rating=0 max_rating=0",
                     "FILTER min_rating=50 max_rating=50 sort=width order=asc",
                     "FILTER min_width=1 max_width=1",
                     "FILTER min_area=1 max_area=1",
                     "FILTER min_area=4000000 max_area=4000000",
                     "EXIT",
                 ]), "Exact inclusive boundaries at 0/100, 1/2000, and area extremes."))
    rows.append(("13_edge_zero_neg_extremes", "boundary",
                 "\n".join([
                     add("z1", "zero", 1, 1, 0),
                     "FILTER min_width=0",
                     "FILTER max_rating=101",
                     "REGISTER id=z2 name=bad theme=x width=0 height=10 rating=1",
                     "REGISTER id=z3 name=bad theme=x width=10000 height=10 rating=1",
                     "REGISTER id=z4 name=bad theme=x width=10 height=10 rating=-1",
                     "UPDATE id=z1 rating=100",
                     "FILTER min_rating=100",
                     "EXIT",
                 ]), "Negative, zero, above-range, and recovery from extreme integers."))
    rows.append(("14_edge_single_and_ties", "boundary",
                 "\n".join([
                     add("solo", "single", 10, 10, 50),
                     "LEADERBOARD top=1",
                     "FILTER limit=1",
                     "FILTER limit=0",
                     add("q1", "tie", 10, 10, 50),
                     add("q2", "tie", 10, 10, 50),
                     "LEADERBOARD top=3",
                     "FILTER sort=rating order=desc limit=2",
                     "EXIT",
                 ]), "Single-record catalog, zero limit, and identical leading metrics."))
    rows.append(("15_cf_early_exits", "control_flow",
                 "\n".join([
                     add("cf1", "flow", 100, 100, 10),
                     "",
                     "EXIT",
                     add("hidden", "flow", 100, 100, 99),
                     "FILTER",
                 ]), "Blank-line continue and immediate termination before trailing lines."))
    rows.append(("16_cf_loop_continue_break", "control_flow",
                 "\n".join([
                     "BOGUS",
                     add("cf2", "flow", 10, 10, 1),
                     "UPDATE id=cf2 rating",
                     "UPDATE id=cf2 rating=20",
                     "",
                     "FILTER nope=1",
                     "FILTER min_rating=20",
                     "LEADERBOARD top=0",
                     "LEADERBOARD top=2",
                     "INSPECT id=cf2 extra=yes",
                     "INSPECT id=cf2",
                     "EXIT extra=1",
                     "FILTER theme=flow",
                     "QUIT",
                 ]), "Recoverable errors and alternating guards without breaking the loop."))
    rows.append(("17_err_syntax_args", "error_handling",
                 "\n".join([
                     "REGISTER id=a1 name=x theme=y width=10 height=10 rating=5 extra",
                     "REGISTER id=a1 id=a2 name=x theme=y width=10 height=10 rating=5",
                     "UPDATE id=a1 rating",
                     "NOPE",
                     "INSPECT id=a1 extra=1",
                     "EXIT oops=1",
                     "REGISTER id=a1 name=alpha theme=basic width=10 height=10 rating=5",
                     "UPDATE id=a1 rating=6",
                     "INSPECT id=a1",
                     "EXIT",
                 ]), "Malformed pairs, duplicate keys, unknown verbs, and successful recovery."))
    rows.append(("18_err_domain_recovery", "error_handling",
                 "\n".join([
                     add("d1", "dom", 100, 100, 50),
                     add("d1", "dom", 200, 200, 60),
                     "UPDATE id=absent rating=10",
                     "REMOVE id=absent",
                     "INSPECT id=absent",
                     "UPDATE id=d1 status=hung",
                     "UPDATE id=d1 tags=a,b,c,d,e,f,g,h,i",
                     "ROLLBACK version=999",
                     "REGISTER id=d2 name=delta theme=dom width=200 height=200 rating=60",
                     "FILTER min_rating=50",
                     "ROLLBACK version=0",
                     "INSPECT id=d1",
                     "EXIT",
                 ]), "Duplicate, missing, domain-invalid, and out-of-range errors followed by recovery."))
    return rows


def stress_case(*, churn: bool) -> str:
    """Build one of the two deterministic high-volume transcripts."""
    lines: list[str] = []
    if churn:
        for cycle in range(85):
            ident = f"c{cycle:03d}"
            lines.append(add(ident, ["photo", "studio", "vintage"][cycle % 3],
                             100 + cycle % 400, 80 + cycle % 300,
                             (cycle * 29) % 101, tags=f"c{cycle},set{cycle % 7}"))
            lines.append(f"UPDATE id={ident} rating={(cycle * 47) % 101} "
                         f"status={'retired' if cycle % 4 == 0 else 'active'}")
            lines.append("FILTER theme=vintage sort=rating order=desc limit=3")
            lines.append("LEADERBOARD metric=area top=5")
            lines.append(f"REMOVE id={ident}")
            lines.append("ROLLBACK version=0")
        return "\n".join(lines + ["EXIT"])
    for index in range(240):
        ident = f"f{index:03d}"
        lines.append(add(ident, ["oak", "steel", "linen", "glass"][index % 4],
                         10 + (index * 37) % 1991, 10 + (index * 71) % 1991,
                         (index * 53) % 101, tags=f"t{index % 9},g{index % 5}"))
    for step in range(120):
        ident = f"f{(step * 13) % 240:03d}"
        lines.append(f"UPDATE id={ident} rating={(step * 17) % 101} "
                     f"width={10 + (step * 29) % 1991}")
    for step in range(40):
        lines.append(f"REMOVE id=f{(step * 19) % 240:03d}")
    for step in range(160):
        choice = step % 4
        if choice == 0:
            lines.append(f"FILTER min_rating={(step * 11) % 101} "
                         f"sort={'area' if step % 8 == 0 else 'rating'} limit=12")
        elif choice == 1:
            lines.append(f"LEADERBOARD metric={['rating', 'area', 'width'][step % 3]} top=5")
        elif choice == 2:
            lines.append(f"INSPECT id=f{(step * 7) % 240:03d}")
        else:
            lines.append(f"FILTER theme={['oak', 'steel', 'linen'][step % 3]} limit=4")
    targets = [0, 40, 80, 120, 160, 200, 240, 300, 400]
    for step in range(40):
        lines.append(f"ROLLBACK version={targets[step % len(targets)]}")
    return "\n".join(lines + ["EXIT"])


def write_manifest(entries: list[dict[str, object]]) -> None:
    """Write the exact manifest schema shared by the harness."""
    manifest = {
        "schema_version": "2.0",
        "task_id": "p390_photo_frame_organizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                        encoding="utf-8")


def main() -> None:
    """Generate all twenty inputs and their manifest metadata."""
    CASES.mkdir(parents=True, exist_ok=True)
    specs = base_cases()
    specs.append(("19_stress_scale", "stress", stress_case(churn=False),
                  "240 creates, 120 updates, 40 removes, 160 queries, 40 rollbacks."))
    specs.append(("20_stress_adversarial_churn", "stress", stress_case(churn=True),
                  "85 interleaved create-update-query-remove-rollback cycles."))
    entries: list[dict[str, object]] = []
    for case_id, tag, body, description in specs:
        in_file = Path("cases") / f"{case_id}.in"
        out_file = Path("cases") / f"{case_id}.out"
        (ROOT / in_file).write_text(body.rstrip() + "\n", encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": str(in_file),
            "out_file": str(out_file),
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    write_manifest(entries)


if __name__ == "__main__":
    main()
