# Finished Vehicle Logistics Loading Benchmark

This repository provides benchmark instances, experimental results, and compiled solver executables for the **finished vehicle logistics loading optimization problem** under two trailer configurations:

- **Non-Center-Axle (`non-center-axle/`)**: Standard car carriers without center-axle trailers (originally labeled `simple`).
- **Center-Axle (`center-axle/`)**: Car carriers including center-axle trailers for 8-slot carriers, which feature segmented deck lengths and dual weight limits (originally labeled `extra`).

## Repository Structure

```text
Finished_Vehicle/
├── README.md
├── non-center-axle/
│   ├── instances/
│   │   ├── sample1.txt ... sample109.txt   # 109 benchmark instances
│   │   └── generate_sample.cpp             # Instance generator (C++)
│   ├── summary.csv                         # Benchmark results over 10 seeds (0–9)
│   ├── trans_simple                        # Linux executable
│   └── trans_simple.exe                    # Windows executable
└── center-axle/
    ├── instances/
    │   ├── sample1.txt ... sample15.txt    # 15 benchmark instances
    │   └── generate_sample.cpp             # Instance generator (C++)
    ├── summary.csv                         # Benchmark results over 10 seeds (0–9)
    ├── trans_extra                         # Linux executable
    └── trans_extra.exe                     # Windows executable
```

## Benchmark Suites

### Non-Center-Axle Instances (`non-center-axle/instances/`)

109 instances covering small- to large-scale finished vehicle loading problems (18–608 commercial vehicles, 3–60 carriers, 1–10 destinations).

| Carriers | Count | Samples | Commercial Vehicles | Destinations | Time Limit (s) |
| ---: | ---: | :--- | ---: | ---: | ---: |
| 3 | 9 | `sample1`–`sample9` | 18–29 | 1–3 | 60 |
| 5 | 20 | `sample10`–`sample29` | 36–82 | 1–9 | 600 |
| 10 | 5 | `sample30`–`sample34` | 116–121 | 6–10 | 600 |
| 15 | 5 | `sample35`–`sample39` | 154–166 | 3–8 | 600 |
| 20 | 10 | `sample40`–`sample49` | 191–202 | 3–9 | 600 |
| 30 | 20 | `sample50`–`sample69` | 276–325 | 3–10 | 600 |
| 35 | 10 | `sample70`–`sample79` | 352–367 | 3–9 | 600 |
| 40 | 10 | `sample80`–`sample89` | 393–403 | 3–10 | 600 |
| 55 | 10 | `sample90`–`sample99` | 516–526 | 3–10 | 600 |
| 60 | 10 | `sample100`–`sample109` | 598–608 | 3–10 | 600 |

### Center-Axle Instances (`center-axle/instances/`)

15 instances including center-axle 8-slot carriers (24–81 commercial vehicles, 3–10 carriers, 1–9 destinations).

| Carriers | Count | Samples | Commercial Vehicles | Destinations | Time Limit (s) |
| ---: | ---: | :--- | ---: | ---: | ---: |
| 3 | 5 | `sample1`–`sample5` | 24–26 | 1–3 | 600 |
| 5 | 5 | `sample6`–`sample10` | 39–40 | 2–4 | 600 |
| 9 | 1 | `sample13` | 81 | 5 | 600 |
| 10 | 4 | `sample11`–`sample12`, `sample14`–`sample15` | 77–80 | 7–9 | 600 |

## Instance File Format

Each `sample*.txt` file consists of four sections:

1. **Header**: Total number of commercial vehicles, total number of car carriers, and total number of destinations.
2. **Commercial Vehicles**: Grouped by 8 vehicle types (`a` through `h`). For each vehicle: `id`, `weight` (kg), `length` (mm), `height` (mm), `value`, and `destination` (1-indexed).
3. **Car Carriers**: Grouped by 3 capacity types (`carrier4`, `carrier6`, `carrier8`). For each carrier:
   - `Deck length` (mm): single value for standard carriers; **3 values** for `carrier8` in center-axle instances (corresponding to the segmented decks of the tractor/center-axle configuration).
   - `Deck height` (mm).
   - `Deck weight limit` (kg): single value for standard carriers; **2 values** for `carrier8` in center-axle instances.
   - `Number of slots`: `4`, `6`, or `8`.
4. **Distance Matrix**: A symmetric `D × D` matrix of inter-destination distances (m), where `D` is the number of destinations.

Example snippet (non-center-axle header and carrier):

```text
Commercial Vehicles:19
Car carrier:3
destination:3

number of a:1
id:1
weight:1047
length:4021
height:1378
value:59569
destination:3
...

number of carrier4:3
id:1
Deck length:11976
Deck height:1936
Deck weight limit:8003
Number of slots:4
...

0 222998 294511
222998 0 367318
294511 367318 0
```

Example `carrier8` entry in a center-axle instance:

```text
number of carrier8:1
id:1
Deck length:9623 7362 11760
Deck height:1858
Deck weight limit:7051 12741
Number of slots:8
```

## Results Format (`summary.csv`)

Both `non-center-axle/summary.csv` and `center-axle/summary.csv` report results over 10 independent runs (`seed0` through `seed9`) for each instance.

| Column | Description |
| :--- | :--- |
| `sample` | Instance name |
| `car_num` | Number of commercial vehicles |
| `carrier_num` | Number of car carriers |
| `destination_num` | Number of destinations |
| `max_value` | Best objective value achieved across the 10 seeds |
| `avg_value` | Average objective value across the 10 seeds |
| `avg_time` | Average total runtime (seconds) |
| `Best_time` | Fastest time to reach the best solution across the 10 seeds (seconds) |
| `seed{k}_value` | Best objective value found with seed `k` (`k = 0..9`) |
| `seed{k}_time` | Total runtime with seed `k` (seconds) |
| `seed{k}_Best_time` | Time to best solution with seed `k` (seconds) |
| `seed{k}_iter` | Number of iterations completed with seed `k` |

## Usage

Run the compiled solver executable for the corresponding configuration:

**Linux:**

```bash
# Non-center-axle
./non-center-axle/trans_simple -i non-center-axle/instances/sample1.txt --seed -1 --t 60 -o output.txt

# Center-axle
./center-axle/trans_extra -i center-axle/instances/sample1.txt --seed -1 --t 600 -o output.txt
```

**Windows (PowerShell):**

```powershell
# Non-center-axle
.\non-center-axle\trans_simple.exe -i .\non-center-axle\instances\sample1.txt --seed -1 --t 60 -o output.txt

# Center-axle
.\center-axle\trans_extra.exe -i .\center-axle\instances\sample1.txt --seed -1 --t 600 -o output.txt
```

| Argument | Description |
| :--- | :--- |
| `-i <file>` | Path to the input instance file |
| `--seed <int>` | Random seed (`-1` uses a random seed) |
| `--t <seconds>` | Runtime limit in seconds |
| `-o <file>` | Path to the output solution file |

## Generating Additional Instances

Both `non-center-axle/instances/generate_sample.cpp` and `center-axle/instances/generate_sample.cpp` are provided to generate new random instances following the same specification. Compile with a standard C++ compiler (e.g., `g++ -O2 generate_sample.cpp -o generate_sample`) and pass the counts of vehicle types `a`–`h` and carrier types `carrier4`, `carrier6`, `carrier8` via standard input.
