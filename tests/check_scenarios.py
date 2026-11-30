import difflib
from pathlib import Path
import subprocess
import sys


def checkpoint(event, x=1, y=1, keys=0, steps=0,
               key_present=True, door_open=False, status="RUNNING"):
    return (event, x, y, keys, steps, key_present, door_open, status)


def render_state(state):
    _, x, y, keys, steps, key_present, door_open, status = state
    rows = [
        "###########",
        "#...#....E#",
        "#.#.#.###.#",
        "#.#.......#",
        "#.###.###.#",
        "#.....#...#",
        "###########",
    ]
    if key_present:
        rows[5] = "#K....#...#"
    if not door_open:
        rows[3] = "#.#..D....#"
    rows[y] = rows[y][:x] + "P" + rows[y][x + 1:]
    return "\n".join(["MAP", *rows, f"KEYS {keys}", f"STEPS {steps}",
                      f"STATUS {status}"]) + "\n"


def expected_output(states):
    output = "MAZE_ESCAPE\n" + render_state(checkpoint("")) + "COMMAND\n"
    for state in states:
        output += f"EVENT {state[0]}\n" + render_state(state)
        if state[-1] == "RUNNING":
            output += "COMMAND\n"
    return output


def commands(*values):
    return ("\n".join(values) + "\n").encode("ascii")


