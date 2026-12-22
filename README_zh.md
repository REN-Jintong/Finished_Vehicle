# 整车物流装载优化基准算例与结果

[English](README.md) | **中文**

本仓库仅保留论文实验部分所使用的基准算例、对应的运行结果及编译好的求解器可执行文件，涵盖两类轿运车配置：

- **非中置轴（全挂车式）轿运车（`non-center-axle-car-carrier/`）**：无中置轴挂车的标准/全挂车式轿运车（共 **33 个算例**）。
- **中置轴轿运车（`center-axle-car-carrier/`）**：包含 8 车位中置轴轿运车的配置，由牵引车与中置轴挂车组成（建模为前下、前上、后下、后上 4 个甲板），具有分段甲板长度与双载重上限约束（共 **8 个算例**）。

## 仓库目录结构

```text
Finished_Vehicle/
├── README.md                              # 英文说明文档
├── README_zh.md                           # 中文说明文档
├── non-center-axle-car-carrier/
│   ├── instances/                         # 33 个论文算例
│   │   └── sample*.txt
│   ├── summary.csv                        # 10 个随机种子（0–9）的运行结果汇总
│   ├── trans_simple                       # Linux 可执行文件
│   └── trans_simple.exe                   # Windows 可执行文件
└── center-axle-car-carrier/
    ├── instances/                         # 8 个论文算例
    │   └── sample*.txt
    ├── summary.csv                        # 10 个随机种子（0–9）的运行结果汇总
    ├── trans_extra                        # Linux 可执行文件
    └── trans_extra.exe                    # Windows 可执行文件
```

## 算例集概览

### 非中置轴（全挂车式）轿运车算例（`non-center-axle-car-carrier/instances/`）

共 33 个算例，涵盖从小规模到大规模的整车装载问题（18–608 辆商品车、3–60 辆轿运车、1–10 个目的地）。

| 轿运车数量 | 算例数 | 算例文件 | 商品车数量 | 目的地数量 | 运行时间上限 (s) |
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

### 中置轴轿运车算例（`center-axle-car-carrier/instances/`）

共 8 个算例，包含 8 车位中置轴轿运车（24–80 辆商品车、3–10 辆轿运车、2–9 个目的地）。

| 轿运车数量 | 算例数 | 算例文件 | 商品车数量 | 目的地数量 | 运行时间上限 (s) |
| ---: | ---: | :--- | ---: | ---: | ---: |
| 3 | 4 | `sample1`（`s1z`）, `sample2`（`s2z`）, `sample3`（`s3z`）, `sample4`（`s4z`） | 24–26 | 2–3 | 600 |
| 5 | 2 | `sample7`（`s7z`）, `sample9`（`s9z`） | 39–40 | 2–3 | 600 |
| 10 | 2 | `sample14`（表 5 中 `s4z`）, `sample15`（`s5z`） | 77–80 | 7–9 | 600 |

> **说明**：非中置轴算例 `sample{k}.txt` 对应论文中的 `s{k}`。中置轴算例中，`sample1`–`sample4` 对应论文表 6 中的 3 辆轿运车算例 `s1z`–`s4z`，`sample7` 与 `sample9` 对应 `s7z` 与 `s9z`，`sample14`–`sample15` 对应表 5 中标记为 `s4z` 与 `s5z` 的 10 辆轿运车算例。

## 算例文件格式

每个 `sample*.txt` 文件由以下四部分组成：

1. **头部信息**：商品车总数、轿运车总数、目的地总数。
2. **商品车信息**：按 8 类车型（`a`–`h`）分组，每辆商品车包含 `id`、`weight`（kg）、`length`（mm）、`height`（mm）、`value`（价值）以及 `destination`（目的地编号，从 1 开始）。
3. **轿运车信息**：按 3 类车位规格（`carrier4`、`carrier6`、`carrier8`）分组，每辆轿运车包含：
   - `Deck length`（甲板长度，mm）：全挂车式轿运车为单个数值；中置轴算例中的 `carrier8` 为 **3 个数值**（对应牵引车与中置轴挂车的分段甲板长度）。
   - `Deck height`（甲板高度，mm）。
   - `Deck weight limit`（载重上限，kg）：全挂车式轿运车为单个数值；中置轴算例中的 `carrier8` 为 **2 个数值**（分别对应牵引车与中置轴挂车的载重上限）。
   - `Number of slots`（车位数）：`4`、`6` 或 `8`。
4. **距离矩阵**：大小为 `D × D` 的对称矩阵，表示各目的地之间的距离（m），其中 `D` 为目的地总数。

非中置轴轿运车算例片段示例：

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

中置轴轿运车算例中 `carrier8` 字段示例：

```text
number of carrier8:1
id:1
Deck length:9623 7362 11760
Deck height:1858
Deck weight limit:7051 12741
Number of slots:8
```

## 结果文件格式（`summary.csv`）

`non-center-axle-car-carrier/summary.csv` 和 `center-axle-car-carrier/summary.csv` 均记录了对应论文算例在 10 个独立随机种子（`seed0`–`seed9`）下的运行结果。

| 列名 | 说明 |
| :--- | :--- |
| `sample` | 算例名称 |
| `car_num` | 商品车数量 |
| `carrier_num` | 轿运车数量 |
| `destination_num` | 目的地数量 |
| `max_value` | 10 次运行中取得的最佳目标函数值 |
| `avg_value` | 10 次运行的平均目标函数值 |
| `avg_time` | 平均总运行时间（秒） |
| `Best_time` | 10 次运行中达到最佳解的最短时间（秒） |
| `seed{k}_value` | 种子 `k`（`k = 0..9`）求得的最佳目标函数值 |
| `seed{k}_time` | 种子 `k` 的总运行时间（秒） |
| `seed{k}_Best_time` | 种子 `k` 达到最佳解的时间（秒） |
| `seed{k}_iter` | 种子 `k` 完成的迭代次数 |

## 运行方法

使用对应轿运车配置的可执行文件运行求解器：

**Linux：**

```bash
# 非中置轴轿运车
./non-center-axle-car-carrier/trans_simple -i non-center-axle-car-carrier/instances/sample2.txt --seed -1 --t 60 -o output.txt

# 中置轴轿运车
./center-axle-car-carrier/trans_extra -i center-axle-car-carrier/instances/sample1.txt --seed -1 --t 600 -o output.txt
```

**Windows (PowerShell)：**

```powershell
# 非中置轴轿运车
.\non-center-axle-car-carrier\trans_simple.exe -i .\non-center-axle-car-carrier\instances\sample2.txt --seed -1 --t 60 -o output.txt

# 中置轴轿运车
.\center-axle-car-carrier\trans_extra.exe -i .\center-axle-car-carrier\instances\sample1.txt --seed -1 --t 600 -o output.txt
```

| 参数 | 说明 |
| :--- | :--- |
| `-i <file>` | 输入算例文件路径 |
| `--seed <int>` | 随机种子（`-1` 表示使用随机种子） |
| `--t <seconds>` | 运行时间上限（秒） |
| `-o <file>` | 输出结果文件路径 |
