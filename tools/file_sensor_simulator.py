#!/usr/bin/env python3
import argparse
import math
import pathlib
import time


def main() -> int:
    parser = argparse.ArgumentParser(description="Write changing numeric samples to a file sensor.")
    parser.add_argument("--path", default="/tmp/telemetry-demo-sensor.txt")
    parser.add_argument("--interval", type=float, default=1.0)
    parser.add_argument("--samples", type=int, default=30)
    args = parser.parse_args()

    output = pathlib.Path(args.path)
    output.parent.mkdir(parents=True, exist_ok=True)

    for index in range(args.samples):
        value = 22.0 + math.sin(index / 4.0) * 1.5
        output.write_text(f"{value:.3f}\n", encoding="utf-8")
        print(f"{output}: {value:.3f}")
        time.sleep(args.interval)

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
