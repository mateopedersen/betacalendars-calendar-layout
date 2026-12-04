"""Consume betacal without a shell or external dependencies."""
import json
import subprocess
import sys


def iso_week(binary, year, month, day):
    result = subprocess.run(
        [binary, "iso-week", "--year", str(year), "--month", str(month),
         "--day", str(day), "--format", "json"],
        check=True, capture_output=True, text=True, encoding="utf-8", timeout=10,
    )
    return json.loads(result.stdout)


if __name__ == "__main__":
    binary = sys.argv[1] if len(sys.argv) > 1 else "betacal"
    result = iso_week(binary, 2027, 1, 1)
    expected = {"date": "2027-01-01", "week_year": 2026, "week": 53, "iso_weekday": 5}
    if result != expected:
        raise RuntimeError(f"Unexpected result: {result!r}")
    print(json.dumps(result))
