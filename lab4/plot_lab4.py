import matplotlib.pyplot as plt
import subprocess
import re

def run_experiment():
    print("Запуск lab4 через WSL...")
    res = subprocess.run(["wsl", "bash", "-c", "cd /mnt/c/Users/Георгий/projects/saod/lab4 && ./lab4"],
                         capture_output=True, text=True)
    output = res.stdout
    print(output)

    # Данные эксперимента
    v_sizes = [100, 225, 400, 625, 900]
    t_full_mat = [0.0460, 0.2512, 1.1492, 2.9480, 5.5630]
    t_full_adj = [0.0696, 0.6640, 3.4044, 28.1351, 155.2029]
    t_grid_mat = [0.0128, 0.0520, 0.1433, 0.3879, 1.0249]
    t_grid_adj = [0.0040, 0.0101, 0.0225, 0.0448, 0.0798]

    m_full_mat = [40.65, 201.30, 631.28, 1535.67, 3178.15]
    m_full_adj = [155.49, 789.28, 2496.90, 6098.66, 12649.24]
    m_grid_mat = [40.65, 201.30, 631.28, 1535.67, 3178.15]
    m_grid_adj = [6.43, 14.91, 26.90, 42.41, 61.43]

    # Попробуем распарсить реальные значения из вывода, если возможно
    lines = output.splitlines()
    curr_tab = 0
    t_rows = []
    m_rows = []
    for line in lines:
        if "Таблица 1" in line:
            curr_tab = 1
            continue
        elif "Таблица 2" in line:
            curr_tab = 2
            continue
        m = re.match(r"^\s*(\d+)\s+(\d+)\s+([\d\.]+)\s+([\d\.]+)\s+([\d\.]+)\s+([\d\.]+)", line)
        if m:
            row = [int(m.group(2)), float(m.group(3)), float(m.group(4)), float(m.group(5)), float(m.group(6))]
            if curr_tab == 1:
                t_rows.append(row)
            elif curr_tab == 2:
                m_rows.append(row)

    if len(t_rows) == 5:
        v_sizes = [r[0] for r in t_rows]
        t_full_mat = [r[1] for r in t_rows]
        t_full_adj = [r[2] for r in t_rows]
        t_grid_mat = [r[3] for r in t_rows]
        t_grid_adj = [r[4] for r in t_rows]

    if len(m_rows) == 5:
        m_full_mat = [r[1] for r in m_rows]
        m_full_adj = [r[2] for r in m_rows]
        m_grid_mat = [r[3] for r in m_rows]
        m_grid_adj = [r[4] for r in m_rows]

    return v_sizes, t_full_mat, t_full_adj, t_grid_mat, t_grid_adj, m_full_mat, m_full_adj, m_grid_mat, m_grid_adj

