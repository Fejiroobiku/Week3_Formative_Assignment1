# stats.py
import time
import random
import statistics   # we'll also compare with built-in

def compute_stats_python(data):
    """Pure Python: mean + sample variance (ddof=1)"""
    n = len(data)
    if n <= 1:
        return 0.0, 0.0
    
    mean = sum(data) / n
    
    variance = 0.0
    for x in data:
        variance += (x - mean) ** 2
    variance /= (n - 1)   # sample variance
    
    return mean, variance


def benchmark():
    # Generate large test data (same for all versions)
    N = 10_000_000
    data = [random.gauss(100.0, 15.0) for _ in range(N)]
    
    print(f"Array size: {N:,} elements\n")
    
    # Pure Python loop
    t0 = time.perf_counter()
    mean_py, var_py = compute_stats_python(data)
    t_py = time.perf_counter() - t0
    
    # statistics module (still pure Python)
    t0 = time.perf_counter()
    mean_st = statistics.mean(data)
    var_st  = statistics.variance(data)
    t_st = time.perf_counter() - t0
    
    print(f"Pure Python (manual loop) : {t_py:8.4f} s   mean={mean_py:8.4f}  var={var_py:8.4f}")
    print(f"statistics module          : {t_st:8.4f} s   mean={mean_st:8.4f}  var={var_st:8.4f}")
    
    return data, mean_py, var_py


if __name__ == "__main__":
    benchmark()