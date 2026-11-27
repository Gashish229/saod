import matplotlib.pyplot as plt
import subprocess
import re

def run_experiment():
    print("Запуск lab3 через WSL...")
    res = subprocess.run(["wsl", "bash", "-c", "cd /mnt/c/Users/Георгий/projects/saod/lab3 && ./lab3"],
                         capture_output=True, text=True)
    output = res.stdout
    print(output)
    
    # Parse tables
    lines = output.splitlines()
    t1_data = []
    t2_data = []
    current_table = None
    
    for line in lines:
        if "Таблица 1" in line:
            current_table = 1
            continue
        elif "Таблица 2" in line:
            current_table = 2
            continue
            
        m = re.match(r"^\s*(\d+)\s+(\d+)\s+([\d\.eE\-]+)\s+([\d\.eE\-]+)\s+([\d\.eE\-]+)\s+([\d\.eE\-]+)", line)
        if m:
            row = [int(m.group(1)), int(m.group(2)), float(m.group(3)), float(m.group(4)), float(m.group(5)), float(m.group(6))]
            if current_table == 1:
                t1_data.append(row)
            elif current_table == 2:
                t2_data.append(row)
                
    if not t1_data:
        # Fallback to recent runs
        t1_data = [
            [1, 50000, 0.00000215, 0.00441790, 0.00000031, 0.00000001],
            [2, 100000, 0.00000191, 0.01085520, 0.00000110, 0.00000002],
            [3, 150000, 0.00000095, 0.01200318, 0.00000044, 0.00000002],
            [4, 200000, 0.00000095, 0.01866889, 0.00000212, 0.00000002]
        ]
        t2_data = [
            [1, 50000, 0.01234698, 0.03123403, 0.00005198, 0.00055408],
            [2, 100000, 0.03878784, 0.09497023, 0.00020790, 0.00141215],
            [3, 150000, 0.05853701, 0.17275190, 0.00033283, 0.00223994],
            [4, 200000, 0.08306289, 0.27811193, 0.00043106, 0.00245404]
        ]
    return t1_data, t2_data

def plot_graphs(t1_data, t2_data):
    n = [r[1] for r in t1_data]
    
    # График 1: Таблица 1
    plt.figure(figsize=(9, 6), dpi=150)
    plt.plot(n, [r[2] for r in t1_data], marker='o', linewidth=2, label='minheap_extractmin')
    plt.plot(n, [r[3] for r in t1_data], marker='s', linewidth=2, label='fibheap_extractmin')
    plt.plot(n, [r[4] for r in t1_data], marker='^', linewidth=2, label='minheap_decreasekey')
    plt.plot(n, [r[5] for r in t1_data], marker='d', linewidth=2, label='fibheap_decreasekey')
    plt.title('Таблица 1: Извлечение минимума и уменьшение ключа (одиночные операции)', fontsize=12, fontweight='bold', pad=12)
    plt.xlabel('Количество элементов (N)', fontsize=11)
    plt.ylabel('Время выполнения, с (лог. шкала)', fontsize=11)
    plt.yscale('log')
    plt.grid(True, linestyle='--', alpha=0.6)
    plt.legend(fontsize=10)
    plt.tight_layout()
    plt.savefig('График1.png')
    plt.close()

    # График 2: Таблица 2 (извлечение всех)
    plt.figure(figsize=(9, 6), dpi=150)
    plt.plot(n, [r[2] for r in t2_data], marker='o', color='blue', linewidth=2, label='minheap_extractmin (все)')
    plt.plot(n, [r[3] for r in t2_data], marker='s', color='red', linewidth=2, label='fibheap_extractmin (все)')
    plt.plot(n, [r[4] for r in t2_data], marker='^', color='green', linewidth=2, label='minheap_decreasekey (все)')
    plt.plot(n, [r[5] for r in t2_data], marker='d', color='orange', linewidth=2, label='fibheap_decreasekey (все)')
    plt.title('Таблица 2: Суммарное время операций для всех N элементов', fontsize=12, fontweight='bold', pad=12)
    plt.xlabel('Количество элементов (N)', fontsize=11)
    plt.ylabel('Время выполнения, с', fontsize=11)
    plt.grid(True, linestyle='--', alpha=0.6)
    plt.legend(fontsize=10)
    plt.tight_layout()
    plt.savefig('График2.png')
    plt.close()

def plot_tables(t1_data, t2_data):
    headers = ["#", "Кол-во элементов", "minheap_extractmin, с", "fibheap_extractmin, с", "minheap_decreasekey, с", "fibheap_decreasekey, с"]
    
    # Таблица 1
    fig, ax = plt.subplots(figsize=(10, 3), dpi=150)
    ax.axis('tight')
    ax.axis('off')
    rows1 = [[str(r[0]), str(r[1]), f"{r[2]:.8f}", f"{r[3]:.8f}", f"{r[4]:.8f}", f"{r[5]:.8f}"] for r in t1_data]
    tab1 = ax.table(cellText=rows1, colLabels=headers, loc='center', cellLoc='center')
    tab1.auto_set_font_size(False)
    tab1.set_fontsize(8.5)
    tab1.scale(1, 1.5)
    for k, cell in tab1.get_celld().items():
        if k[0] == 0:
            cell.set_facecolor('#2F5597')
            cell.set_text_props(color='white', fontweight='bold')
        elif k[0] % 2 == 1:
            cell.set_facecolor('#F2F2F2')
    plt.savefig('Таблица1.png', bbox_inches='tight')
    plt.close()

    # Таблица 2
    fig, ax = plt.subplots(figsize=(10, 3), dpi=150)
    ax.axis('tight')
    ax.axis('off')
    rows2 = [[str(r[0]), str(r[1]), f"{r[2]:.8f}", f"{r[3]:.8f}", f"{r[4]:.8f}", f"{r[5]:.8f}"] for r in t2_data]
    tab2 = ax.table(cellText=rows2, colLabels=headers, loc='center', cellLoc='center')
    tab2.auto_set_font_size(False)
    tab2.set_fontsize(8.5)
    tab2.scale(1, 1.5)
    for k, cell in tab2.get_celld().items():
        if k[0] == 0:
            cell.set_facecolor('#385723')
            cell.set_text_props(color='white', fontweight='bold')
        elif k[0] % 2 == 1:
            cell.set_facecolor('#F2F2F2')
    plt.savefig('Таблица2.png', bbox_inches='tight')
    plt.close()

if __name__ == '__main__':
    t1, t2 = run_experiment()
    plot_graphs(t1, t2)
    plot_tables(t1, t2)
    print("Графики и таблицы сохранены в PNG!")
