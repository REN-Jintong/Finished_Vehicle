# 整车物流装载优化基准算例与结果

[English](README.md) | **中文**

本仓库提供**整车物流装载优化问题**在两类轿运车配置下的基准算例、实验结果及编译好的求解器可执行文件：

- **非中置轴（全挂车式）轿运车（`non-center-axle-car-carrier/`）**：无中置轴挂车的标准/全挂车式轿运车（原标记为 `simple`）。
- **中置轴轿运车（`center-axle-car-carrier/`）**：包含 8 车位中置轴轿运车的配置，由牵引车与中置轴挂车组成（建模为前下、前上、后下、后上 4 个甲板），具有分段甲板长度与双载重上限约束（原标记为 `extra`）。

## 仓库目录结构

```text
Finished_Vehicle/
├── README.md                              # 英文说明文档（默认展示）
├── README_zh.md                           # 中文说明文档
├── non-center-axle-car-carrier/
│   ├── instances/
│   │   └── sample1.txt ... sample109.txt  # 109 个非中置轴轿运车算例
│   ├── summary.csv                        # 10 个随机种子（0–9）的运行结果汇总
│   ├── trans_simple                       # Linux 可执行文件
│   └── trans_simple.exe                   # Windows 可执行文件
└── center-axle-car-carrier/
    ├── instances/
    │   └── sample1.txt ... sample15.txt   # 15 个中置轴轿运车算例
    ├── summary.csv                        # 10 个随机种子（0–9）的运行结果汇总
    ├── trans_extra                        # Linux 可执行文件
    └── trans_extra.exe                    # Windows 可执行文件
```

## 算例集概览

### 非中置轴（全挂车式）轿运车算例（`non-center-axle-car-carrier/instances/`）

共 109 个算例，涵盖从小规模到大规模的整车装载问题（18–608 辆商品车、3–60 辆轿运车、1–10 个目的地）。

| 轿运车数量 | 算例数 | 算例范围 | 商品车数量 | 目的地数量 | 运行时间上限 (s) |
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

### 中置轴轿运车算例（`center-axle-car-carrier/instances/`）

共 15 个算例，包含 8 车位中置轴轿运车（24–81 辆商品车、3–10 辆轿运车、1–9 个目的地）。

| 轿运车数量 | 算例数 | 算例范围 | 商品车数量 | 目的地数量 | 运行时间上限 (s) |
| ---: | ---: | :--- | ---: | ---: | ---: |
| 3 | 5 | `sample1`–`sample5` | 24–26 | 1–3 | 600 |
| 5 | 5 | `sample6`–`sample10` | 39–40 | 2–4 | 600 |
| 9 | 1 | `sample13` | 81 | 5 | 600 |
| 10 | 4 | `sample11`–`sample12`, `sample14`–`sample15` | 77–80 | 7–9 | 600 |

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

`non-center-axle-car-carrier/summary.csv` 和 `center-axle-car-carrier/summary.csv` 均记录了每个算例在 10 个独立随机种子（`seed0`–`seed9`）下的运行结果。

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
./non-center-axle-car-carrier/trans_simple -i non-center-axle-car-carrier/instances/sample1.txt --seed -1 --t 60 -o output.txt

# 中置轴轿运车
./center-axle-car-carrier/trans_extra -i center-axle-car-carrier/instances/sample1.txt --seed -1 --t 600 -o output.txt
```

**Windows (PowerShell)：**

```powershell
# 非中置轴轿运车
.\non-center-axle-car-carrier\trans_simple.exe -i .\non-center-axle-car-carrier\instances\sample1.txt --seed -1 --t 60 -o output.txt

# 中置轴轿运车
.\center-axle-car-carrier\trans_extra.exe -i .\center-axle-car-carrier\instances\sample1.txt --seed -1 --t 600 -o output.txt
```

| 参数 | 说明 |
| :--- | :--- |
| `-i <file>` | 输入算例文件路径 |
| `--seed <int>` | 随机种子（`-1` 表示使用随机种子） |
| `--t <seconds>` | 运行时间上限（秒） |
| `-o <file>` | 输出结果文件路径 |
