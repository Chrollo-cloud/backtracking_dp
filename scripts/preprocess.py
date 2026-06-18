import os

DATA_DIR = os.path.join(os.path.dirname(__file__), '..', 'data')

# For backtracking experiment (small n)
BT_FILES = [
    ('knapPI_1_50_100000.csv',  15, 'bt_n15'),
    ('knapPI_1_50_100000.csv',  20, 'bt_n20'),
    ('knapPI_1_50_100000.csv',  25, 'bt_n25'),
    ('knapPI_1_50_100000.csv',  30, 'bt_n30'),
]

# For DP-only experiment (large n)
DP_FILES = [
    ('knapPI_1_50_100000.csv',   50,  'dp_n50'),
    ('knapPI_1_100_100000.csv',  100, 'dp_n100'),
    ('knapPI_1_200_100000.csv',  200, 'dp_n200'),
    ('knapPI_1_500_100000.csv',  500, 'dp_n500'),
]

MAX_CAPACITY = 10000

def parse_pisinger(filepath):
    items = []
    n = c = z = 0
    with open(filepath, 'r') as f:
        lines = f.read().splitlines()
    for line in lines:
        line = line.strip()
        if line.startswith('n '):
            n = int(line.split()[1])
        elif line.startswith('c '):
            c = int(line.split()[1])
        elif line.startswith('z '):
            z = int(line.split()[1])
        elif line.startswith('ti'):
            continue
        else:
            parts = line.split(',')
            if len(parts) == 4:
                try:
                    weight = int(parts[1])
                    value  = int(parts[2])
                    items.append((weight, value))
                except ValueError:
                    continue
    return n, c, z, items

def normalize(items, original_capacity, max_capacity):
    scale = original_capacity / max_capacity
    normalized = []
    for w, v in items:
        new_w = max(1, round(w / scale))
        normalized.append((new_w, v))
    return normalized, max_capacity

def save_parsed(output_name, items, capacity):
    out_path = os.path.join(DATA_DIR, f"{output_name}_parsed.txt")
    n = len(items)
    with open(out_path, 'w') as f:
        f.write(f"{n}\n")
        f.write(f"{capacity}\n")
        for w, v in items:
            f.write(f"{w} {v}\n")
    print(f"✅ {output_name}_parsed.txt — {n} items, capacity={capacity}")

def main():
    print("=== Backtracking Datasets (small n) ===")
    for filename, take_n, output_name in BT_FILES:
        filepath = os.path.join(DATA_DIR, filename)
        if not os.path.exists(filepath):
            print(f"❌ Not found: {filename}")
            continue
        _, c, _, items = parse_pisinger(filepath)
        items = items[:take_n]
        items, new_cap = normalize(items, c, MAX_CAPACITY)
        save_parsed(output_name, items, new_cap)

    print("\n=== DP-Only Datasets (large n) ===")
    for filename, take_n, output_name in DP_FILES:
        filepath = os.path.join(DATA_DIR, filename)
        if not os.path.exists(filepath):
            print(f"❌ Not found: {filename}")
            continue
        _, c, _, items = parse_pisinger(filepath)
        items = items[:take_n]
        items, new_cap = normalize(items, c, MAX_CAPACITY)
        save_parsed(output_name, items, new_cap)

    print("\nDone!")

if __name__ == '__main__':
    main()