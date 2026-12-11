import csv
import matplotlib.pyplot as plt

results = "../results/functional_test_results.csv"

total_test = 0
passing_test = 0
failing_test = 0
undervoltage = 0
overvoltage = 0
firmware_failure = 0

# Read and analyze test results
with open(results, "r") as file:
    reader = csv.DictReader(file)

    for row in reader:
        total_test += 1

        if row["Overall Test"] == "PASS":
            passing_test += 1

        elif row["Overall Test"] == "FAIL":
            failing_test += 1

            if row["Firmware Test"] == "FAIL":
                firmware_failure += 1

            if float(row["Volts"]) < float(row["Lower Volt"]):
                undervoltage += 1

            if float(row["Volts"]) > float(row["Upper Volt"]):
                overvoltage += 1

# Calculate and display results
if total_test > 0:
    fpy = (passing_test / total_test) * 100

    print("Total Tests:", total_test)
    print("Passing Tests:", passing_test)
    print("Failing Tests:", failing_test)
    print("Undervoltage Failures:", undervoltage)
    print("Overvoltage Failures:", overvoltage)
    print("Firmware Failures:", firmware_failure)
    print("First Pass Yield (FPY):", round(fpy, 2), "%")

    # Prepare failure categories
    labels = ["Undervoltage", "Overvoltage", "Firmware"]
    counts = [undervoltage, overvoltage, firmware_failure]

    # Sort failures from highest to lowest
    paired = list(zip(labels, counts))
    sorted_pairs = sorted(paired, key=lambda x: x[1], reverse=True)

    labels, counts = zip(*sorted_pairs)

    # Calculate cumulative percentages
    total = sum(counts)
    percentages = []
    running_total = 0

    if total > 0:
        for x in counts:
            running_total += x
            percentages.append(running_total / total * 100)

        print("Cumulative Percentages:", end=" ")
        print(*percentages, sep=", ")

    else:
        print("No failures detected")

    # Create bar chart
    fig, ax1 = plt.subplots()

    ax1.bar(labels, counts)
    ax1.set_title("EFTS Failure Pareto Analysis")
    ax1.set_xlabel("Failure Category")
    ax1.set_ylabel("Failure Count")

    # Create secondary Y-axis
    ax2 = ax1.twinx()

    # Plot cumulative percentages if failures exist
    if total > 0:
        ax2.plot(labels, percentages, color="red", marker="o")

    ax2.set_ylabel("Cumulative Percentage (%)")
    ax2.set_ylim(0, 110)

    # Save and display chart
    fig.tight_layout()
    plt.savefig("../results/failure_pareto.png")
    plt.show()

else:
    print("No test records found")