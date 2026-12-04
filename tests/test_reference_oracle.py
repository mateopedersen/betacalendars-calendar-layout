"""Cross-check native calendar output against Python's independent date implementation."""
import calendar
import csv
import datetime as dt
import json
import subprocess
import sys

probe, cli = sys.argv[1:3]
result = subprocess.run([probe], check=True, capture_output=True, text=True,
                        encoding="ascii", timeout=90)
rows = iter(csv.reader(result.stdout.splitlines()))
count = 0
for year in [1, 100, 400, 1582, 1900, 9999, *range(2000, 2400)]:
    for month in range(1, 13):
        for day in range(1, calendar.monthrange(year, month)[1] + 1):
            date = dt.date(year, month, day)
            ordinal = date.toordinal()
            iso = tuple(date.isocalendar())
            expected = (year, month, day, ordinal - 1, date.weekday(),
                        *iso, ordinal + 1721425, year, month, day, year, month, day)
            row = next(rows, None)
            if row is None or tuple(map(int, row)) != expected:
                raise AssertionError(f"{date}: expected {expected}, got {row}")
            count += 1
if next(rows, None) is not None:
    raise AssertionError("Unexpected extra dates")
print(f"Independent datetime oracle: {count} dates matched")

names = ["monday", "tuesday", "wednesday", "thursday", "friday", "saturday", "sunday"]
grid_count = 0
for year, month in [(1, 1), (1900, 2), (2000, 2), (2026, 12), (2027, 1), (2027, 2), (9999, 12)]:
    for start, name in enumerate(names):
        days = calendar.monthrange(year, month)[1]
        first = dt.date(year, month, 1)
        leading = (first.weekday() - start) % 7
        natural_rows = (leading + days + 6) // 7
        for mode in ("natural", "fixed"):
            completed = subprocess.run(
                [cli, "month", "--year", str(year), "--month", str(month),
                 "--week-start", name, "--grid", mode, "--format", "json"],
                check=True, capture_output=True, text=True, timeout=10)
            grid = json.loads(completed.stdout)
            expected_rows = natural_rows if mode == "natural" else 6
            assert grid["rows"] == expected_rows and len(grid["cells"]) == expected_rows * 7
            for i, cell in enumerate(grid["cells"]):
                ordinal = first.toordinal() + i - leading
                if 1 <= ordinal <= dt.date.max.toordinal():
                    d = dt.date.fromordinal(ordinal)
                    expected_date = {"year": d.year, "month": d.month, "day": d.day}
                    relation = ("current_month" if d.month == month and d.year == year
                                else "previous_month" if ordinal < first.toordinal()
                                else "next_month")
                else:
                    expected_date, relation = None, "empty"
                expected = {"row": i // 7 + 1, "column": i % 7 + 1,
                            "weekday": names[(start + i) % 7].capitalize(),
                            "date": expected_date, "relation": relation}
                if cell != expected:
                    raise AssertionError(f"{year}-{month}, {name}, {mode}, cell {i}: {cell} != {expected}")
            grid_count += 1
print(f"Independent calendar oracle: {grid_count} complete grids matched")
