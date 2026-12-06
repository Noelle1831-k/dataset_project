import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)
CASES.mkdir(parents=True, exist_ok=True)


def write_case(case_id, tag, description, text):
    if not text.endswith("\n"):
        text += "\n"
    path = CASES / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def scale_commands():
    docs = {i: ["alpha %d" % i, "beta", "  gamma", "", "delta"] for i in range(1, 7)}
    history = []
    commands = []
    for doc_id in range(1, 7):
        commands.append("OPEN %d Book%d" % (doc_id, doc_id))
    for step in range(620):
        op = step % 10
        live = [key for key in docs if docs[key]]
        if op == 0:
            doc_id = 1000 + step
            commands.append("OPEN %d Auto%d" % (doc_id, step))
            docs[doc_id] = []
        elif op in (1, 2, 8):
            if not docs:
                doc_id = 2000 + step
                docs[doc_id] = []
                commands.append("OPEN %d Refill" % doc_id)
            doc_id = RNG.choice(list(docs.keys()))
            lines = docs[doc_id]
            if op == 8:
                pos = len(lines)
            else:
                pos = RNG.randint(0, len(lines)) if lines else 0
            text = "line %d token" % step
            commands.append("WRITE %d %d %s" % (doc_id, pos, text))
            snap = (doc_id, list(lines) if doc_id in docs else None)
            history.append(snap)
            if pos < len(lines):
                lines[pos] = text
            else:
                lines.append(text)
        elif op == 3:
            if live:
                doc_id = RNG.choice(live)
                lines = docs[doc_id]
                pos = RNG.randint(0, len(lines) - 1)
                commands.append("ERASE %d %d" % (doc_id, pos))
                history.append((doc_id, list(lines)))
                del lines[pos]
            else:
                commands.append("OPEN 3000 Empty")
                docs[3000] = []
        elif op == 4:
            if live:
                doc_id = RNG.choice(live)
                commands.append("REPLACE %d 0 %d e E" % (doc_id, max(0, len(docs[doc_id]) - 1)))
                history.append((doc_id, list(docs[doc_id])))
                docs[doc_id] = [line.replace("e", "E") for line in docs[doc_id]]
        elif op == 5:
            if live:
                commands.append("SEARCH %d alpha" % RNG.choice(live))
            else:
                commands.append("STATS 1")
        elif op == 6:
            if live:
                commands.append("STATS %d" % RNG.choice(live))
            else:
                commands.append("RANK 2")
        elif op == 7:
            commands.append("RANK %d" % RNG.randint(1, 20))
        else:
            steps = RNG.randint(1, 3)
            commands.append("UNDO %d" % steps)
            for _ in range(steps):
                if not history:
                    break
                doc_id, before = history.pop()
                if before is None:
                    docs.pop(doc_id, None)
                else:
                    docs[doc_id] = before
    return commands


def churn_commands():
    docs = {i: ["seed", "  indented", "", "tail"] for i in range(1, 4)}
    history = []
    commands = ["OPEN 1 Draft", "OPEN 2 Notes", "OPEN 3 Code"]
    for step in range(420):
        arm = step % 11
        doc_id = 1 + (step % 3)
        if arm == 0:
            commands.append("OPEN 1 Again")
            commands.append("WRITE 1 0 recover_%d" % step)
        elif arm == 1:
            pos = RNG.randint(0, len(docs.get(doc_id, [])))
            commands.append("WRITE %d %d value_%d" % (doc_id, pos, step))
        elif arm == 2:
            commands.append("WRITE %d -1 negative" % doc_id)
            commands.append("WRITE %d 0 repaired_%d" % (doc_id, step))
        elif arm == 3:
            commands.append("ERASE %d 99" % doc_id)
        elif arm == 4:
            commands.append("REPLACE %d 0 99 a b" % doc_id)
        elif arm == 5:
            commands.append("SEARCH %d seed" % doc_id)
            commands.append("SEARCH 99 seed")
        elif arm == 6:
            commands.append("STATS %d" % doc_id)
        elif arm == 7:
            commands.append("RANK 0")
            commands.append("RANK 4")
        elif arm == 8:
            commands.append("UNDO 2")
        elif arm == 9:
            commands.append("OPEN 8%d Odd" % step)
            commands.append("BOGUS %d" % step)
        else:
            commands.append("WRITE %d 0 %s" % (doc_id, "token " * (step % 5)))
        if step % 17 == 0:
            commands.append("SEARCH 2 token")
    return commands


