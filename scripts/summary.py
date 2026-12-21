"""Median and range for independent repeated measurements."""
import csv, json, math, statistics, sys
groups = {}
with open(sys.argv[1], encoding="utf-8-sig", newline="") as f:
    for row in csv.DictReader(f):
        key = tuple(row[k].strip() for k in ("size","variant","threads","cores"))
        run = int(row["repeat"])
        value = float(row["seconds"])
        times = groups.setdefault(key,{})
        if not all(key) or run < 1 or run in times or not math.isfinite(value) or value <= 0:
            raise ValueError(row)
        times[run] = value
if not groups:
    raise ValueError("Empty dataset")
out = []
for key, times in groups.items():
    if len(times) < 5:
        raise ValueError(("Need 5 repeats",key))
    values = list(times.values())
    out.append(dict(zip(("size","variant","threads","cores"),key),
                    n=len(values),median_s=statistics.median(values),
                    min_s=min(values),max_s=max(values)))
print(json.dumps(out,indent=2))
