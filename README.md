# Finished Vehicle Logistics Loading Benchmark

**English** | [中文](README_zh.md)

This repository provides the benchmark instances, experimental results, and compiled solver executables used in the paper for the **finished vehicle logistics loading optimization problem** under two car carrier configurations:

- **Non-Center-Axle Car Carrier (`non-center-axle-car-carrier/`)**: Full-trailer / standard car carriers without center-axle trailers (**33 instances**).
- **Center-Axle Car Carrier (`center-axle-car-carrier/`)**: Car carriers including center-axle 8-slot car carriers, which consist of a tractor and a center-axle trailer modeled as 4 decks (front-lower, front-upper, rear-lower, rear-upper) with segmented deck lengths and dual weight limits (**8 instances**).

## Find a paper instance

Look up any of the 41 paper IDs in the `sample` column of [summary_paper.csv](summary_paper.csv). Each instance has 10 independent runs (seeds 0–9) with a 600-second limit per run. The CSV reports actual elapsed times. IDs ending in `z` are in `center-axle-car-carrier/instances/`. All others are in `non-center-axle-car-carrier/instances/`. Append `.txt` to the ID for the filename.

| Instance directory | Count | Paper IDs | Solver |
|---|---:|---|---|
| [Full-trailer](non-center-axle-car-carrier/instances/) | 33 | s2–s5, s13, s22–s26, s28–s30, s33, s35, s36, s40, s46, s50, s51, s55, s57, s60, s61, s64, s70, s86, s87, s91, s92, s102, s103, s108 | `trans_simple` |
| [With center-axle carriers](center-axle-car-carrier/instances/) | 8 | s1z, s2z, s3z, s4z, s5z, s7z, s8z, s9z | `trans_extra` |

The CSV reports memetic algorithm results.

Update note (2026-12-26): the executables and `summary_paper.csv` were regenerated with the Gurobi-consistent loading checks (longitudinal center of gravity checked per deck; dual-deck height limit applied to combined deck heights; front and rear height centers of gravity checked separately on four-deck carriers without a height upper limit), with 10 seeds (0–9) and a 600-second limit per run. Missing paper ID `s8z` was added so all 41 paper IDs are included.

## Instance File Format

Each `s*.txt` file consists of four sections:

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

## Results format (`summary_paper.csv`)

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
./non-center-axle-car-carrier/trans_simple -i non-center-axle-car-carrier/instances/s2.txt --seed -1 --t 600 -o output.txt

# Center-axle car carrier
./center-axle-car-carrier/trans_extra -i center-axle-car-carrier/instances/s1z.txt --seed -1 --t 600 -o output.txt
```

**Windows (PowerShell):**

```powershell
# Non-center-axle car carrier
.\non-center-axle-car-carrier\trans_simple.exe -i .\non-center-axle-car-carrier\instances\s2.txt --seed -1 --t 600 -o output.txt

# Center-axle car carrier
.\center-axle-car-carrier\trans_extra.exe -i .\center-axle-car-carrier\instances\s1z.txt --seed -1 --t 600 -o output.txt
```

| Argument | Description |
| :--- | :--- |
| `-i <file>` | Path to the input instance file |
| `--seed <int>` | Random seed (`-1` uses a random seed) |
| `--t <seconds>` | Runtime limit in seconds |
| `-o <file>` | Path to the output solution file |
