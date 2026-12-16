import csv
from pathlib import Path
import matplotlib.pyplot as plt


folder = Path(__file__).resolve().parent
filename = folder / "benchmark.csv"


sizes = []
bubble_times = []
heap_times = []


if not filename.exists():
    print("Файл benchmark.csv не найден")
    raise SystemExit(1)


with open(filename, "r", encoding="utf-8-sig", newline="") as file:
    reader = csv.DictReader(file)

    for row in reader:
        sizes.append(int(row["n"]))
        bubble_times.append(float(row["bubble_ms"]))
        heap_times.append(float(row["heap_ms"]))


if len(sizes) == 0:
    print("Файл не содержит результатов измерений")
    raise SystemExit(1)


def save_graph(title, image_name):
    plt.title(title, fontsize=16)

    plt.xlabel("Количество элементов", fontsize=12)
    plt.ylabel("Среднее время выполнения, мс", fontsize=12)

    plt.xticks(range(0, max(sizes) + 1, 1000))

    plt.xlim(left=0, right=max(sizes) + 250)
    plt.ylim(bottom=0)

    plt.grid(True, linestyle="--", alpha=0.5)
    plt.legend(fontsize=11)

    plt.tight_layout()

    plt.savefig(folder / image_name, dpi=300)

plt.figure(figsize=(12, 7))

plt.plot(
    sizes,
    bubble_times,
    color="royalblue",
    marker="o",
    markersize=3,
    linewidth=1.5,
    label="Пузырьковая сортировка"
)

plt.plot(
    sizes,
    heap_times,
    color="crimson",
    marker="s",
    markersize=3,
    linewidth=1.5,
    label="Пирамидальная сортировка"
)

save_graph(
    "Сравнение времени выполнения сортировок",
    "comparison.png"
)

plt.figure(figsize=(12, 7))

plt.plot(
    sizes,
    bubble_times,
    color="royalblue",
    marker="o",
    markersize=5,
    linewidth=2,
    label="Bubble Sort"
)

save_graph(
    "Пузырьковая сортировка",
    "bubble_sort.png"
)

plt.figure(figsize=(12, 7))

plt.plot(
    sizes,
    heap_times,
    color="crimson",
    marker="s",
    markersize=5,
    linewidth=2,
    label="Heap Sort"
)

save_graph(
    "Пирамидальная сортировка",
    "heap_sort.png"
)

print("Графики успешно сохранены")

plt.show()