def main():
    if len(sys.argv) != 2:
        print("Usage: python3 tests/check_scenarios.py ./maze_escape")
        return 2

    executable = Path(sys.argv[1]).resolve()
    root = Path(__file__).resolve().parent.parent
    key_route = [
        checkpoint("MOVED", 1, 2, 0, 1),
        checkpoint("MOVED", 1, 3, 0, 2),
        checkpoint("MOVED", 1, 4, 0, 3),
        checkpoint("KEY_COLLECTED", 1, 5, 1, 4, False),
    ]
    door_route = key_route + [
        checkpoint("MOVED", 2, 5, 1, 5, False),
        checkpoint("MOVED", 3, 5, 1, 6, False),
        checkpoint("MOVED", 4, 5, 1, 7, False),
        checkpoint("MOVED", 5, 5, 1, 8, False),
        checkpoint("MOVED", 5, 4, 1, 9, False),
        checkpoint("DOOR_OPENED", 5, 3, 0, 10, False, True),
    ]
    win_route = door_route + [
        checkpoint("MOVED", 5, 2, 0, 11, False, True),
        checkpoint("MOVED", 5, 1, 0, 12, False, True),
        checkpoint("MOVED", 6, 1, 0, 13, False, True),
        checkpoint("MOVED", 7, 1, 0, 14, False, True),
        checkpoint("MOVED", 8, 1, 0, 15, False, True),
        checkpoint("WON", 9, 1, 0, 16, False, True, "WON"),
    ]
    assert expected_output(win_route).endswith(
        "EVENT WON\nMAP\n###########\n#...#....P#\n#.#.#.###.#\n"
        "#.#.......#\n#.###.###.#\n#.....#...#\n###########\n"
        "KEYS 0\nSTEPS 16\nSTATUS WON\n")

    win_input = (root / "win.txt").read_bytes()
    if win_input != commands(*("S" * 4 + "D" * 4 + "W" * 4 + "D" * 4)):
        raise AssertionError("win.txt does not match scenario 9")

    cases = [
        ("01 quit ignores remaining input", commands("Q", "D"),
         [checkpoint("QUIT", status="QUIT")]),
        ("02 walls do not count as steps", commands("W", "A", "Q"),
         [checkpoint("BLOCKED"), checkpoint("BLOCKED"),
          checkpoint("QUIT", status="QUIT")]),
        ("03 CRLF input", b"D\r\nQ\r\n",
         [checkpoint("MOVED", 2, 1, 0, 1),
          checkpoint("QUIT", 2, 1, 0, 1, status="QUIT")]),
        ("04 invalid commands and spaces", commands("X", "", "DD", " D", "D ", "Q"),
         [checkpoint("INVALID_COMMAND")] * 5
         + [checkpoint("QUIT", status="QUIT")]),
        ("05 lowercase and key", commands("s", "s", "s", "s", "q"),
         key_route + [checkpoint("QUIT", 1, 5, 1, 4, False, status="QUIT")]),
        ("06 key cannot be collected twice", commands(*("S" * 4 + "WSQ")),
         key_route + [checkpoint("MOVED", 1, 4, 1, 5, False),
                      checkpoint("MOVED", 1, 5, 1, 6, False),
                      checkpoint("QUIT", 1, 5, 1, 6, False, status="QUIT")]),
        ("07 locked door", commands("D", "D", "S", "S", "D", "D", "Q"),
         [checkpoint("MOVED", 2, 1, 0, 1),
          checkpoint("MOVED", 3, 1, 0, 2),
          checkpoint("MOVED", 3, 2, 0, 3),
          checkpoint("MOVED", 3, 3, 0, 4),
          checkpoint("MOVED", 4, 3, 0, 5),
          checkpoint("LOCKED", 4, 3, 0, 5),
          checkpoint("QUIT", 4, 3, 0, 5, status="QUIT")]),
        ("08 open door and pass again", commands(*("S" * 4 + "D" * 4 + "WWSWQ")),
         door_route + [checkpoint("MOVED", 5, 4, 0, 11, False, True),
                       checkpoint("MOVED", 5, 3, 0, 12, False, True),
                       checkpoint("QUIT", 5, 3, 0, 12, False, True, "QUIT")]),
        ("09 victory using win.txt", win_input, win_route),
        ("10 empty input", b"", [checkpoint("INPUT_END", status="QUIT")]),
        ("11 final command without LF", b"D",
         [checkpoint("MOVED", 2, 1, 0, 1),
          checkpoint("INPUT_END", 2, 1, 0, 1, status="QUIT")]),
        ("extra empty line then EOF", b"\n",
         [checkpoint("INVALID_COMMAND"), checkpoint("INPUT_END", status="QUIT")]),
        ("extra invalid final line", b"DD",
         [checkpoint("INVALID_COMMAND"), checkpoint("INPUT_END", status="QUIT")]),
        ("extra quit without LF", b"q", [checkpoint("QUIT", status="QUIT")]),
        ("extra standalone CR is invalid", b"D\r",
         [checkpoint("INVALID_COMMAND"), checkpoint("INPUT_END", status="QUIT")]),
        ("extra whitespace and binary characters", b"\t\nD\t\n \n1\nW W\nD\x00\nQ\n",
         [checkpoint("INVALID_COMMAND")] * 6
         + [checkpoint("QUIT", status="QUIT")]),
        ("extra only CRLF then EOF", b"\r\n",
         [checkpoint("INVALID_COMMAND"), checkpoint("INPUT_END", status="QUIT")]),
        ("extra CR before CRLF is preserved", b"D\r\r\nQ\n",
         [checkpoint("INVALID_COMMAND"), checkpoint("QUIT", status="QUIT")]),
        ("extra mixed case and line endings", b"d\r\na\nw\r\nq",
         [checkpoint("MOVED", 2, 1, 0, 1), checkpoint("MOVED", 1, 1, 0, 2),
          checkpoint("BLOCKED", 1, 1, 0, 2),
          checkpoint("QUIT", 1, 1, 0, 2, status="QUIT")]),
        ("extra victory ignores trailing commands", win_input + b"Q\nX\n", win_route),
        ("extra EOF preserves collected key", commands(*("S" * 4)),
         key_route + [checkpoint("INPUT_END", 1, 5, 1, 4, False, status="QUIT")]),
        ("extra EOF preserves opened door", commands(*("S" * 4 + "D" * 4 + "WW")),
         door_route + [checkpoint("INPUT_END", 5, 3, 0, 10, False, True, "QUIT")]),
    ]

    failures = 0
    for name, input_bytes, states in cases:
        result = subprocess.run([str(executable)], input=input_bytes,
                                capture_output=True, timeout=5, check=False)
        actual = result.stdout.decode("ascii").replace("\r\n", "\n")
        expected = expected_output(states)
        if result.returncode == 0 and result.stderr == b"" and actual == expected:
            print(f"PASS {name}")
        else:
            failures += 1
            print(f"FAIL {name}; exit={result.returncode}")
            if result.stderr:
                print(result.stderr.decode("utf-8", errors="replace"))
            print("".join(difflib.unified_diff(
                expected.splitlines(keepends=True), actual.splitlines(keepends=True),
                fromfile="expected", tofile="actual")))

    print(f"{len(cases) - failures}/{len(cases)} passed")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
