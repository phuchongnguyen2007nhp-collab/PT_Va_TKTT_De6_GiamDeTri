import os
import math
import pandas as pd
import matplotlib.pyplot as plt

os.makedirs("plots", exist_ok=True)
df_bin = pd.read_csv("data/binary_search.csv")
df_int = pd.read_csv("data/interpolation_search.csv")

# Lấy cột đầu tiên là n, cột số cuối cùng (hoặc cột time) là thời gian
n_bin = df_bin.iloc[:, 0]
t_bin = df_bin.iloc[:, 1]
n_int = df_int.iloc[:, 0]
t_int = df_int.iloc[:, 1]

plt.figure(figsize=(8, 5))

plt.plot(n_bin, t_bin, marker="o", label="Binary Search")
plt.plot(n_int, t_int, marker="o", label="Interpolation Search")

# Vẽ chồng đường lý thuyết c * log2(n) cho Binary Search
c = t_bin.iloc[-1] / math.log2(n_bin.iloc[-1])
plt.plot(
    n_bin,
    [c * math.log2(x) for x in n_bin],
    linestyle="--",
    color="red",
    label="Ly thuyet: c * log(n)"
)

plt.xscale("log")
plt.title("So sanh Binary Search va Interpolation Search")
plt.xlabel("Kich thuoc mang (n) - thang log")
plt.ylabel("Thoi gian trung binh")
plt.legend()
plt.grid(True, linestyle="--", alpha=0.6)
plt.tight_layout()
plt.savefig("plots/binary_vs_interpolation.png", dpi=300)
plt.close()

print("Da ve xong plots/binary_vs_interpolation.png!")