def main():
    cases = []
    cases.append(write_case(
        "01_smoke_basic", "smoke", "Open, edit, inspect and undo one document.",
        "OPEN 1 Notes\n"
        "WRITE 1 0 Hello world\n"
        "WRITE 1 1 Second line\n"
        "STATS 1\n"
        "SEARCH 1 world\n"
        "RANK 3\n"
        "UNDO 1\n"
        "STATS 1\n"
        "QUIT\n",
    ))
    cases.append(write_case(
        "02_smoke_workflow", "smoke", "Indentation preservation, search and replace.",
        "OPEN 2 Code\n"
        "WRITE 2 0     int main(void) {\n"
        "WRITE 2 1         return 0;\n"
        "WRITE 2 2     }\n"
        "SEARCH 2 main\n"
        "REPLACE 2 0 0 main run\n"
        "STATS 2\n",
    ))
    cases.append(write_case(
        "03_func_open_write", "functional", "Open several documents and overwrite or append lines.",
        "OPEN 10 Alpha\n"
        "OPEN 11 Beta\n"
        "OPEN 10 Duplicate\n"
        "WRITE 10 0 first\n"
        "WRITE 10 1 second\n"
        "WRITE 10 0 FIRST\n"
        "WRITE 10 3 third\n"
        "STATS 10\n"
        "STATS 11\n",
    ))
    cases.append(write_case(
        "04_func_insert_erase", "functional", "Append, middle deletion and boundary reuse.",
        "OPEN 4 Draft\n"
        "WRITE 4 0 zero\n"
        "WRITE 4 1 one\n"
        "WRITE 4 2 two\n"
        "ERASE 4 1\n"
        "WRITE 4 1 new_one\n"
        "WRITE 4 3 three\n"
        "ERASE 4 0\n"
        "STATS 4\n",
    ))
    cases.append(write_case(
        "05_func_replace_search", "functional", "Overlapping-looking needles are counted non-overlapping.",
        "OPEN 5 Text\n"
        "WRITE 5 0 aaaa\n"
        "WRITE 5 1 baab aa\n"
        "SEARCH 5 aa\n"
        "REPLACE 5 0 1 aa Z\n"
        "SEARCH 5 aa\n"
        "STATS 5\n",
    ))
    cases.append(write_case(
        "06_func_undo_basic", "functional", "Undo a write and then undo the document creation.",
        "OPEN 6 Tmp\n"
        "WRITE 6 0 transient\n"
        "UNDO 1\n"
        "STATS 6\n"
        "UNDO 1\n"
        "RANK 5\n"
        "STATS 6\n"
        "UNDO 1\n",
    ))
    cases.append(write_case(
        "07_func_ranking_ties", "functional", "Scores tie and ids break the ordering.",
        "OPEN 3 Same\n"
        "OPEN 1 Same\n"
        "OPEN 2 Same\n"
        "WRITE 1 0 abc\n"
        "WRITE 2 0 abc\n"
        "WRITE 3 0 abc\n"
        "RANK 10\n"
        "WRITE 2 1 longer line here\n"
        "RANK 2\n",
    ))
    cases.append(write_case(
        "08_func_stats_aggregates", "functional", "Whitespace, words, indentation and empty lines.",
        "OPEN 8 Report\n"
        "WRITE 8 0 one two three\n"
        "WRITE 8 1   four five\n"
        "WRITE 8 2 \n"
        "WRITE 8 3 \t six\n"
        "STATS 8\n"
        "RANK 3\n",
    ))
    cases.append(write_case(
        "09_func_cross_command", "functional", "Replace, search, stats and undo share state.",
        "OPEN 9 State\n"
        "WRITE 9 0 red red blue\n"
        "WRITE 9 1 blue red\n"
        "REPLACE 9 0 1 red green\n"
        "SEARCH 9 red\n"
        "STATS 9\n"
        "UNDO 1\n"
        "SEARCH 9 red\n"
        "STATS 9\n",
    ))
    cases.append(write_case(
        "10_func_replace_ranges", "functional", "Inclusive ranges limit which lines change.",
        "OPEN 12 Range\n"
        "WRITE 12 0 aa aa\n"
        "WRITE 12 1 aa aa\n"
        "WRITE 12 2 aa aa\n"
        "REPLACE 12 1 1 aa bb\n"
        "SEARCH 12 aa\n"
        "REPLACE 12 0 2 aa c\n"
        "SEARCH 12 c\n"
        "STATS 12\n",
    ))
    cases.append(write_case(
        "11_edge_empty", "boundary", "Whitespace and empty input produce no output.",
        "   \n\t\n\n",
    ))
    cases.append(write_case(
        "12_edge_thresholds", "boundary", "Positions equal to, above and below line count.",
        "OPEN 1 Edge\n"
        "WRITE 1 0 a\n"
        "WRITE 1 1 b\n"
        "WRITE 1 2 c\n"
        "WRITE 1 3 \n"
        "WRITE 1 4 x\n"
        "ERASE 1 0\n"
        "ERASE 1 3\n"
        "REPLACE 1 0 2 b B\n"
        "REPLACE 1 0 99 b B\n"
        "UNDO 2\n"
        "STATS 1\n",
    ))
    cases.append(write_case(
        "13_edge_zero_neg_extremes", "boundary", "Zero, negative, huge and empty values are rejected.",
        "OPEN 0 Zero\n"
        "OPEN -1 Neg\n"
        "OPEN 2147483648 Huge\n"
        "OPEN 2147483647 Max\n"
        "WRITE 2147483647 -1 x\n"
        "WRITE 2147483647 0 \n"
        "ERASE 2147483647 0\n"
        "RANK 0\n"
        "UNDO 0\n"
        "SEARCH 2147483647 absent\n"
        "STATS 2147483647\n",
    ))
    cases.append(write_case(
        "14_edge_single_and_ties", "boundary", "Single-line documents and equal scores.",
        "OPEN 20 A\n"
        "OPEN 10 B\n"
        "OPEN 30 C\n"
        "WRITE 20 0 x\n"
        "WRITE 10 0 x\n"
        "WRITE 30 0 x\n"
        "RANK 2\n"
        "ERASE 20 0\n"
        "STATS 20\n"
        "RANK 1\n",
    ))
    cases.append(write_case(
        "15_cf_early_exits", "control_flow", "QUIT stops the stream before trailing commands.",
        "OPEN 1 Early\n"
        "WRITE 1 0 keep\n"
        "SEARCH 1 keep\n"
        "QUIT\n"
        "OPEN 2 Late\n"
        "WRITE 2 0 ignored\n"
        "STATS 2\n",
    ))
    cases.append(write_case(
        "16_cf_loop_continue_break", "control_flow", "Repeated scanning and replacement exercise loops.",
        "OPEN 7 Loop\n"
        "WRITE 7 0 abababab\n"
        "WRITE 7 1 aaaaaa\n"
        "SEARCH 7 ab\n"
        "REPLACE 7 0 0 ab X\n"
        "SEARCH 7 ab\n"
        "REPLACE 7 1 1 a aaa\n"
        "SEARCH 7 a\n"
        "STATS 7\n"
        "UNDO 1\n"
        "SEARCH 7 a\n",
    ))
    cases.append(write_case(
        "17_err_syntax_args", "error_handling", "Malformed commands and arity errors recover cleanly.",
        "BOGUS\n"
        "OPEN\n"
        "OPEN 1\n"
        "OPEN x Title\n"
        "WRITE 1\n"
        "WRITE 1 x text\n"
        "ERASE 1\n"
        "REPLACE 1 0\n"
        "SEARCH 1\n"
        "STATS\n"
        "RANK\n"
        "UNDO\n"
        "OPEN 1 Good\n"
        "WRITE 1 0 ok\n"
        "STATS 1\n"
        "QUIT now\n"
        "STATS 1\n",
    ))
    cases.append(write_case(
        "18_err_domain_recovery", "error_handling", "Domain errors are followed by successful recovery.",
        "OPEN 2 Doc\n"
        "OPEN 2 Again\n"
        "WRITE 99 0 no\n"
        "WRITE 2 9 far\n"
        "ERASE 2 0\n"
        "REPLACE 2 3 1 x y\n"
        "REPLACE 2 0 0 z q\n"
        "RANK 0\n"
        "UNDO 1\n"
        "UNDO 1\n"
        "UNDO 1\n"
        "UNDO 1\n"
        "OPEN 3 Recovery\n"
        "WRITE 3 0 alpha beta\n"
        "SEARCH 3 beta\n"
        "STATS 3\n"
        "RANK 2\n",
    ))
    cases.append(write_case(
        "19_stress_scale", "stress", "620 deterministic happy-path operations over a growing workspace.",
        "\n".join(scale_commands()) + "\n",
    ))
    cases.append(write_case(
        "20_stress_adversarial_churn", "stress", "Interleaved mutations, undo, queries and malformed commands.",
        "\n".join(churn_commands()) + "\n",
    ))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p098_notepad_plus",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
