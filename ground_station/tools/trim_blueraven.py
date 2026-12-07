#!/usr/bin/env python3
"""Make the small Blue Raven test files in test_data/ from the full exports.

The Blue Raven's own export is ~23 MB: dozens of columns, and the high-rate file
is 500 rows per second. The replay sender only uses a few columns and only sends
30 updates per second, so this keeps:

  Primary_highrate.csv  the 11 columns the replay reads, every 5th row (100 rows/s)
  Primary_lowrate.csv   the 12 columns the replay reads, every row (50 rows/s,
                        so flight-event times stay exact)

Values are copied as text, unchanged. The first and last rows are always kept,
so the flight starts and ends at the same times. Result: ~3.5 MB.

Usage (from ground_station/):
  python3 tools/trim_blueraven.py FOLDER_WITH_FULL_CSVS test_data
"""

import csv
import sys
from pathlib import Path

HIGHRATE_COLUMNS = [
    "Flight_Time_(s)",
    "Gyro_X", "Gyro_Y", "Gyro_Z",
    "Accel_X", "Accel_Y", "Accel_Z",
    "Quat_1", "Quat_2", "Quat_3", "Quat_4",
]
HIGHRATE_KEEP_EVERY = 5  # 500 rows/s -> 100 rows/s

LOWRATE_COLUMNS = [
    "Flight_Time_(s)",
    "Baro_Press_(atm)", "Temperature_(F)",
    "Baro_Altitude_AGL_(feet)", "Baro_Altitude_ASL_(feet)",
    "Velocity_Up", "Batt_Volts",
    # 0/1 flags the replay turns into flight events
    "Liftoff", "Burnout_Coast", "Apogee", "Apo_fired", "Main_fired",
]
LOWRATE_KEEP_EVERY = 1


def trim(src: Path, dst: Path, columns: list[str], keep_every: int) -> None:
    with src.open(newline="") as f:
        rows = list(csv.reader(f))
    header, data = rows[0], rows[1:]

    missing = [c for c in columns if c not in header]
    if missing:
        sys.exit(f"{src}: missing columns {missing}")
    # First matching header wins, the same as the C++ CsvTable.
    indexes = [header.index(c) for c in columns]

    kept = [row for i, row in enumerate(data)
            if i % keep_every == 0 or i == len(data) - 1]

    with dst.open("w", newline="") as f:
        writer = csv.writer(f, lineterminator="\n")
        writer.writerow(columns)
        for row in kept:
            writer.writerow([row[i] for i in indexes])

    print(f"{dst}: {len(kept)} of {len(data)} rows, {len(columns)} of {len(header)} columns, "
          f"{src.stat().st_size / 1e6:.1f} MB -> {dst.stat().st_size / 1e6:.1f} MB")


def main() -> None:
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    src_dir, dst_dir = Path(sys.argv[1]), Path(sys.argv[2])
    if src_dir.resolve() == dst_dir.resolve():
        sys.exit("Write to a different folder than the full files, so they aren't overwritten.")
    dst_dir.mkdir(parents=True, exist_ok=True)
    trim(src_dir / "Primary_highrate.csv", dst_dir / "Primary_highrate.csv",
         HIGHRATE_COLUMNS, HIGHRATE_KEEP_EVERY)
    trim(src_dir / "Primary_lowrate.csv", dst_dir / "Primary_lowrate.csv",
         LOWRATE_COLUMNS, LOWRATE_KEEP_EVERY)


if __name__ == "__main__":
    main()
