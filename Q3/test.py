import numpy as np
import faststats

arr = np.array([1.0, 2.0, 3.0, 4.0, 5.0])
mean, var = faststats.mean_variance(arr)
print(f"Mean: {mean:.2f}, Sample variance: {var:.2f}")