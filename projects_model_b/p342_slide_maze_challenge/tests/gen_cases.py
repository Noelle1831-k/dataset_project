"""Deterministic generator for the Slide Maze Challenge parity suite."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
BASE = os.path.dirname(HERE)
CASES = os.path.join(HERE, "cases")
RNG = random.Random(7777)
CASES_OUT = []


def add(name, tag, description, lines):
    """Register one case and persist its input transcript."""
    path = os.path.join(CASES, name + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES_OUT.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def cell(p):
    return "%d:%d" % p


def maze_lines(level_id, w, h, start, exit_pos, walls, traps, stars):
    """Render an INIT line from explicit placement lists."""
    line = "INIT id=%s w=%d h=%d start=%s exit=%s" % (
        level_id, w, h, cell(start), cell(exit_pos))
    if walls:
        line += " walls=" + ",".join(cell(p) for p in walls)
    if traps:
        line += " traps=" + ",".join(cell(p) for p in traps)
    if stars:
        line += " stars=" + ",".join(cell(p) for p in stars)
    return line


def random_level(idx):
    """Build a deterministic, invariant-safe level for churn tests."""
    w = RNG.choice([3, 4, 5, 6, 7, 8])
    h = RNG.choice([3, 4, 5, 6, 7, 8])
    start = (RNG.randrange(w), RNG.randrange(h))
    exit_pos = (RNG.randrange(w), RNG.randrange(h))
    while exit_pos == start:
        exit_pos = (RNG.randrange(w), RNG.randrange(h))
    free = [(x, y) for x in range(w) for y in range(h)
            if (x, y) != start and (x, y) != exit_pos]
    RNG.shuffle(free)
    used = 0
    walls = free[used:used + RNG.randrange(0, max(1, len(free) // 4))]
    used += len(walls)
    traps = free[used:used + RNG.randrange(0, max(1, len(free) // 8))]
    used += len(traps)
    stars = free[used:used + RNG.randrange(0, max(1, len(free) // 5))]
    return maze_lines("lv%d" % idx, w, h, start, exit_pos, walls, traps, stars)


def build_fixed():
    """Create the curated smoke, functional, boundary and error cases."""
    add("01_smoke_basic", "smoke", "Single slide, state readout and exit", [
        "INIT id=alpha w=4 h=4 start=0:0 exit=3:3 walls=1:0,3:1 traps=2:2 stars=0:2,2:0",
        "MOVE dir=D",
        "STATUS",
        "SCORE",
        "LEADERBOARD",
        "EXIT",
    ])
    add("02_smoke_workflow", "smoke", "Collect, inspect, undo and quit", [
        "INIT id=beta w=4 h=4 start=0:0 exit=1:3 walls=0:3 traps=2:2 stars=0:1,0:2",
        "MOVE dir=D",
        "",
        "STATUS",
        "MOVE dir=R",
        "UNDO",
        "SCORE",
        "QUIT",
    ])
    add("03_func_slide", "functional", "Long slides stop exactly before walls", [
        "INIT id=slide w=6 h=5 start=0:0 exit=5:4 walls=0:3,5:1,2:2 traps= stars=3:0",
        "MOVE dir=D",
        "MOVE dir=R",
        "MOVE dir=U",
        "MOVE dir=L",
        "STATUS",
        "SCORE",
        "EXIT",
    ])
    add("04_func_stars", "functional", "Multi-star sweeping and exact base score", [
        "INIT id=stars w=5 h=4 start=0:0 exit=0:3 walls=4:0,4:1 stars=1:0,2:0,3:0,1:2,2:2",
        "MOVE dir=R",
        "MOVE dir=D",
        "MOVE dir=L",
        "MOVE dir=D",
        "STATUS",
        "SCORE",
        "LEADERBOARD top=2",
        "EXIT",
    ])
    add("05_func_trap", "functional", "Trap termination, penalty and locked state", [
        "INIT id=trap w=4 h=4 start=0:0 exit=3:3 traps=0:2,2:2 walls=3:1",
        "MOVE dir=D",
        "STATUS",
        "SCORE",
        "MOVE dir=R",
        "UNDO",
        "STATUS",
        "EXIT",
    ])
    add("06_func_clear", "functional", "Exit terminates the slide and records a clear", [
        "INIT id=clear w=5 h=3 start=0:0 exit=3:0 walls=3:1 traps= stars=1:0,2:0",
        "MOVE dir=R",
        "STATUS",
        "SCORE",
        "LEADERBOARD",
        "EXIT",
    ])
    add("07_func_undo_chain", "functional", "Cascading undo restores every prior position", [
        "INIT id=undo w=6 h=6 start=0:0 exit=5:5 walls=0:5,5:0 traps=2:3 stars=1:0,2:0",
        "MOVE dir=R",
        "MOVE dir=D",
        "MOVE dir=R",
        "UNDO steps=2",
        "STATUS",
        "MOVE dir=R",
        "UNDO steps=9",
        "STATUS",
        "SCORE",
        "EXIT",
    ])
    add("08_func_rank", "functional", "Leaderboard score and tick tie-breaks", [
        "INIT id=aa w=4 h=4 start=0:0 exit=3:0 walls=1:1 traps= stars=1:0,2:0",
        "MOVE dir=R", "UNDO", "MOVE dir=D", "MOVE dir=R", "MOVE dir=R",
        "INIT id=bb w=4 h=4 start=0:0 exit=2:0 walls=2:1 traps= stars=0:0,1:0",
        "MOVE dir=R",
        "INIT id=cc w=4 h=4 start=0:0 exit=2:0 walls=2:1 traps= stars=1:0",
        "MOVE dir=R",
        "LEADERBOARD top=5",
        "EXIT",
    ])
    add("09_func_filters", "functional", "Inclusive score window and top-k clipping", [
        "INIT id=f1 w=3 h=3 start=0:0 exit=2:0 walls= stars=1:0",
        "MOVE dir=R",
        "INIT id=f2 w=3 h=3 start=0:0 exit=1:0 walls=2:2 traps= stars=0:0",
        "MOVE dir=R",
        "INIT id=f3 w=3 h=3 start=0:0 exit=2:0 walls= traps=1:0 stars=0:0",
        "MOVE dir=R",
        "LEADERBOARD min=100 max=300 top=2",
        "LEADERBOARD min=300 max=300",
        "LEADERBOARD top=1",
        "EXIT",
    ])
    add("10_func_reinit", "functional", "A new INIT resets the undo journal and counters", [
        "INIT id=first w=4 h=4 start=0:0 exit=3:3 walls=1:0 traps= stars=0:1",
        "MOVE dir=D", "UNDO", "MOVE dir=R", "STATUS",
        "INIT id=second w=5 h=5 start=4:4 exit=0:0 walls=4:3 traps=0:4 stars=1:1",
        "STATUS",
        "LEADERBOARD",
        "EXIT",
    ])
    add("11_edge_empty", "boundary", "Read-only commands before any INIT", [
        "STATUS",
        "SCORE",
        "UNDO",
        "MOVE dir=R",
        "LEADERBOARD",
        "LEADERBOARD top=0",
        "STATUS",
        "EXIT",
    ])
    add("12_edge_thresholds", "boundary", "Exact range walls for board, steps, top", [
        "INIT id=small w=2 h=2 start=0:0 exit=1:1",
        "MOVE dir=R", "MOVE dir=D", "STATUS",
        "INIT id=large w=12 h=12 start=0:0 exit=11:11 walls=11:0,0:11",
        "MOVE dir=R", "UNDO steps=50", "UNDO steps=51",
        "LEADERBOARD top=20", "LEADERBOARD top=21",
        "LEADERBOARD min=9 max=8",
        "LEADERBOARD min=0 max=0",
        "EXIT",
    ])
    add("13_edge_extremes", "boundary", "Zero, negative and oversized numeric atoms", [
        "INIT id=z w=2 h=2 start=0:0 exit=0:0",
        "INIT id=z w=-2 h=2 start=0:0 exit=1:0",
        "INIT id=z w=2 h=13 start=0:0 exit=1:0",
        "INIT id=z w=3 h=3 start=0:0 exit=2:2 stars=0:0,0:0",
        "INIT id=far w=3 h=3 start=0:0 exit=2:2 walls=2:2",
        "INIT id=ok w=3 h=3 start=0:0 exit=2:2 stars=2:1",
        "MOVE dir=D", "MOVE dir=R",
        "SCORE",
        "UNDO steps=0", "UNDO steps=1",
        "LEADERBOARD top=999999", "LEADERBOARD min=999999 max=1",
        "QUIT",
    ])
    add("14_edge_ties", "boundary", "Identical scores resolved by ticks, id, run", [
        "INIT id=m w=3 h=3 start=0:0 exit=2:0 walls=2:1 traps= stars=1:0",
        "MOVE dir=R",
        "INIT id=m w=3 h=3 start=0:0 exit=2:0 walls=2:1 traps= stars=1:0",
        "MOVE dir=R",
        "INIT id=n w=3 h=3 start=0:0 exit=2:0 walls=2:1 traps= stars=1:0",
        "MOVE dir=R",
        "INIT id=n w=3 h=3 start=0:0 exit=2:0 walls=2:1 traps= stars=1:0",
        "MOVE dir=R",
        "LEADERBOARD top=8",
        "LEADERBOARD top=3 min=400",
        "EXIT",
    ])
    add("15_cf_early_exits", "control_flow", "EXIT rejects junk then terminates cleanly", [
        "INIT id=stop w=3 h=3 start=0:0 exit=2:2 walls=1:1 traps= stars=0:1",
        "MOVE dir=D", "MOVE dir=D",
        "", "   ",
        "EXIT extra=1",
        "STATUS",
        "EXIT",
        "MOVE dir=U",
        "STATUS",
    ])
    add("16_cf_loops", "control_flow", "Repeated blocked slides and guard short circuits", [
        "INIT id=guard w=3 h=3 start=1:1 exit=2:2 walls=0:1,2:1,1:0 traps=1:2 stars=",
        "MOVE dir=U", "MOVE dir=L", "MOVE dir=R", "MOVE dir=U",
        "MOVE dir=X", "MOVE dir=R", "STATUS",
        "UNDO steps=1", "UNDO steps=3",
        "MOVE dir=D", "STATUS", "SCORE",
        "QUIT",
    ])
    add("17_err_syntax", "error_handling", "Malformed tokens, unknown commands and args", [
        "NOPE",
        "INIT",
        "INIT id=a w=4 h=4 start=0:0 exit=3:3 bogus=1",
        "INIT id=a w=4 h=4 start=0:0 exit=3:3 walls=0:1,0:1",
        "INIT id=a w=4 h=4 start=0:0 exit=3:3 walls=0:1=x",
        "INIT id=a w=4 h=4 start=0:0 exit=3:3 stars=1:1,1:1",
        "MOVE",
        "MOVE dir=Q",
        "UNDO steps=zero",
        "STATUS extra=2",
        "EXIT",
    ])
    add("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery", [
        "INIT id=bad w=4 h=4 start=0:0 exit=0:0",
        "INIT id=bad w=4 h=4 start=0:0 exit=3:3 walls=0:0",
        "INIT id=bad w=4 h=4 start=0:0 exit=3:3 traps=0:0",
        "INIT id=bad w=4 h=4 start=0:0 exit=3:3 stars=0:0",
        "INIT id=good w=4 h=4 start=0:0 exit=3:3 walls=1:1 traps=1:2 stars=0:1,2:0",
        "MOVE dir=D", "MOVE dir=R", "STATUS",
        "UNDO steps=1", "MOVE dir=R", "STATUS", "SCORE",
        "EXIT",
    ])
    add("21_func_undo_clear", "functional", "Undoing a clear revokes its leaderboard row", [
        "INIT id=revoke w=4 h=3 start=0:0 exit=2:0 walls=2:1 traps= stars=1:0",
        "MOVE dir=R", "MOVE dir=R", "LEADERBOARD",
        "UNDO", "LEADERBOARD", "STATUS", "MOVE dir=R",
        "LEADERBOARD top=2", "SCORE", "EXIT",
    ])
    add("22_func_mixed_order", "functional", "Interleaved queries keep tick accounting exact", [
        "INIT id=mix w=7 h=3 start=0:0 exit=6:2 walls=3:1,3:2 traps=5:0 stars=1:0,2:0,4:0",
        "MOVE dir=R", "STATUS", "MOVE dir=R", "SCORE", "MOVE dir=D",
        "UNDO steps=2", "STATUS", "SCORE", "MOVE dir=R", "MOVE dir=D",
        "STATUS", "LEADERBOARD", "SCORE", "EXIT",
    ])


def build_stress():
    """Add deterministic scale and adversarial churn transcripts."""
    scale = []
    for turn in range(60):
        scale.append(random_level(turn))
        for _ in range(3):
            scale.append("MOVE dir=" + RNG.choice(["U", "D", "L", "R"]))
        scale.append(RNG.choice([
            "STATUS", "SCORE", "UNDO", "UNDO steps=2",
            "LEADERBOARD top=3", "LEADERBOARD min=50 max=600"]))
        if turn % 9 == 0:
            scale.append("LEADERBOARD")
    scale.append("EXIT")
    add("19_stress_scale", "stress", "Sixty levels with interleaved moves and queries", scale)

    churn = []
    for turn in range(45):
        churn.append(random_level(100 + turn))
        churn.append("MOVE dir=" + RNG.choice(["U", "D", "L", "R"]))
        churn.append("STATUS")
        churn.append("MOVE dir=" + RNG.choice(["U", "D", "L", "R"]))
        churn.append(RNG.choice(["UNDO", "UNDO steps=3", "SCORE", "LEADERBOARD top=2"]))
        churn.append("LEADERBOARD min=0 max=100000")
        if turn % 7 == 0:
            churn.append("INIT id=churn w=9 h=9 start=0:0 exit=8:8 stars=1:1,2:2")
            churn.append("MOVE dir=R")
    churn.append("QUIT")
    add("20_stress_churn", "stress", "Create-move-undo-report cycles across 45 levels", churn)


def write_manifest():
    """Write the schema-compliant manifest consumed by the smoke runner."""
    manifest = {
        "schema_version": "2.0",
        "task_id": "p342_slide_maze_challenge",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_OUT,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


def main():
    """Generate all inputs and the manifest in one deterministic pass."""
    os.makedirs(CASES, exist_ok=True)
    build_fixed()
    build_stress()
    write_manifest()
    print("generated %d cases" % len(CASES_OUT))


if __name__ == "__main__":
    main()
