"""Generate deterministic protocol cases and their manifest (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASE_ROWS = []


def add(cid, tag, description, commands):
    """Write one .in file and add a manifest entry."""
    text = "\n".join(commands).rstrip("\n") + "\n"
    (CASES / (cid + ".in")).write_text(text, encoding="utf-8")
    CASE_ROWS.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


A = "id=alpha title=Ember artist=Aster genre=pop bpm=120 theme=love lyrics=love+will+rise/love+will+shine/dream+of+light/never+fall"
B = "id=beta title=Static artist=Noise genre=rock bpm=90 theme=loss lyrics=rain+on+the+glass/cold+and+lost/fear+in+the+dark/tears+fall+alone"
C = "id=gamma title=Orbit artist=Nova genre=jazz bpm=150 theme=city lyrics=city+lights+glow/time+moves+slow/people+pass+by/home+is+far"
D = "id=delta title=Field artist=Wren genre=folk bpm=70 theme=nature lyrics=green+river+runs/wind+through+trees/sun+on+stone/quiet+earth"

add("01_smoke_basic", "smoke", "Register one song, inspect integer analysis, exit.",
    ["REGISTER " + A, "ANALYZE id=alpha", "EXIT"])
add("02_smoke_workflow", "smoke", "Multi-song lifecycle with update, remove and rollback.",
    ["REGISTER " + A, "REGISTER " + B, "REGISTER " + C,
     "ANALYZE id=alpha", "FILTER genre=pop", "LEADERBOARD by=score top=3",
     "UPDATE id=alpha bpm=128 theme=hope", "FILTER theme=hope",
     "REMOVE id=beta", "ROLLBACK steps=1", "ANALYZE id=beta", "EXIT"])
add("03_func_update_fields", "functional", "Every mutable field is updated and re-analyzed.",
    ["REGISTER " + A,
     "UPDATE id=alpha title=Ashes artist=Comet genre=rap bpm=99 theme=loss lyrics=pain+in+the+rain/tears+on+glass",
     "ANALYZE id=alpha", "FILTER genre=rap theme=loss", "UPDATE id=alpha lyrics=love+again+rise/light+after+rain",
     "ANALYZE id=alpha", "EXIT"])
add("04_func_rollback_chain", "functional", "Nested snapshots replay exactly in reverse.",
    ["REGISTER id=alpha title=One artist=A genre=pop bpm=120 theme=love lyrics=love+will+rise",
     "UPDATE id=alpha title=Two bpm=130 theme=hope",
     "UPDATE id=alpha title=Three lyrics=hope+will+shine",
     "REGISTER id=beta title=B artist=Q genre=rock bpm=88 theme=loss lyrics=rain+fall",
     "REMOVE id=alpha", "ROLLBACK steps=1", "ANALYZE id=alpha",
     "ROLLBACK steps=2", "ANALYZE id=alpha", "ANALYZE id=beta",
     "ROLLBACK steps=2", "ANALYZE id=beta", "EXIT"])
add("05_func_remove_reregister", "functional", "Removal, missing lookup and reuse of the id.",
    ["REGISTER " + D, "REMOVE id=delta", "ANALYZE id=delta",
     "REGISTER id=delta title=Field2 artist=Wren genre=folk bpm=72 theme=nature lyrics=green+river+runs/sun+on+stone",
     "FILTER theme=nature", "UPDATE id=delta bpm=75", "REMOVE id=delta", "EXIT"])
add("06_func_filter_ranges", "functional", "Genre, theme and word-count filters intersect.",
    ["REGISTER " + A, "REGISTER " + B, "REGISTER " + C, "REGISTER " + D,
     "FILTER", "FILTER genre=pop", "FILTER theme=loss",
     "FILTER min_words=10", "FILTER max_words=9", "FILTER genre=folk min_words=11 max_words=11",
     "FILTER min_words=12 max_words=8", "FILTER genre=rap", "EXIT"])
add("07_func_leaderboards", "functional", "All five ranking metrics and top truncation.",
    ["REGISTER " + A, "REGISTER " + B, "REGISTER " + C, "REGISTER " + D,
     "LEADERBOARD by=words top=2", "LEADERBOARD by=tone top=3",
     "LEADERBOARD by=rhyme top=1", "LEADERBOARD by=repeat top=2",
     "LEADERBOARD by=score top=4", "LEADERBOARD by=words top=9",
     "LEADERBOARD by=bpm top=1", "EXIT"])
add("08_func_ties", "functional", "Primary ties resolve by ascending id.",
    ["REGISTER id=zz title=Same artist=One genre=pop bpm=80 theme=time lyrics=love+pain",
     "REGISTER id=aa title=Same artist=Two genre=pop bpm=140 theme=time lyrics=love+pain",
     "REGISTER id=ab title=Same artist=Three genre=pop bpm=100 theme=time lyrics=love+pain",
     "LEADERBOARD by=words top=3", "LEADERBOARD by=tone top=3",
     "LEADERBOARD by=score top=2", "FILTER genre=pop", "EXIT"])
add("09_func_cross_state", "functional", "State changes affect later filters and analyses.",
    ["REGISTER " + A, "REGISTER " + B,
     "UPDATE id=alpha genre=rock theme=loss",
     "FILTER genre=rock", "FILTER theme=love",
     "UPDATE id=beta lyrics=hope+light+shine/joy+will+rise",
     "ANALYZE id=beta", "FILTER theme=loss", "REMOVE id=alpha",
     "FILTER genre=rock", "LEADERBOARD by=tone top=1", "EXIT"])
add("10_func_rollback_exhaustion", "functional", "Repeated rollback reaches EMPTY without corrupting state.",
    ["REGISTER " + A, "REGISTER " + B, "UPDATE id=alpha bpm=140",
     "ROLLBACK steps=3", "FILTER", "ROLLBACK steps=1", "FILTER",
     "ROLLBACK steps=1", "FILTER", "ROLLBACK steps=1",
     "REGISTER id=late title=Late artist=Last genre=rap bpm=95 theme=city lyrics=city+never+sleeps",
     "ANALYZE id=late", "EXIT"])
add("11_edge_empty", "boundary", "Empty store queries and blank-line tolerance.",
    ["", "  ", "FILTER", "LEADERBOARD by=score top=1", "ANALYZE id=ghost", "FILTER min_words=0", "EXIT"])
add("12_edge_thresholds", "boundary", "Inclusive numeric and filter boundaries.",
    ["REGISTER id=low title=Low artist=L genre=folk bpm=40 theme=time lyrics=love+pain",
     "REGISTER id=high title=High artist=H genre=jazz bpm=220 theme=time lyrics=love+pain",
     "REGISTER id=tooLow title=Below artist=X genre=pop bpm=39 theme=love lyrics=love",
     "REGISTER id=tooHigh title=Above artist=X genre=pop bpm=221 theme=love lyrics=love",
     "FILTER min_words=2 max_words=2", "FILTER min_words=3",
     "FILTER max_words=1", "FILTER min_words=0 max_words=0",
     "LEADERBOARD by=score top=2", "ANALYZE id=low", "EXIT"])
add("13_edge_zero_neg_extremes", "boundary", "Tone endpoints, tiny words and lyric limits.",
    ["REGISTER id=dark title=Dark artist=D genre=rock bpm=60 theme=loss lyrics=pain+rain+dark+cold/alone+fear+lost+storm",
     "REGISTER id=bright title=Bright artist=B genre=pop bpm=180 theme=hope lyrics=love+hope+light+dream/smile+joy+free+rise",
     "REGISTER id=tiny title=Tiny artist=T genre=folk bpm=80 theme=time lyrics=a+a+a+a",
     "ANALYZE id=dark", "ANALYZE id=bright", "ANALYZE id=tiny",
     "FILTER min_words=4", "LEADERBOARD by=tone top=3",
     "REGISTER id=empty title=E artist=E genre=pop bpm=100 theme=love lyrics=",
     "REGISTER id=bad title=X artist=X genre=pop bpm=100 theme=love lyrics=no+way/",
     "EXIT"])
add("14_edge_single_ties", "boundary", "Single-line and identical metric ties.",
    ["REGISTER id=solo title=One artist=Unit genre=folk bpm=80 theme=time lyrics=time",
     "REGISTER id=twin title=One artist=Unit genre=folk bpm=160 theme=time lyrics=time",
     "ANALYZE id=solo", "ANALYZE id=twin", "LEADERBOARD by=score top=2",
     "LEADERBOARD by=score top=5", "FILTER min_words=1 max_words=1", "EXIT"])
add("15_cf_early_exits", "control_flow", "EXIT short-circuits the remaining stream.",
    ["REGISTER " + A, "ANALYZE id=alpha", "EXIT",
     "BOGUS", "REGISTER id=never title=Never artist=N genre=pop bpm=120 theme=love lyrics=love"])
add("16_cf_loop_continue_break", "control_flow", "Errors and blanks continue; QUIT breaks cleanly.",
    ["", "NOPE", "FILTER", "  ", "UPDATE id=alpha bpm=999", "REGISTER " + A,
     "UPDATE id=alpha bpm=125", "FILTER theme=love", "REMOVE id=missing",
     "LEADERBOARD by=words top=1", "QUIT", "REGISTER id=after title=After artist=A genre=pop bpm=120 theme=love lyrics=love"])
add("17_err_syntax_args", "error_handling", "Malformed tokens/arity recover before a valid command.",
    ["BOGUS", "REGISTER", "REGISTER id", "REGISTER id=x id=y", "REGISTER id=bad! title=T artist=A genre=pop bpm=100 theme=love lyrics=ok",
     "ANALYZE", "FILTER min_words=x", "ROLLBACK steps=-1", "LEADERBOARD by=words",
     "REGISTER " + A, "ANALYZE id=alpha", "EXIT"])
add("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.",
    ["REGISTER " + A, "REGISTER " + A,
     "UPDATE id=missing bpm=100", "UPDATE id=alpha genre=metal",
     "UPDATE id=alpha bpm=10", "UPDATE id=alpha theme=space",
     "UPDATE id=alpha lyrics=a//b", "REMOVE id=missing",
     "ROLLBACK steps=1", "FILTER min_words=50 max_words=2",
     "UPDATE id=alpha bpm=128", "REMOVE id=alpha", "ROLLBACK steps=2",
     "ANALYZE id=alpha", "FILTER", "EXIT"])

WORDS = ("love", "hope", "light", "dream", "smile", "joy", "rain", "pain",
         "dark", "lost", "fear", "cold", "time", "city", "river", "home",
         "rise", "shine", "fall", "alone", "glass", "stone", "wind", "sun")
GENRES = ("pop", "rock", "folk", "rap", "jazz")
THEMES = ("love", "loss", "hope", "city", "nature", "time")


def lyrics():
    lines = []
    for _ in range(RNG.randint(2, 5)):
        line = []
        for _ in range(RNG.randint(2, 6)):
            line.append(RNG.choice(WORDS))
        lines.append("+".join(line))
    return "/".join(lines)


scale = []
for index in range(1, 101):
    sid = "s%03d" % index
    genre = GENRES[(index + RNG.randint(0, 4)) % len(GENRES)]
    theme = THEMES[(index * 3 + RNG.randint(0, 5)) % len(THEMES)]
    fields = "id=%s title=T%d artist=A%d genre=%s bpm=%d theme=%s lyrics=%s" % (
        sid, index, index % 17, genre, RNG.randint(40, 220), theme, lyrics())
    scale.append("REGISTER " + fields)
for index in range(60):
    sid = "s%03d" % (index * 2 + 1)
    choice = index % 3
    if choice == 0:
        scale.append("UPDATE id=%s bpm=%d" % (sid, 41 + index * 3))
    elif choice == 1:
        scale.append("UPDATE id=%s theme=hope" % sid)
    else:
        scale.append("UPDATE id=%s lyrics=%s" % (sid, lyrics()))
for index in range(140):
    scale.append("ANALYZE id=s%03d" % (index * 3 % 100 + 1))
for index in range(150):
    if index % 3 == 0:
        scale.append("FILTER genre=%s" % GENRES[index % 5])
    elif index % 3 == 1:
        scale.append("FILTER theme=%s" % THEMES[index % 6])
    else:
        scale.append("FILTER min_words=%d max_words=%d" % (index % 18, index % 18 + 7))
for index in range(150):
    metrics = ("words", "tone", "rhyme", "repeat", "score")
    scale.append("LEADERBOARD by=%s top=%d" % (metrics[index % 5], index % 5 + 1))
scale.append("EXIT")
assert 500 <= len(scale) <= 800, len(scale)
add("19_stress_scale", "stress", "Six hundred deterministic mixed operations at scale.", scale)

churn = []
for index in range(1, 13):
    churn.append("REGISTER id=c%02d title=C%d artist=Churn genre=%s bpm=%d theme=%s lyrics=%s" % (
        index, index, GENRES[index % 5], 70 + index * 9, THEMES[index % 6], lyrics()))
for index in range(24):
    sid = "c%02d" % (index % 12 + 1)
    victim = "c%02d" % ((index + 3) % 12 + 1)
    churn.append("UPDATE id=%s bpm=%d" % (sid, 80 + (index * 7) % 140))
    churn.append("ANALYZE id=%s" % sid)
    churn.append("REMOVE id=%s" % victim)
    churn.append("ROLLBACK steps=2")
    churn.append("FILTER genre=%s" % GENRES[index % 5])
    churn.append("LEADERBOARD by=%s top=3" % ("score" if index % 2 else "repeat"))
churn.append("REMOVE id=c01")
churn.append("ROLLBACK steps=1")
churn.append("FILTER")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback/query cycles.", churn)

manifest = {"schema_version": "2.0", "task_id": "p120_lyric_analyzer",
            "default_timeout_ms": 2000, "float_tol": None, "cases": CASE_ROWS}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASE_ROWS))
