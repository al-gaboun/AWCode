import subprocess
import csv

with open('out.csv', 'w') as file:
    values = [10, 100, 1000, 2500, 5000, 10000, 25000, 50000, 100000, 250000, 500000, 1000000, 10000000, 100000000]
    names = ["Selection Sort", "Insertion Sort", "Bubble Sort", "Counting Sort", "Tree Sort", "Heap Sort", "Merge Sort", "STL Sort", "Quick Sort"]
    fields = ["N", "array_type", "sorting_method", "time"]
    fout = csv.DictWriter(file, fieldnames = fields)
    fout.writeheader()
    for i in values:
        for j in range(0, 4):
            for k in range(0, 9):
                try:
                    print(i, j, names[k])
                    res = subprocess.run(["./main", str(k), "data" + str(i + j) + ".in"], capture_output = True, text = True, timeout = 30)
                    fout.writerow({"N" : i, "array_type" : j, "sorting_method" : names[k], "time" : res.stdout.splitlines()[0]})
                except subprocess.TimeoutExpired as e:
                    print(e)
                    fout.writerow({"N" : i, "array_type" : j, "sorting_method" : names[k], "time" : "TLE"})