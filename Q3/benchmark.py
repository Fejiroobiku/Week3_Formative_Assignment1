# benchmark.py
import time
import random
import numpy as np
import faststats   # our C extension

N = 20_000_000   # adjust depending on your machine

print(f"\nBenchmark — array size = {N:,} double elements\n")

data_list = [random.gauss(50.0, 10.0) for _ in range(N)]
data_np   = np.array(data_list, dtype=np.float64)

# ────────────────────────────────────────
t0 = time.perf_counter()
m1, v1 = sum(data_list)/N, np.var(data_list, ddof=1)
t_list = time.perf_counter() - t0
print(f"list + sum / manual var     {t_list:8.4f} s    {m1:9.4f}  {v1:9.4f}")

# ────────────────────────────────────────
t0 = time.perf_counter()
m2 = np.mean(data_np)
v2 = np.var(data_np, ddof=1)
t_np = time.perf_counter() - t0
print(f"NumPy (vectorized)          {t_np:8.4f} s    {m2:9.4f}  {v2:9.4f}")

# ────────────────────────────────────────
t0 = time.perf_counter()
m3, v3 = faststats.mean_variance(data_np)
t_c = time.perf_counter() - t0
print(f"C extension (faststats)     {t_c:8.4f} s    {m3:9.4f}  {v3:9.4f}")