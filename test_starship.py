# Test script for n=3, m=3
n = 3
m = 3

count = 0
for i in range(m):  # First starship
    for j in range(m):  # Second starship
        if i + j < m:
            for k in range(m):  # Third starship
                if j + k < m and k + i < m:  # Check both adjacencies
                    count += 1
                    print(f"Valid configuration: [{i}, {j}, {k}]")

print(f"Total valid configurations: {count}")