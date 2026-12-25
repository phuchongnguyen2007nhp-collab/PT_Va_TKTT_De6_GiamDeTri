import os
import pandas as pd
import matplotlib.pyplot as plt

os.makedirs("plots", exist_ok=True)
df = pd.read_csv("data/insertion_sort.csv")

n = df["n"]

plt.figure(figsize=(8, 5))
plt.plot(n, df["random_ms"], marker="o", label="random")
plt.plot(n, df["reverse_ms"], marker="o", label="reverse")
plt.plot(n, df["sorted_ms"], marker="o", label="sorted")

# Vẽ chồng đường lý thuyết c * n^2 (căn theo trường hợp xấu nhất reverse)
n_max = n.max()
c = df["reverse_ms"].iloc[-1] / (n_max ** 2)
plt.plot(n, c * (n ** 2), linestyle="--", color="red", label="Ly thuyet: c * n^2")

plt.title("Thoi gian chay Insertion Sort theo kich thuoc mang n")
plt.xlabel("Kich thuoc mang (n)")
plt.ylabel("Thoi gian trung binh (ms)")
plt.legend()
plt.grid(True, linestyle="--", alpha=0.6)
plt.tight_layout()
plt.savefig("plots/insertion_sort.png", dpi=300)
plt.close()

print("Da ve xong plots/insertion_sort.png!")
