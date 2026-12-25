import os
import math
import pandas as pd
import matplotlib.pyplot as plt

os.makedirs("plots", exist_ok=True)
df = pd.read_csv("data/quickselect.csv")

n = df.iloc[:, 0]

plt.figure(figsize=(8, 5))

# Tự động vẽ các cột thời gian (bỏ qua cột chữ nếu có)
numeric_cols = ["quickselect_us", "sort_select_us"]

for col in numeric_cols:
    plt.plot(n, df[col], marker="o", label=col)

# Vẽ chồng đường lý thuyết c * n (Quickselect) và c * n log(n) (Sort)
n_max = n.max()
if len(numeric_cols) >= 1:
    y_min_end = min(df[col].iloc[-1] for col in numeric_cols)
    y_max_end = max(df[col].iloc[-1] for col in numeric_cols)

    c_n = y_min_end / n_max
    plt.plot(n, c_n * n, linestyle="--", color="green", label="Ly thuyet: c * n")

    c_nlogn = y_max_end / (n_max * math.log2(n_max))
    plt.plot(
        n,
        [c_nlogn * x * math.log2(x) for x in n],
        linestyle="--",
        color="red",
        label="Ly thuyet: c * n log n"
    )

plt.xscale("log")
plt.title("So sanh Quickselect va Sort roi lay phan tu thu k")
plt.xlabel("Kich thuoc mang (n) - thang log")
plt.ylabel("Thoi gian trung binh")
plt.legend()
plt.grid(True, linestyle="--", alpha=0.6)
plt.tight_layout()
plt.savefig("plots/quickselect_vs_sort.png", dpi=300)
plt.close()

print("Da ve xong plots/quickselect_vs_sort.png!")
