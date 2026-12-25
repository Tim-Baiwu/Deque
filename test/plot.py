import csv
import numpy as np
import matplotlib.pyplot as plt

from pathlib import Path


folder = Path(__file__).resolve().parent
filename = folder / "benchmark.csv"


# Проверка существования файла

if not filename.exists():
    raise SystemExit("Файл benchmark.csv не найден")


# Чтение результатов экспериментов

data = {}

with open(filename, encoding="utf-8-sig", newline="") as file:

    reader = csv.DictReader(file)

    for row in reader:

        n = int(row["n"])

        if n not in data:
            data[n] = [[], []]

        data[n][0].append(float(row["bubble_ms"]))
        data[n][1].append(float(row["heap_ms"]))


if len(data) < 2:
    raise SystemExit("Недостаточно данных для построения графиков")


# Вычисление среднего времени

sizes = np.array(sorted(data), dtype=float)

bubble_times = np.array([
    np.mean(data[n][0]) for n in sizes
])

heap_times = np.array([
    np.mean(data[n][1]) for n in sizes
])


# Аппроксимация методом наименьших квадратов

def approximation(sizes, times):

    matrix = np.column_stack((
        sizes ** 2,
        sizes
    ))

    weights = 1 / sizes

    weighted_matrix = matrix * weights[:, None]

    weighted_times = times * weights

    coefficients = np.linalg.lstsq(
        weighted_matrix,
        weighted_times,
        rcond=None
    )[0]

    a = coefficients[0]
    b = coefficients[1]

    return a, b


# Получение коэффициентов для двух сортировок

a_bubble, b_bubble = approximation(sizes, bubble_times)

a_heap, b_heap = approximation(sizes, heap_times)


# Вычисление значений аппроксимирующих функций

def bubble_function(x):

    return a_bubble * x ** 2 + b_bubble * x


def heap_function(x):

    return a_heap * x ** 2 + b_heap * x


# Формирование плавных линий

x = np.linspace(0, max(sizes), 3000)

bubble_y = bubble_function(x)

heap_y = heap_function(x)


# Вывод полученных уравнений

print("Пузырьковая сортировка")

print(f"T(n) = {a_bubble:.10f}n² + ({b_bubble:.10f})n")

print()

print("Пирамидальная сортировка")

print(f"T(n) = {a_heap:.10f}n² + ({b_heap:.10f})n")

print()


# Поиск пересечения аппроксимирующих функций

crossing = None

if a_bubble != a_heap:

    point = (b_heap - b_bubble) / (a_bubble - a_heap)

    if min(sizes) <= point <= max(sizes):

        if bubble_function(point) >= 0:

            crossing = point

            print(f"Точка пересечения: {crossing:.2f} элементов")


if crossing is None:

    print("Пересечение в исследуемом диапазоне отсутствует")


# Сохранение графика

def save_graph(title, image_name):

    plt.title(title, fontsize=16)

    plt.xlabel("Количество элементов", fontsize=12)

    plt.ylabel("Среднее время выполнения, мс", fontsize=12)

    plt.grid(
        True,
        linestyle="--",
        alpha=0.4
    )

    plt.legend(fontsize=11)

    plt.tight_layout()

    plt.savefig(
        folder / image_name,
        dpi=300,
        bbox_inches="tight"
    )


# Общий график двух сортировок

plt.figure(figsize=(12, 7))


# Экспериментальные точки Bubble Sort

plt.scatter(
    sizes,
    bubble_times,
    color="royalblue",
    marker="o",
    s=35,
    alpha=0.4,
    label="Bubble Sort — измерения"
)


# Аппроксимирующая линия Bubble Sort

plt.plot(
    x,
    bubble_y,
    color="royalblue",
    linewidth=2.5,
    label="Bubble Sort — аппроксимация"
)


# Экспериментальные точки Heap Sort

plt.scatter(
    sizes,
    heap_times,
    color="crimson",
    marker="s",
    s=35,
    alpha=0.4,
    label="Heap Sort — измерения"
)


# Аппроксимирующая линия Heap Sort

plt.plot(
    x,
    heap_y,
    color="crimson",
    linewidth=2.5,
    label="Heap Sort — аппроксимация"
)


plt.xlim(0, max(sizes) * 1.05)

plt.ylim(bottom=0)

save_graph(
    "Сравнение времени выполнения сортировок",
    "comparison.png"
)


# Отдельный график пузырьковой сортировки

plt.figure(figsize=(12, 7))

plt.scatter(
    sizes,
    bubble_times,
    color="royalblue",
    marker="o",
    s=40,
    alpha=0.5,
    label="Экспериментальные данные"
)

plt.plot(
    x,
    bubble_y,
    color="royalblue",
    linewidth=2.5,
    label="Квадратичная аппроксимация"
)

plt.xlim(0, max(sizes) * 1.05)

plt.ylim(bottom=0)

save_graph(
    "Пузырьковая сортировка",
    "bubble_sort.png"
)


# Отдельный график пирамидальной сортировки

plt.figure(figsize=(12, 7))

plt.scatter(
    sizes,
    heap_times,
    color="crimson",
    marker="s",
    s=40,
    alpha=0.5,
    label="Экспериментальные данные"
)

plt.plot(
    x,
    heap_y,
    color="crimson",
    linewidth=2.5,
    label="Квадратичная аппроксимация"
)

plt.xlim(0, max(sizes) * 1.05)

plt.ylim(bottom=0)

save_graph(
    "Пирамидальная сортировка",
    "heap_sort.png"
)


# Увеличенный график области пересечения

plt.figure(figsize=(12, 7))


if crossing is not None:

    zoom_min = max(0, crossing * 0.4)

    zoom_max = min(max(sizes), crossing * 1.6)

else:

    zoom_min = 0

    zoom_max = min(200, max(sizes))


# Отбор точек для увеличенного графика

mask = (sizes >= zoom_min) & (sizes <= zoom_max)

x_zoom = np.linspace(zoom_min, zoom_max, 1000)


# Пузырьковая сортировка

plt.scatter(
    sizes[mask],
    bubble_times[mask],
    color="royalblue",
    marker="o",
    s=40,
    alpha=0.4,
    label="Bubble Sort — измерения"
)

plt.plot(
    x_zoom,
    bubble_function(x_zoom),
    color="royalblue",
    linewidth=2.5,
    label="Bubble Sort — аппроксимация"
)


# Пирамидальная сортировка

plt.scatter(
    sizes[mask],
    heap_times[mask],
    color="crimson",
    marker="s",
    s=40,
    alpha=0.4,
    label="Heap Sort — измерения"
)

plt.plot(
    x_zoom,
    heap_function(x_zoom),
    color="crimson",
    linewidth=2.5,
    label="Heap Sort — аппроксимация"
)


# Отметка точки пересечения

if crossing is not None:

    crossing_time = bubble_function(crossing)

    plt.scatter(
        crossing,
        crossing_time,
        color="black",
        s=80,
        zorder=5,
        label=f"Пересечение при n ≈ {crossing:.1f}"
    )

    plt.axvline(
        crossing,
        color="black",
        linestyle="--",
        linewidth=1,
        alpha=0.5
    )

    title = "Область пересечения аппроксимирующих кривых"

else:

    title = "Сравнение сортировок при малом количестве элементов"


plt.xlim(zoom_min, zoom_max)

plt.ylim(bottom=0)

save_graph(
    title,
    "comparison_zoom.png"
)


print("Графики успешно сохранены")


plt.show()