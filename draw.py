import os
import matplotlib.pyplot as plt
from matplotlib.ticker import AutoMinorLocator
import glob

DATA_DIR = "results"
PLOTS_DIR = "plots"

# Ensure plots directory exists
os.makedirs(PLOTS_DIR, exist_ok=True)

# Find all Array files to identify the test groups
array_files = glob.glob(os.path.join(DATA_DIR, "*_Array.txt"))

for array_file in array_files:
    # Extract the base name (e.g., "VertexTest_2")
    filename = os.path.basename(array_file)
    base_name = filename.replace("_Array.txt", "")
    
    tree_file = os.path.join(DATA_DIR, f"{base_name}_Tree.txt")
    
    if not os.path.exists(tree_file):
        print(f"⚠️ Tree file for {base_name} not found, skipping.")
        continue

    files_to_plot = [array_file, tree_file]
    
    plt.figure(figsize=(8, 8))
    
    for filepath in files_to_plot:
        label = "Array" if "_Array.txt" in filepath else "Tree"
        
        x_values = []
        y_values = []
        
        try:
            with open(filepath, "r", encoding="utf-8") as f:
                next(f) # Skip header
                for line in f:
                    parts = line.strip().replace(",", " ").split()
                    if len(parts) < 5:
                        continue
                    try:
                        # Format: n m duration_ns mst_weight parameter
                        duration_ns = float(parts[2])
                        parameter = float(parts[4])
                        x_values.append(parameter)
                        y_values.append(duration_ns / 1e9) # Convert to seconds
                    except ValueError:
                        continue
        except Exception as e:
            print(f"Error reading {filepath}: {e}")
            continue

        if not x_values:
            print(f"⚠️ File {filepath} is empty or invalid.")
            continue

        plt.plot(
            x_values,
            y_values,
            marker='o',
            linestyle='-',
            linewidth=1.5,
            markersize=3,
            label=label
        )

    plt.title(f"Comparison: {base_name}")
    if "WeightTest" in base_name:
        plt.xlabel("Max weight r")
    elif "EdgesTest" in base_name:
        plt.xlabel("Number of edges m")
    else:
        plt.xlabel("Number of vertices n")
    plt.ylabel("Time (s)")
    ax = plt.gca()
    # Square plotting area without distorting data scaling
    ax.set_box_aspect(1)
    # Fine grid to mimic notebook squares
    ax.xaxis.set_minor_locator(AutoMinorLocator(4))
    ax.yaxis.set_minor_locator(AutoMinorLocator(4))
    ax.grid(True, which='major', linestyle='-', linewidth=0.6, alpha=0.55, color='black')
    ax.grid(True, which='minor', linestyle='-', linewidth=0.3, alpha=0.35, color='black')
    plt.grid(True)
    plt.legend()
    plt.tight_layout()

    output_filename = f"{base_name}.png"
    output_path = os.path.join(PLOTS_DIR, output_filename)
    plt.savefig(output_path, dpi=200)
    plt.close()

    print(f"✅ Plot saved: {output_path}")