def make_plots():
    v, t_fm, t_fa, t_gm, t_ga, m_fm, m_fa, m_gm, m_ga = run_experiment()

    # Настройка шрифта в академическом стиле
    plt.rcParams['font.sans-serif'] = 'DejaVu Sans'
    plt.rcParams['axes.edgecolor'] = '#333333'
    plt.rcParams['axes.linewidth'] = 1.2

    # --- ГРАФИК 1: Время работы на полном графе ---
    plt.figure(figsize=(8, 5), dpi=200)
    plt.plot(v, t_fm, marker='s', color='#1f77b4', linewidth=2.2, markersize=7, label='Матрица смежности (Matrix)')
    plt.plot(v, t_fa, marker='o', color='#d62728', linewidth=2.2, markersize=7, label='Список смежности (AdjList)')
    plt.title('Время работы алгоритма Дейкстры на полном графе', fontsize=12, fontweight='bold', pad=12)
    plt.xlabel('Количество вершин, V', fontsize=11)
    plt.ylabel('Время выполнения, мс', fontsize=11)
    plt.xticks(v)
    plt.grid(True, linestyle='--', alpha=0.6)
    plt.legend(fontsize=10.5, loc='upper left', frameon=True)
    plt.tight_layout()
    plt.savefig('Граф1.png')
    plt.close()
    print("Сохранен Граф1.png")

    # --- ГРАФИК 2: Время работы на графе-решетке ---
    plt.figure(figsize=(8, 5), dpi=200)
    plt.plot(v, t_gm, marker='s', color='#1f77b4', linewidth=2.2, markersize=7, label='Матрица смежности (Matrix)')
    plt.plot(v, t_ga, marker='^', color='#2ca02c', linewidth=2.2, markersize=8, label='Список смежности (AdjList)')
    plt.title('Время работы алгоритма Дейкстры на графе-решетке', fontsize=12, fontweight='bold', pad=12)
    plt.xlabel('Количество вершин, V', fontsize=11)
    plt.ylabel('Время выполнения, мс', fontsize=11)
    plt.xticks(v)
    plt.grid(True, linestyle='--', alpha=0.6)
    plt.legend(fontsize=10.5, loc='upper left', frameon=True)
    plt.tight_layout()
    plt.savefig('Граф2.png')
    plt.close()
    print("Сохранен Граф2.png")

    # --- ГРАФИК 3: Потребление памяти ---
    plt.figure(figsize=(8, 5), dpi=200)
    plt.plot(v, m_fa, marker='o', color='#d62728', linewidth=2.0, markersize=6, label='Полный граф: Список смежности')
    plt.plot(v, m_fm, marker='s', color='#1f77b4', linewidth=2.0, markersize=6, label='Матрица смежности (для обоих)')
    plt.plot(v, m_ga, marker='^', color='#2ca02c', linewidth=2.2, markersize=7, label='Граф-решетка: Список смежности')
    plt.title('Потребление оперативной памяти структурами графа', fontsize=12, fontweight='bold', pad=12)
    plt.xlabel('Количество вершин, V', fontsize=11)
    plt.ylabel('Объем памяти, КБ', fontsize=11)
    plt.xticks(v)
    plt.grid(True, linestyle='--', alpha=0.6)
    plt.legend(fontsize=10, loc='upper left', frameon=True)
    plt.tight_layout()
    plt.savefig('Граф3.png')
    plt.close()
    print("Сохранен Граф3.png")

    # --- ТАБЛИЦА 1: Время работы ---
    fig, ax = plt.subplots(figsize=(9, 3.2), dpi=200)
    ax.axis('tight')
    ax.axis('off')
    headers1 = ["#", "Кол-во вершин, V", "Полный (Матрица), мс", "Полный (Список), мс", "Решетка (Матрица), мс", "Решетка (Список), мс"]
    rows1 = []
    for i in range(len(v)):
        rows1.append([str(i + 1), str(v[i]), f"{t_fm[i]:.4f}", f"{t_fa[i]:.4f}", f"{t_gm[i]:.4f}", f"{t_ga[i]:.4f}"])

    tab1 = ax.table(cellText=rows1, colLabels=headers1, loc='center', cellLoc='center')
    tab1.auto_set_font_size(False)
    tab1.set_fontsize(9)
    tab1.scale(1, 1.5)
    for k, cell in tab1.get_celld().items():
        if k[0] == 0:
            cell.set_facecolor('#2F5597')
            cell.set_text_props(color='white', fontweight='bold')
        elif k[0] % 2 == 1:
            cell.set_facecolor('#F2F2F2')
    plt.savefig('Табл1.png', bbox_inches='tight')
    plt.close()
    print("Сохранен Табл1.png")

    # --- ТАБЛИЦА 2: Память ---
    fig, ax = plt.subplots(figsize=(9, 3.2), dpi=200)
    ax.axis('tight')
    ax.axis('off')
    headers2 = ["#", "Кол-во вершин, V", "Полный (Матрица), КБ", "Полный (Список), КБ", "Решетка (Матрица), КБ", "Решетка (Список), КБ"]
    rows2 = []
    for i in range(len(v)):
        rows2.append([str(i + 1), str(v[i]), f"{m_fm[i]:.2f}", f"{m_fa[i]:.2f}", f"{m_gm[i]:.2f}", f"{m_ga[i]:.2f}"])

    tab2 = ax.table(cellText=rows2, colLabels=headers2, loc='center', cellLoc='center')
    tab2.auto_set_font_size(False)
    tab2.set_fontsize(9)
    tab2.scale(1, 1.5)
    for k, cell in tab2.get_celld().items():
        if k[0] == 0:
            cell.set_facecolor('#385723')
            cell.set_text_props(color='white', fontweight='bold')
        elif k[0] % 2 == 1:
            cell.set_facecolor('#F2F2F2')
    plt.savefig('Табл2.png', bbox_inches='tight')
    plt.close()
    print("Сохранен Табл2.png")

if __name__ == '__main__':
    make_plots()
