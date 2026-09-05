files = ['A', 'B', 'C', 'D', 'E', 'F', 'G', 'H']
val = 0

for rank in range(1, 9):
    for file in files:
        print(f"{file}{rank} = {val}")
        val += 1
    print()