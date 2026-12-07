"""Deterministic case generator for the Model-B playlist engine."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
rng = random.Random(7777)
records = []
GENRES = ("pop", "rock", "hiphop", "jazz", "electronic", "classical")
MOODS = ("happy", "sad", "energetic", "calm", "focus")


def add(case_id, tag, lines, description):
    """Write one input and append its manifest descriptor."""
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    records.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def reg(sid, title, artist, genre, mood, bpm, duration, energy, rating):
    """Build a fully specified REGISTER line."""
    return ("REGISTER id=%s title=%s artist=%s genre=%s mood=%s bpm=%d "
            "duration=%d energy=%d rating=%d" % (
                sid, title, artist, genre, mood, bpm, duration, energy, rating))


def base_catalog():
    """Six contrasting songs reused by several behavioral cases."""
    return [
        reg("s001", "Midnight_Drive", "Nova", "pop", "happy", 120, 180, 70, 80),
        reg("s002", "Thunder_Road", "Atlas", "rock", "energetic", 140, 240, 90, 75),
        reg("s003", "Blue_Hour", "Ember", "jazz", "calm", 90, 300, 35, 88),
        reg("s004", "Pixel_Rain", "Kite", "electronic", "focus", 128, 210, 60, 66),
        reg("s005", "Paper_Planes", "June", "pop", "sad", 100, 200, 45, 70),
        reg("s006", "Concrete", "Harbor", "hiphop", "energetic", 150, 160, 95, 55),
    ]


add("01_smoke_basic", "smoke", [
    reg("s001", "Midnight_Drive", "Nova", "pop", "happy", 120, 180, 70, 80),
    reg("s002", "Thunder_Road", "Atlas", "rock", "energetic", 140, 240, 90, 75),
    reg("s003", "Blue_Hour", "Ember", "jazz", "calm", 90, 300, 35, 88),
    "FILTER", "REPORT", "EXIT",
], "Three registrations followed by an unfiltered listing and report.")

add("02_smoke_workflow", "smoke", [
    "", reg("s001", "Midnight_Drive", "Nova", "pop", "happy", 120, 180, 70, 80),
    reg("s002", "Thunder_Road", "Atlas", "rock", "energetic", 140, 240, 90, 75),
    reg("s003", "Blue_Hour", "Ember", "jazz", "calm", 90, 300, 35, 88),
    "UPDATE id=s002 rating=95", "UPDATE id=s003 mood=focus",
    "FILTER sort=rating order=desc", "REMOVE id=s001", "ROLLBACK steps=1",
    "PLAYLIST mood=ANY genre=ANY minutes=10", "REPORT", "QUIT",
], "Update, ranked listing, removal, undo, playlist, and report in one session.")

add("03_func_register_update", "functional", [
    reg("s010", "First_Light", "Aster", "pop", "happy", 110, 200, 50, 60),
    reg("s011", "Iron_Will", "Forge", "rock", "energetic", 160, 150, 88, 72),
    "UPDATE id=s010 title=New_Light artist=Sol",
    "UPDATE id=s010 bpm=121 duration=205 energy=55 rating=67",
    "UPDATE id=s010 genre=electronic mood=focus",
    "UPDATE id=s011 energy=91 rating=77",
    reg("s010", "Duplicate", "Echo", "pop", "happy", 100, 100, 20, 20),
    "FILTER sort=id", "FILTER genre=electronic", "REPORT", "EXIT",
], "Field-by-field patch semantics, atomic rejection of a duplicate, and cross-command state.")

add("04_func_remove_rollback", "functional", [
    reg("s020", "Alpha", "One", "pop", "happy", 100, 100, 30, 40),
    reg("s021", "Beta", "Two", "rock", "sad", 110, 110, 40, 50),
    reg("s022", "Gamma", "Three", "jazz", "calm", 120, 120, 50, 60),
    reg("s023", "Delta", "Four", "hiphop", "energetic", 130, 130, 60, 70),
    "REMOVE id=s021", "REMOVE id=s023", "ROLLBACK steps=1", "FILTER sort=id",
    "ROLLBACK steps=1", "FILTER sort=id", "ROLLBACK steps=5", "REPORT", "EXIT",
], "Removal snapshots are replayed newest first while an oversized undo is rejected.")

add("05_func_filter_ranges", "functional", [
    *base_catalog(),
    "FILTER min_rating=70 max_bpm=140", "FILTER genre=pop",
    "FILTER mood=energetic sort=duration order=desc",
    "FILTER min_rating=66 max_bpm=128 sort=rating order=asc limit=2",
    "REPORT genre=pop", "REPORT mood=energetic", "EXIT",
], "Conjunctive range predicates, optional selectors, limits, and scoped reports.")

add("06_func_filter_sort", "functional", [
    reg("t01", "Zulu", "A", "pop", "happy", 120, 200, 50, 70),
    reg("t02", "Alpha", "B", "pop", "happy", 120, 200, 50, 70),
    reg("t03", "Mike", "C", "pop", "happy", 100, 180, 50, 70),
    reg("t04", "Echo", "D", "pop", "happy", 140, 220, 50, 70),
    reg("t05", "Bravo", "E", "pop", "happy", 120, 200, 50, 70),
    "FILTER sort=rating order=desc limit=3", "FILTER sort=title order=asc",
    "FILTER sort=bpm order=desc", "FILTER sort=duration order=asc",
    "FILTER sort=id order=desc", "EXIT",
], "Every supported sort branch with identifier tie-breaks in both directions.")

add("07_func_playlist_greedy", "functional", [
    reg("p1", "Bright", "A", "pop", "happy", 120, 180, 70, 80),
    reg("p2", "Quick", "B", "pop", "happy", 120, 120, 60, 65),
    reg("p3", "Heavy", "C", "pop", "happy", 120, 250, 90, 90),
    reg("p4", "Calm", "D", "jazz", "calm", 90, 160, 30, 70),
    "PLAYLIST mood=happy genre=pop minutes=8",
    "PLAYLIST mood=ANY genre=ANY minutes=5", "EXIT",
], "Density-first greedy selection under an integer seconds budget.")

add("08_func_playlist_skips", "functional", [
    reg("k1", "Long_High", "A", "rock", "energetic", 120, 500, 100, 100),
    reg("k2", "Tiny", "B", "rock", "energetic", 120, 60, 40, 50),
    reg("k3", "Medium", "C", "rock", "energetic", 120, 200, 80, 80),
    "PLAYLIST genre=rock mood=energetic minutes=7",
    "PLAYLIST genre=rock mood=energetic minutes=3",
    "PLAYLIST genre=jazz mood=sad minutes=1", "EXIT",
], "Candidates too large for the residual budget are skipped without aborting selection.")

add("09_func_report_stats", "functional", [
    *base_catalog(),
    "REPORT", "REPORT genre=pop", "REPORT mood=focus",
    "UPDATE id=s006 rating=99", "REPORT mood=energetic", "EXIT",
], "Even-cardinality median, nearest-rank p90, modal tags, and outlier counts.")

add("10_func_cross_state", "functional", [
    reg("x1", "Start", "N", "pop", "happy", 100, 160, 40, 60),
    reg("x2", "Middle", "N", "rock", "sad", 110, 170, 50, 70),
    reg("x3", "End", "N", "jazz", "calm", 120, 180, 60, 80),
    "UPDATE id=x1 rating=90", "REMOVE id=x2", "ROLLBACK steps=2",
    "FILTER sort=rating order=desc", "UPDATE id=x3 genre=pop",
    "PLAYLIST genre=pop mood=ANY minutes=6", "REPORT genre=pop", "EXIT",
], "Update and removal are undone together, then new mutations build on restored state.")

add("11_func_tie_breakers", "functional", [
    reg("z2", "Same", "B", "pop", "calm", 120, 150, 70, 70),
    reg("z1", "Same", "A", "pop", "calm", 120, 150, 70, 70),
    reg("z3", "Same", "C", "pop", "calm", 120, 150, 70, 70),
    reg("z4", "Other", "D", "pop", "calm", 120, 100, 70, 70),
    "FILTER sort=title order=asc", "FILTER sort=rating order=desc",
    "PLAYLIST genre=pop mood=calm minutes=8", "REPORT", "EXIT",
], "Identical primary keys resolve by ascending identifier everywhere.")

add("12_edge_empty", "boundary", [
    "FILTER", "REPORT", "PLAYLIST mood=ANY genre=ANY minutes=10",
    "ROLLBACK steps=1", "FILTER genre=jazz", "QUIT",
], "Empty repository queries and the empty report domain error.")

add("13_edge_thresholds", "boundary", [
    reg("e1", "Low", "A", "pop", "happy", 139, 100, 69, 69),
    reg("e2", "Exact", "B", "pop", "happy", 140, 100, 70, 70),
    reg("e3", "High", "C", "pop", "happy", 141, 100, 71, 71),
    "FILTER min_rating=70 max_bpm=140", "FILTER min_rating=69 max_bpm=139",
    "FILTER min_rating=71 max_bpm=141", "FILTER min_rating=101",
    "FILTER max_bpm=39", "REPORT", "EXIT",
], "Inclusive filter thresholds contrasted with out-of-domain edges.")

add("14_edge_zero_neg_extremes", "boundary", [
    reg("q0", "Silent", "Zero", "classical", "calm", 40, 10, 0, 0),
    reg("q1", "Loudest", "Max", "electronic", "energetic", 200, 600, 100, 100),
    "FILTER min_rating=0 max_bpm=40", "FILTER min_rating=100 max_bpm=200",
    "FILTER limit=0", "FILTER limit=-2", "PLAYLIST genre=ANY mood=ANY minutes=1",
    "REPORT", "EXIT",
], "Lower and upper entity bounds plus rejected zero and negative limits.")

add("15_edge_single_ties", "boundary", [
    reg("one", "Only", "Solo", "jazz", "focus", 120, 60, 50, 50),
    "FILTER", "REPORT", "PLAYLIST genre=jazz mood=focus minutes=1",
    "PLAYLIST genre=jazz mood=focus minutes=2", "UPDATE id=one bpm=40",
    "UPDATE id=one bpm=200", "REPORT", "EXIT",
], "Single-element median/p90 and exact one-minute budget behavior.")

add("16_cf_early_exits", "control_flow", [
    "", "EXIT now=1", "REGISTER id=g1 title=Guard artist=Gate genre=pop mood=happy bpm=100 duration=100 energy=10 rating=10",
    "FILTER", "QUIT", "FILTER",
], "Malformed EXIT is recoverable while valid QUIT short-circuits the loop.")

add("17_cf_loop_continue_break", "control_flow", [
    "FILTER id=s1", reg("c1", "One", "A", "pop", "happy", 100, 100, 10, 10),
    "UPDATE id=c1", "UPDATE id=c1 rating=20", "REMOVE id=c1",
    "ROLLBACK steps=1", reg("c2", "Two", "B", "rock", "sad", 110, 110, 20, 20),
    "FILTER", "REPORT genre=pop", reg("c3", "Three", "C", "jazz", "calm", 120, 120, 30, 30),
    "FILTER sort=id order=desc", "EXIT",
], "Recoverable guard failures do not break state processing; loop resumes after each continue.")

add("18_cf_alternating", "control_flow", [
    "REMOVE id=ghost", reg("a1", "A", "One", "pop", "happy", 90, 90, 30, 30),
    "UPDATE id=ghost rating=10", "UPDATE id=a1 rating=40",
    "REPORT", "REPORT genre=rock", "FILTER genre=pop limit=1",
    "ROLLBACK steps=1", "FILTER sort=rating order=desc", "ROLLBACK steps=1",
    "FILTER", "EXIT",
], "Alternating invalid/valid branches exercise not-found and rollback recovery.")

add("19_err_syntax_args", "error_handling", [
    "NOPE", "FILTER badtoken", "FILTER genre=pop genre=rock",
    "REGISTER id=s1 title=T artist=A genre=pop mood=happy bpm=100 duration=100 energy=10",
    "REGISTER id=s1 title=T artist=A genre=pop mood=happy bpm=100 duration=100 energy=10 rating=10 extra=x",
    "UPDATE id=s1", "UPDATE id=s1 bogus=3", "ROLLBACK steps=1 extra=x",
    "EXIT trailing=1", reg("recover", "Fine", "Now", "pop", "happy", 120, 200, 50, 60),
    "FILTER", "REPORT", "EXIT",
], "Malformed heads, duplicate keys, missing/unknown fields, then successful recovery.")

add("20_err_domain_recovery", "error_handling", [
    "REGISTER id=bad! title=T artist=A genre=pop mood=happy bpm=100 duration=100 energy=10 rating=10",
    "REGISTER id=s1 title=T artist=A genre=metal mood=happy bpm=100 duration=100 energy=10 rating=10",
    "REGISTER id=s1 title=T artist=A genre=pop mood=happy bpm=39 duration=100 energy=10 rating=10",
    "REGISTER id=s1 title=T artist=A genre=pop mood=happy bpm=100 duration=601 energy=10 rating=10",
    "UPDATE id=missing rating=50", "REMOVE id=missing", "ROLLBACK steps=1",
    "REPORT", reg("ok1", "Valid", "After", "pop", "happy", 120, 200, 50, 60),
    "REMOVE id=ok1", "ROLLBACK steps=1", "REPORT", "EXIT",
], "Identifier, enum, range, missing-id, and empty-journal failures followed by valid state.")

stress = []
for index in range(1, 151):
    genre = GENRES[index % len(GENRES)]
    mood = MOODS[(index * 3) % len(MOODS)]
    stress.append(reg("s%03d" % index, "Track_%03d" % index, "Artist_%d" % (index % 17),
                      genre, mood, 80 + (index * 7) % 121, 30 + (index * 11) % 571,
                      (index * 13) % 101, (index * 17) % 101))
for _ in range(200):
    sid = "s%03d" % rng.randint(1, 150)
    field = rng.choice(("bpm", "duration", "energy", "rating"))
    low, high = (40, 200) if field == "bpm" else ((10, 600) if field == "duration" else (0, 100))
    stress.append("UPDATE id=%s %s=%d" % (sid, field, rng.randint(low, high)))
for _ in range(100):
    stress.append("FILTER sort=%s order=%s limit=%d" % (
        rng.choice(("id", "bpm", "rating", "duration", "title")),
        rng.choice(("asc", "desc")), rng.randint(1, 25)))
for _ in range(60):
    stress.append("PLAYLIST mood=%s genre=%s minutes=%d" % (
        rng.choice(MOODS + ("ANY",)), rng.choice(GENRES + ("ANY",)), rng.randint(1, 30)))
for _ in range(40):
    stress.append("REPORT" + ("" if rng.randint(0, 2) else " mood=" + rng.choice(MOODS)))
for _ in range(30):
    stress.append("ROLLBACK steps=%d" % rng.randint(1, 3))
for _ in range(20):
    stress.append("REMOVE id=s%03d" % rng.randint(1, 150))
stress.extend(["FILTER sort=rating order=desc limit=10", "REPORT", "EXIT"])
add("21_stress_scale", "stress", stress, "Six-hundred-command catalog, update, query, and undo workload.")

churn = []
for index in range(20):
    churn.append(reg("c%03d" % index, "Seed_%d" % index, "M", "pop", "happy",
                     100 + index, 100 + index, index, index))
for cycle in range(70):
    sid = "c%03d" % (cycle % 20)
    churn.append("UPDATE id=%s rating=%d" % (sid, (cycle * 7) % 101))
    churn.append("FILTER min_rating=%d limit=3" % ((cycle * 9) % 90))
    churn.append("REMOVE id=%s" % sid)
    churn.append(reg("c%03d" % (cycle % 20), "Churn_%d" % cycle, "R", "rock", "energetic",
                     (cycle * 13) % 161 + 40, (cycle * 17) % 591 + 10,
                     (cycle * 3) % 101, (cycle * 5) % 101))
    churn.append("ROLLBACK steps=1")
    churn.append("ROLLBACK steps=1")
    churn.append("PLAYLIST genre=rock mood=energetic minutes=%d" % (cycle % 9 + 1))
for index in range(80):
    churn.append("FILTER sort=id order=%s limit=%d" % (
        "desc" if index % 2 else "asc", index % 7 + 1))
churn.extend(["REPORT", "ROLLBACK steps=1001", "FILTER", "EXIT"])
add("22_stress_adversarial_churn", "stress", churn,
    "Interleaved create, update, remove, double-rollback, playlist, and query cycles.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p461_music_playlist_generator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": records,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(records))
