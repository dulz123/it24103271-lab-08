#!/usr/bin/env python3
"""Run measured MPI benchmarks and write CSV plus time/speedup plots."""
import csv
import re
import subprocess
from pathlib import Path
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
ROOT = Path(__file__).resolve().parent
OUT = ROOT / 'results'
OUT.mkdir(exist_ok=True)
for name in ('sum', 'pi'):
    rows = []
    for processes in (1, 2, 4, 8):
        result = subprocess.run(['mpirun', '-np', str(processes), str(ROOT / 'build' / name)], check=True, capture_output=True, text=True)
        match = re.search(r'seconds=([\d.eE+-]+)', result.stdout)
        if not match:
            raise RuntimeError(result.stdout)
        rows.append((processes, float(match.group(1))))
        print(name, processes, result.stdout.strip())
    with (OUT / f'{name}.csv').open('w', newline='') as f:
        writer = csv.writer(f)
        writer.writerow(('processes', 'seconds', 'speedup'))
        writer.writerows((p, t, rows[0][1] / t) for p, t in rows)
    for suffix, values, ylabel in [('time', [t for _, t in rows], 'Time (seconds)'), ('speedup', [rows[0][1] / t for _, t in rows], 'Speedup (T1 / Tp)')]:
        plt.figure(figsize=(6, 4))
        plt.plot([p for p, _ in rows], values, marker='o')
        plt.xticks([p for p, _ in rows])
        plt.xlabel('MPI processes')
        plt.ylabel(ylabel)
        plt.title(f'{name}: {ylabel}')
        plt.grid(True)
        plt.tight_layout()
        plt.savefig(OUT / f'{name}_{suffix}.png', dpi=160)
        plt.close()
