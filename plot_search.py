import os
import pandas as pd
import matplotlib.pyplot as plt

os.makedirs("plots", exist_ok=True)
df_bin = pd.read_csv("data/binary_search.csv")
df_int = pd.read_csv("data/interpolation_search.csv")

plt.figure(figsize=(8, 5))
plt.plot(df_bin.iloc[:, 0], df_bin.iloc[:, 1], marker='o', label="Binary Search")
plt.plot(df_int.iloc[:, 0], df_int.iloc[:, 1], marker='s', label="Interpolation Search")
plt.title("So sanh Binary Search va Interpolation Search")
plt.xlabel("Kich thuoc mang (n)")
plt.ylabel("Thoi gian (ms / us)")
plt.legend()
plt.grid(True, linestyle='--', alpha=0.6)
plt.tight_layout()
plt.savefig("plots/binary_vs_interpolation.png", dpi=300)
plt.close()
print("Da ve xong plots/binary_vs_interpolation.png!")
