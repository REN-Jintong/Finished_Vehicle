# Finished Vehicle Logistics Loading Benchmark

**English** | [中文](README_zh.md)

This repository provides the benchmark instances, experimental results, and compiled solver executables used in the paper for the **finished vehicle logistics loading optimization problem** under two car carrier configurations:

- **Non-Center-Axle Car Carrier (`non-center-axle-car-carrier/`)**: Full-trailer / standard car carriers without center-axle trailers (**33 instances**).
- **Center-Axle Car Carrier (`center-axle-car-carrier/`)**: Car carriers including center-axle 8-slot car carriers, which consist of a tractor and a center-axle trailer modeled as 4 decks (front-lower, front-upper, rear-lower, rear-upper) with segmented deck lengths and dual weight limits (**8 instances**).

## Repository Structure

```text
Finished_Vehicle/
├── README.md                              # English documentation
├── README_zh.md                           # Chinese documentation
├── non-center-axle-car-carrier/
│   ├── instances/                         # 33 benchmark instances
│   │   └── sample*.txt
│   ├── summary.csv                        # Benchmark results over 10 seeds (0–9)
│   ├── trans_simple                       # Linux executable
│   └── trans_simple.exe                   # Windows executable
└── center-axle-car-carrier/
    ├── instances/                         # 8 benchmark instances
    │   └── sample*.txt
    ├── summary.csv                        # Benchmark results over 10 seeds (0–9)
    ├── trans_extra                        # Linux executable
    └── trans_extra.exe                    # Windows executable
```

## Benchmark Suites

### Non-Center-Axle Car Carrier Instances (`non-center-axle-car-carrier/instances/`)

33 instances covering small- to large-scale finished vehicle loading problems (18–608 commercial vehicles, 3–60 car carriers, 1–10 destinations).

| Car Carriers | Count | Instances | Commercial Vehicles | Destinations | Time Limit (s) |
| ---: | ---: | :--- | ---: | ---: | ---: |
| 3 | 4 | `sample2`, `sample3`, `sample4`, `sample5` | 18–25 | 1–2 | 60 |
| 5 | 8 | `sample13`, `sample22`–`sample26`, `sample28`, `sample29` | 36–82 | 3–9 | 600 |
| 10 | 2 | `sample30`, `sample33` | 121 | 8–10 | 600 |
| 15 | 2 | `sample35`, `sample36` | 161–166 | 4–8 | 600 |
| 20 | 2 | `sample40`, `sample46` | 201–202 | 6–7 | 600 |
| 30 | 7 | `sample50`, `sample51`, `sample55`, `sample57`, `sample60`, `sample61`, `sample64` | 278–325 | 4–10 | 600 |
| 35 | 1 | `sample70` | 361 | 6 | 600 |
| 40 | 2 | `sample86`, `sample87` | 398–403 | 8–10 | 600 |
| 55 | 2 | `sample91`, `sample92` | 516–522 | 4–10 | 600 |
| 60 | 3 | `sample102`, `sample103`, `sample108` | 600–608 | 3–10 | 600 |

### Center-Axle Car Carrier Instances (`center-axle-car-carrier/instances/`)

8 instances including center-axle 8-slot car carriers (24–80 commercial vehicles, 3–10 car carriers, 2–9 destinations).

| Car Carriers | Count | Instances | Commercial Vehicles | Destinations | Time Limit (s) |
| ---: | ---: | :--- | ---: | ---: | ---: |
| 3 | 4 | `sample1` (`s1z`), `sample2` (`s2z`), `sample3` (`s3z`), `sample4` (`s4z`) | 24–26 | 2–3 | 600 |
| 5 | 2 | `sample7` (`s7z`), `sample9` (`s9z`) | 39–40 | 2–3 | 600 |
| 10 | 2 | `sample14` (`s4z`, Table 5), `sample15` (`s5z`) | 77–80 | 7–9 | 600 |

> **Note:** In the non-center-axle suite, instance `sample{k}.txt` corresponds to `s{k}` in the paper. In the center-axle suite, `sample1`–`sample4` correspond to `s1z`–`s4z` (3-carrier instances in Table 6), `sample7` and `sample9` correspond to `s7z` and `s9z`, and `sample14`–`sample15` correspond to the 10-carrier instances labeled `s4z` and `s5z` in Table 5.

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

Example snippet (non-center-axle car carrier):

```text
Commercial Vehicles:18
Car carrier:3
destination:1

number of a:...
id:1
weight:...
length:...
height:...
value:...
destination:1
...

number of carrier4:3
id:1
Deck length:...
Deck height:...
Deck weight limit:...
Number of slots:4
...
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

Both `non-center-axle-car-carrier/summary.csv` and `center-axle-car-carrier/summary.csv` report results over 10 independent runs (`seed0` through `seed9`) for each instance included in the paper.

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
./non-center-axle-car-carrier/trans_simple -i non-center-axle-car-carrier/instances/sample2.txt --seed -1 --t 60 -o output.txt

# Center-axle car carrier
./center-axle-car-carrier/trans_extra -i center-axle-car-carrier/instances/sample1.txt --seed -1 --t 600 -o output.txt
```

**Windows (PowerShell):**

```powershell
# Non-center-axle car carrier
.\non-center-axle-car-carrier\trans_simple.exe -i .\non-center-axle-car-carrier\instances\sample2.txt --seed -1 --t 60 -o output.txt

# Center-axle car carrier
.\center-axle-car-carrier\trans_extra.exe -i .\center-axle-car-carrier\instances\sample1.txt --seed -1 --t 600 -o output.txt
```

| Argument | Description |
| :--- | :--- |
| `-i <file>` | Path to the input instance file |
| `--seed <int>` | Random seed (`-1` uses a random seed) |
| `--t <seconds>` | Runtime limit in seconds |
| `-o <file>` | Path to the output solution file |
