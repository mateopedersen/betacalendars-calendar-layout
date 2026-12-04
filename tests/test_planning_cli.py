"""End-to-end recurrence and ICS export checks, using only Python stdlib."""
import json
import pathlib
import subprocess
import sys
import tempfile

binary = str(pathlib.Path(sys.argv[1]).resolve())


def run(*args, check=True):
    return subprocess.run([binary, *args], check=check, capture_output=True, timeout=30)


base = ["--start", "2027-01-31", "--frequency", "monthly", "--periods", "4"]
expected = ["2027-01-31", "2027-02-28", "2027-03-31", "2027-04-30"]
assert json.loads(run("recurrence", *base, "--missing", "clamp", "--format", "json").stdout) == {"dates": expected}
assert run("recurrence", *base, "--format", "csv").stdout.decode().splitlines() == ["date", "2027-01-31", "2027-03-31"]
assert run("recurrence", "--start", "2027-02-29", check=False).returncode != 0
assert run("recurrence", *base, "--typo", "1", check=False).returncode != 0
assert run("recurrence", "--start", "9999-12-31", "--periods", "2", check=False).returncode != 0
with tempfile.TemporaryDirectory() as directory:
    path = pathlib.Path(directory) / "events.ics"
    options = ["export-ics", *base, "--missing", "clamp", "--duration", "2",
               "--uid-prefix", "test@example.org", "--summary", "Planning, review; notes",
               "--description", "line 1\nBEGIN:VEVENT", "--stamp", "2026-12-04T12:00:00Z",
               "--output", str(path)]
    run(*options)
    data = path.read_bytes()
    lines = data.split(b"\r\n")
    assert all(len(line) <= 75 for line in lines)
    assert b"\n" not in data.replace(b"\r\n", b"")
    assert lines.count(b"BEGIN:VEVENT") == 4
    assert lines.count(b"END:VEVENT") == 4
    assert b"DTSTAMP:20261204T120000Z" in lines
    assert b"DTSTART;VALUE=DATE:20270131" in lines
    assert b"DTEND;VALUE=DATE:20270202" in lines
    assert b"DTSTART;VALUE=DATE:20270228" in lines
    assert b"DTEND;VALUE=DATE:20270302" in lines
    assert b"SUMMARY:Planning\\, review\\; notes" in lines
    assert b"DESCRIPTION:line 1\\nBEGIN:VEVENT" in lines
    assert len({line for line in lines if line.startswith(b"UID:")}) == 4
    run(*options)
    assert path.read_bytes() == data
    invalid = options.copy()
    invalid[invalid.index("--stamp") + 1] = "2026-12-04T24:00:00Z"
    assert run(*invalid, check=False).returncode != 0
    assert path.read_bytes() == data
    single = pathlib.Path(directory) / "single.ics"
    run("export-ics", "--start", "2027-01-01", "--uid-prefix", "single@example.org",
        "--summary", "Single", "--stamp", "2026-12-04T00:00:00Z", "--output", str(single))
    assert single.read_bytes().count(b"BEGIN:VEVENT\r\n") == 1
print("Recurrence and iCalendar CLI integration checks passed")
