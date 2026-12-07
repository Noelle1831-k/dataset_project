"""Deterministic generator for the 22 semantic-preservation cases."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p171_disk_space_analyzer"
RNG = random.Random(2026)


class Sim:
    """Mirror of the store semantics, used to keep stress inputs legal."""

    def __init__(self):
        self.items = {}
        self.keys = set()
        self.order = []
        self.next = 1
        self.hist = []

    def add(self, name, size, folder):
        eid = self.next
        self.next = eid + 1
        self.items[eid] = [name, size, folder]
        self.keys.add((folder, name))
        self.order.append(eid)
        self.hist.append(("ADD", eid, name, size, folder))
        return eid

    def update(self, eid, size):
        old = self.items[eid][1]
        self.items[eid][1] = size
        self.hist.append(("UPD", eid, old))

    def delete(self, eid):
        name, size, folder = self.items[eid]
        del self.items[eid]
        self.keys.discard((folder, name))
        self.order.remove(eid)
        self.hist.append(("DEL", eid, name, size, folder))

    def undo(self, count):
        applied = 0
        while applied < count and self.hist:
            rec = self.hist.pop()
            if rec[0] == "ADD":
                self.delete_silent(rec[1])
                if self.next == rec[1] + 1:
                    self.next = rec[1]
            elif rec[0] == "UPD":
                self.items[rec[1]][1] = rec[2]
            else:
                self.restore(rec)
            applied += 1
        return applied

    def delete_silent(self, eid):
        name, size, folder = self.items[eid]
        del self.items[eid]
        self.keys.discard((folder, name))
        self.order.remove(eid)

    def restore(self, rec):
        eid, name, size, folder = rec[1], rec[2], rec[3], rec[4]
        self.items[eid] = [name, size, folder]
        self.keys.add((folder, name))
        self.order.append(eid)

    def live(self):
        return list(self.order)


CASES = []


def case(cid, tag, desc, text):
    CASES.append((cid, tag, desc, text))


def build_smoke():
    case("01_smoke_basic", "smoke", "Basic add/list/stats/top flow",
         "\n".join([
             "ADD report.txt 120 docs",
             "ADD photo.png 3400 media",
             "ADD clip.mp4 90000 media",
             "LIST * 0",
             "STATS",
             "TOP 2",
             "DIRS",
         ]))
    case("02_smoke_workflow", "smoke", "Update, delete, list and multi-undo",
         "\n".join([
             "ADD a.bin 500 data",
             "ADD b.bin 1500 data",
             "ADD c.log 250 logs",
             "UPD 2 1800",
             "DEL 3",
             "LIST data 0",
             "UNDO 2",
             "STATS",
         ]))


def build_functional():
    case("03_func_crud_lifecycle", "functional", "Full create/update/delete lifecycle",
         "\n".join([
             "ADD alpha 400 disk",
             "ADD beta 800 disk",
             "ADD gamma 120 disk",
             "ADD delta 2200 other",
             "UPD 3 900",
             "DEL 1",
             "LIST * 0",
             "STATS",
             "DIRS",
         ]))
    case("04_func_undo_chain", "functional", "Chained undo across mixed mutations",
         "\n".join([
             "ADD one 100 x",
             "ADD two 200 x",
             "UPD 1 150",
             "ADD three 300 y",
             "DEL 2",
             "UNDO 3",
             "LIST * 0",
             "STATS",
             "UNDO 9",
             "LIST * 0",
         ]))
    case("05_func_list_filter", "functional", "Per-directory and threshold filtering",
         "\n".join([
             "ADD k1 10 alpha",
             "ADD k2 20 alpha",
             "ADD k3 30 beta",
             "ADD k4 40 beta",
             "ADD k5 50 gamma",
             "LIST alpha 0",
             "LIST beta 30",
             "LIST * 25",
             "LIST * 45",
             "LIST nope 0",
             "LIST * 100",
         ]))
    case("06_func_top_ties", "functional", "Top-K ordering with size and name ties",
         "\n".join([
             "ADD bbb 100 t",
             "ADD aaa 100 t",
             "ADD ccc 300 t",
             "ADD ddd 200 t",
             "ADD eee 200 t",
             "TOP 3",
             "TOP 10",
             "TOP 1",
         ]))
    case("07_func_stats_median", "functional", "Integer mean and floor median",
         "\n".join([
             "ADD m1 10 s",
             "ADD m2 20 s",
             "ADD m3 31 s",
             "ADD m4 40 s",
             "STATS",
             "ADD m5 0 s",
             "STATS",
             "DEL 5",
             "STATS",
         ]))
    case("08_func_dirs_aggregation", "functional", "Directory totals and integer averages",
         "\n".join([
             "ADD f1 100 apps",
             "ADD f2 200 apps",
             "ADD f3 7 logs",
             "ADD f4 10 logs",
             "ADD f5 999 media",
             "DIRS",
             "UPD 3 300",
             "DIRS",
             "STATS",
         ]))
    case("09_func_state_across_commands", "functional", "Delete then re-add then undo interplay",
         "\n".join([
             "ADD keep 50 box",
             "ADD gone 60 box",
             "DEL 2",
             "ADD gone 70 box",
             "LIST box 0",
             "UNDO 1",
             "LIST box 0",
             "UNDO 1",
             "LIST box 0",
             "UNDO 1",
             "STATS",
         ]))
    case("10_func_capacity_limit", "functional", "Capacity ceiling, refusal and recovery",
         "\n".join(["ADD cap%d %d bulk" % (i, i) for i in range(1, 501)]
                   + ["ADD overflow 1 bulk", "STATS", "DEL 7",
                      "ADD refill 5 bulk", "STATS", "TOP 3"]))
    case("21_func_undo_reclaim_ids", "functional", "Undo of ADD reclaims the identifier",
         "\n".join([
             "ADD a 10 z",
             "ADD b 20 z",
             "ADD c 30 z",
             "UNDO 1",
             "ADD d 40 z",
             "LIST z 0",
             "UNDO 2",
             "ADD e 50 z",
             "LIST * 0",
         ]))


def build_boundary():
    case("11_edge_empty", "boundary", "Empty and whitespace-only input", "\n   \n\t\n  \n")
    case("12_edge_thresholds", "boundary", "Exact >= filter and TOP-K boundaries",
         "\n".join([
             "ADD t1 100 d",
             "ADD t2 200 d",
             "ADD t3 300 d",
             "LIST * 100",
             "LIST * 101",
             "LIST * 200",
             "LIST * 201",
             "LIST * 300",
             "TOP 1",
             "TOP 2",
             "TOP 3",
             "TOP 4",
         ]))
    case("13_edge_zero_neg_extremes", "boundary", "Zero, maximum size and negative arguments",
         "\n".join([
             "ADD zero 0 d",
             "ADD huge 1000000000 d",
             "ADD neg -1 d",
             "UPD 1 -5",
             "UPD 1 0",
             "LIST * 0",
             "STATS",
             "TOP 1",
             "DEL 2",
             "STATS",
         ]))
    case("14_edge_single_and_ties", "boundary", "Single entry and fully tied sizes",
         "\n".join([
             "ADD solo 42 only",
             "LIST * 0",
             "STATS",
             "TOP 5",
             "DIRS",
             "ADD twin1 7 ties",
             "ADD twin2 7 ties",
             "ADD twin3 7 ties",
             "TOP 2",
             "STATS",
         ]))


def build_control():
    case("15_cf_early_exits", "control_flow", "QUIT stops processing, guards short-circuit",
         "\n".join([
             "ADD first 10 q",
             "LIST * 0",
             "QUIT",
             "ADD ignored 20 q",
             "DEL 99",
             "STATS",
         ]))
    case("16_cf_loop_continue_break", "control_flow", "Blank lines skipped, oversized undo drains stack",
         "\n".join([
             "",
             "ADD a 5 r",
             "   ",
             "ADD b 15 r",
             "\t",
             "UPD 2 25",
             "",
             "UNDO 100",
             "UNDO 1",
             "UNDO 1",
             "UNDO 1",
             "LIST * 0",
         ]))


def build_errors():
    case("17_err_syntax_args", "error_handling", "Syntax and argument validation failures",
         "\n".join([
             "FROB x y",
             "ADD onlyname 10",
             "ADD n1 notanumber dir",
             "ADD bad/name 10 dir",
             "ADD n2 10 too_long_directory_name_here",
             "UPD 1",
             "DEL",
             "LIST *",
             "TOP 0",
             "TOP -2",
             "STATS extra",
             "DIRS extra",
             "UNDO 0",
             "UNDO a",
             "ADD ok 11 good",
             "STATS",
         ]))
    case("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery",
         "\n".join([
             "ADD dup 10 dir",
             "ADD dup 20 dir",
             "UPD 9 100",
             "DEL 42",
             "UNDO 1",
             "ADD dup 30 other",
             "UPD 1 12",
             "STATS",
             "DEL 1",
             "DEL 1",
             "ADD fresh 8 dir",
             "LIST * 0",
         ]))
    case("22_err_unknown_commands", "error_handling", "Unknown and malformed verbs then recovery",
         "\n".join([
             "add lower 10 dir",
             "ADD",
             "ADD a 10",
             "ADD a 10 dir extra",
             "???",
             "   ",
             "UNDO 999999999",
             "STATS",
             "ADD checker 5 valid",
             "TOP 1",
         ]))


def build_stress():
    sim = Sim()
    lines = []
    for i in range(1, 201):
        name = "file%03d" % i
        size = RNG.randint(0, 500000)
        folder = "d%d" % (i % 4)
        sim.add(name, size, folder)
        lines.append("ADD %s %d %s" % (name, size, folder))
    for step in range(240):
        action = step % 8
        if action == 0 and sim.live():
            eid = RNG.choice(sim.live())
            size = RNG.randint(0, 900000)
            sim.update(eid, size)
            lines.append("UPD %d %d" % (eid, size))
        elif action == 1:
            folder = "d%d" % RNG.randint(0, 5)
            floor = RNG.choice([0, 1000, 50000, 250000])
            lines.append("LIST %s %d" % (folder, floor))
        elif action == 2:
            lines.append("TOP %d" % RNG.choice([1, 3, 5, 10]))
        elif action == 3:
            lines.append("STATS")
        elif action == 4:
            lines.append("DIRS")
        elif action == 5 and len(sim.hist) > 0:
            count = RNG.randint(1, 2)
            sim.undo(count)
            lines.append("UNDO %d" % count)
        else:
            name = "extra%03d" % step
            size = RNG.randint(0, 80000)
            folder = "d%d" % (step % 5)
            if (folder, name) not in sim.keys and len(sim.items) < 480:
                sim.add(name, size, folder)
                lines.append("ADD %s %d %s" % (name, size, folder))
            else:
                lines.append("STATS")
    for i in range(1, 41):
        folder = "d%d" % (i % 4)
        lines.append("LIST %s 0" % folder)
        if i % 5 == 0:
            lines.append("STATS")
    case("19_stress_scale", "stress", "620+ commands at scale", "\n".join(lines))

    sim = Sim()
    lines = []
    for i in range(1, 61):
        name = "node%02d" % i
        size = RNG.randint(0, 4000)
        folder = "c%d" % (i % 3)
        sim.add(name, size, folder)
        lines.append("ADD %s %d %s" % (name, size, folder))
    for step in range(470):
        action = RNG.randint(0, 9)
        if action <= 2 and len(sim.items) < 300:
            name = "churn%03d" % step
            size = RNG.randint(0, 9000)
            folder = "c%d" % (step % 4)
            if (folder, name) not in sim.keys:
                sim.add(name, size, folder)
                lines.append("ADD %s %d %s" % (name, size, folder))
            else:
                lines.append("LIST * 0")
        elif action <= 4 and sim.live():
            eid = RNG.choice(sim.live())
            size = RNG.randint(0, 9000)
            sim.update(eid, size)
            lines.append("UPD %d %d" % (eid, size))
        elif action == 5 and sim.live():
            eid = RNG.choice(sim.live())
            sim.delete(eid)
            lines.append("DEL %d" % eid)
        elif action == 6:
            count = RNG.randint(1, 3)
            sim.undo(count)
            lines.append("UNDO %d" % count)
        elif action == 7:
            lines.append("TOP %d" % RNG.choice([1, 2, 8, 20]))
        elif action == 8:
            floor = RNG.choice([0, 500, 4000])
            lines.append("LIST %s %d" % (RNG.choice(["*", "c0", "c1", "c2", "c3"]), floor))
        else:
            lines.append("STATS" if step % 2 else "DIRS")
    case("20_stress_adversarial_churn", "stress",
         "540+ interleaved add/update/delete/undo/query commands", "\n".join(lines))


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    build_smoke()
    build_functional()
    build_boundary()
    build_control()
    build_errors()
    build_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, text in CASES:
        path = os.path.join(CASES_DIR, cid + ".in")
        with open(path, "w") as handle:
            handle.write(text.rstrip("\n") + "\n")
        timeout = 5000 if tag == "stress" else 2000
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
