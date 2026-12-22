# Finished Vehicle Logistics Loading Benchmark

**English** | [中文](README_zh.md)

This repository provides benchmark instances, experimental results, and compiled solver executables for the **finished vehicle logistics loading optimization problem** under two car carrier configurations:

- **Non-Center-Axle Car Carrier (`non-center-axle-car-carrier/`)**: Full-trailer / standard car carriers without center-axle trailers (originally labeled `simple`).
- **Center-Axle Car Carrier (`center-axle-car-carrier/`)**: Car carriers including center-axle 8-slot car carriers, which consist of a tractor and a center-axle trailer modeled as 4 decks (front-lower, front-upper, rear-lower, rear-upper) with segmented deck lengths and dual weight limits (originally labeled `extra`).

## Repository Structure

```text
Finished_Vehicle/
├── README.md                              # English documentation (default)
├── README_zh.md                           # Chinese documentation
├── non-center-axle-car-carrier/
│   ├── instances/
│   │   └── sample1.txt ... sample109.txt  # 109 benchmark instances
│   ├── summary.csv                        # Benchmark results over 10 seeds (0–9)
│   ├── trans_simple                       # Linux executable
│   └── trans_simple.exe                   # Windows executable
└── center-axle-car-carrier/
    ├── instances/
    │   └── sample1.txt ... sample15.txt   # 15 benchmark instances
    ├── summary.csv                        # Benchmark results over 10 seeds (0–9)
    ├── trans_extra                        # Linux executable
    └── trans_extra.exe                    # Windows executable
```

## Benchmark Suites

### Non-Center-Axle Car Carrier Instances (`non-center-axle-car-carrier/instances/`)

109 instances covering small- to large-scale finished vehicle loading problems (18–608 commercial vehicles, 3–60 car carriers, 1–10 destinations).

| Car Carriers | Count | Samples | Commercial Vehicles | Destinations | Time Limit (s) |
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

### Center-Axle Car Carrier Instances (`center-axle-car-carrier/instances/`)

15 instances including center-axle 8-slot car carriers (24–81 commercial vehicles, 3–10 car carriers, 1–9 destinations).

| Car Carriers | Count | Samples | Commercial Vehicles | Destinations | Time Limit (s) |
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
   - `Deck length` (mm): single value for full-trailer car carriers; **3 values** for `carrier8` in center-axle car carrier instances (corresponding to the segmented deck lengths of the tractor/center-axle trailer configuration).
   - `Deck height` (mm).
   - `Deck weight limit` (kg): single value for full-trailer car carriers; **2 values** for `carrier8` in center-axle car carrier instances (for the tractor and center-axle trailer respectively).
   - `Number of slots`: `4`, `6`, or `8`.
4. **Distance Matrix**: A symmetric `D × D` matrix of inter-destination distances (m), where `D` is the number of destinations.

Example snippet (non-center-axle car carrier header and carrier):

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

Example `carrier8` entry in a center-axle car carrier instance:

```text
number of carrier8:1
id:1
Deck length:9623 7362 11760
Deck height:1858
Deck weight limit:7051 12741
Number of slots:8
```

## Results Format (`summary.csv`)

Both `non-center-axle-car-carrier/summary.csv` and `center-axle-car-carrier/summary.csv` report results over 10 independent runs (`seed0` through `seed9`) for each instance.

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

Run the compiled solver executable for the corresponding car carrier configuration:

**Linux:**

```bash
# Non-center-axle car carrier
./non-center-axle-car-carrier/trans_simple -i non-center-axle-car-carrier/instances/sample1.txt --seed -1 --t 60 -o output.txt

# Center-axle car carrier
./center-axle-car-carrier/trans_extra -i center-axle-car-carrier/instances/sample1.txt --seed -1 --t 600 -o output.txt
```

**Windows (PowerShell):**

```powershell
# Non-center-axle car carrier
.\non-center-axle-car-carrier\trans_simple.exe -i .\non-center-axle-car-carrier\instances\sample1.txt --seed -1 --t 60 -o output.txt

# Center-axle car carrier
.\center-axle-car-carrier\trans_extra.exe -i .\center-axle-car-carrier\instances\sample1.txt --seed -1 --t 600 -o output.txt
```

| Argument | Description |
| :--- | :--- |
| `-i <file>` | Path to the input instance file |
| `--seed <int>` | Random seed (`-1` uses a random seed) |
| `--t <seconds>` | Runtime limit in seconds |
| `-o <file>` | Path to the output solution file |
