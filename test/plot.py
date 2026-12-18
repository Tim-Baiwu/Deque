import csv
import numpy as np
import matplotlib.pyplot as plt

from pathlib import Path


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


sizes = np.array(sizes, dtype=float)
bubble_times = np.array(bubble_times)
heap_times = np.array(heap_times)


def approximation(sizes, times):

    coefficients = times / (sizes ** 2)

    a = np.median(coefficients)

    x = np.linspace(0, max(sizes), 500)

    y = a * x ** 2

    return x, y


bubble_x, bubble_y = approximation(sizes, bubble_times)

heap_x, heap_y = approximation(sizes, heap_times)


def save_graph(title, image_name):

    plt.title(title, fontsize=16)

    plt.xlabel("Количество элементов", fontsize=12)
    plt.ylabel("Время выполнения, мс", fontsize=12)

    plt.xticks(range(0, int(max(sizes)) + 1, 1000))

    plt.xlim(left=0, right=max(sizes) + 250)
    plt.ylim(bottom=0)

    plt.grid(True, linestyle="--", alpha=0.5)

    plt.legend(fontsize=11)

    plt.tight_layout()

    plt.savefig(folder / image_name, dpi=300)



plt.figure(figsize=(12, 7))

plt.scatter(
    sizes,
    bubble_times,
    color="royalblue",
    marker="o",
    s=35,
    alpha=0.6,
    label="Bubble Sort — измерения"
)

plt.plot(
    bubble_x,
    bubble_y,
    color="royalblue",
    linewidth=2,
    label="Bubble Sort — аппроксимация"
)

plt.scatter(
    sizes,
    heap_times,
    color="crimson",
    marker="s",
    s=35,
    alpha=0.6,
    label="Heap Sort — измерения"
)

plt.plot(
    heap_x,
    heap_y,
    color="crimson",
    linewidth=2,
    label="Heap Sort — аппроксимация"
)

save_graph(
    "Сравнение времени выполнения сортировок",
    "comparison.png"
)


plt.figure(figsize=(12, 7))

plt.scatter(
    sizes,
    bubble_times,
    color="royalblue",
    marker="o",
    s=40,
    alpha=0.6,
    label="Экспериментальные данные"
)

plt.plot(
    bubble_x,
    bubble_y,
    color="royalblue",
    linewidth=2,
    label="Квадратичная аппроксимация"
)

save_graph(
    "Пузырьковая сортировка",
    "bubble_sort.png"
)


plt.figure(figsize=(12, 7))

plt.scatter(
    sizes,
    heap_times,
    color="crimson",
    marker="s",
    s=40,
    alpha=0.6,
    label="Экспериментальные данные"
)

plt.plot(
    heap_x,
    heap_y,
    color="crimson",
    linewidth=2,
    label="Квадратичная аппроксимация"
)

save_graph(
    "Пирамидальная сортировка",
    "heap_sort.png"
)


print("Графики успешно сохранены")

plt.show()