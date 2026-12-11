# What the four test records show

I changed the divider supply by hand and kept the 1.200–1.300 V limits fixed. Each simulated serial number represents one run on the same board.

| ID | Measured input | Overall | Reason |
| --- | ---: | --- | --- |
| EFTS-001 | 1.271 V | PASS | Nominal |
| EFTS-002 | 1.026 V | FAIL | Below lower limit |
| EFTS-003 | 1.542 V | FAIL | Above upper limit |
| EFTS-004 | 1.276 V | PASS | Supply restored |

Firmware ID 100 passed in every run. The two deliberate excursions account for both failures. Two passes in four records give **50% simulated first-pass yield**. All four decisions matched the intended conditions.

![One low and one high reading account for all categorized failures](../results/failure_pareto.png)

## Reproducing the chart

From `test-executive/` run `python analyze_test_results.py` with Python 3 and Matplotlib installed. The [script](../test-executive/analyze_test_results.py) reads the [CSV](../results/functional_test_results.csv) using `csv.DictReader`, prints the summary, saves `../results/failure_pareto.png` and displays it. A rerun replaces that chart.

For failed rows the script checks the firmware result and compares volts with that row’s limits. A row can contribute both a firmware and a voltage failure. Bars count occurrences in descending order. The line divides the running total by all categorized occurrences. With counts of 1, 1 and 0 the cumulative shares are 50%, 100% and 100%. The tie gives no basis for prioritizing one voltage fault over the other.

The script counts every row. Multiple attempts for a serial number would change this into an attempt pass rate. Production FPY requires the first eligible attempt per physical unit. Final yield would use the final disposition after permitted retests. The recovery run has its own simulated ID. Empty input and zero categorized failures have code paths but no recorded bench verification.
