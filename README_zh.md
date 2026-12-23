# 整车物流装载优化基准算例与结果

[English](README.md) | **中文**

本仓库仅保留论文实验部分所使用的基准算例、对应的运行结果及编译好的求解器可执行文件，涵盖两类轿运车配置：

- **非中置轴（全挂车式）轿运车（`non-center-axle-car-carrier/`）**：无中置轴挂车的标准/全挂车式轿运车（共 **33 个算例**）。
- **中置轴轿运车（`center-axle-car-carrier/`）**：包含 8 车位中置轴轿运车的配置，由牵引车与中置轴挂车组成（建模为前下、前上、后下、后上 4 个甲板），具有分段甲板长度与双载重上限约束（共 **7 个算例**）。

## 查找论文算例

在 [summary_paper.csv](summary_paper.csv) 中按论文编号（`sample`）查找 40 个算例的结果。每个算例独立运行 10 次（种子 0–9），每次限时 600 秒。表中保留实际耗时。编号以 `z` 结尾的算例位于 `center-axle-car-carrier/instances/`，其余位于 `non-center-axle-car-carrier/instances/`，文件名为算例编号加 `.txt`。

| 算例目录 | 数量 | 论文编号 | 可执行文件 |
|---|---:|---|---|
| [全挂式](non-center-axle-car-carrier/instances/) | 33 | s2–s5、s13、s22–s26、s28–s30、s33、s35、s36、s40、s46、s50、s51、s55、s57、s60、s61、s64、s70、s86、s87、s91、s92、s102、s103、s108 | `trans_simple` |
| [含中置轴](center-axle-car-carrier/instances/) | 7 | s1z、s2z、s3z、s4z、s5z、s7z、s9z | `trans_extra` |

表 2 的 [s4z](center-axle-car-carrier/instances/s4z.txt) 和 [s5z](center-axle-car-carrier/instances/s5z.txt) 分别包含 80 辆和 77 辆商品车，均配有 10 辆轿运车。汇总表记录模因算法的结果。

## 算例文件格式

每个 `s*.txt` 文件由以下四部分组成：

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

## 结果文件格式（`summary_paper.csv`）

算例 `s2`、`s3`、`s4` 和 `s5` 使用仓库中的 Linux 可执行文件重新运行，每次限时 600 秒。最佳目标值与论文一致，获得最佳值的时间和迭代次数取自本次复跑。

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
./non-center-axle-car-carrier/trans_simple -i non-center-axle-car-carrier/instances/s2.txt --seed -1 --t 600 -o output.txt

# 中置轴轿运车
./center-axle-car-carrier/trans_extra -i center-axle-car-carrier/instances/s1z.txt --seed -1 --t 600 -o output.txt
```

**Windows (PowerShell)：**

```powershell
# 非中置轴轿运车
.\non-center-axle-car-carrier\trans_simple.exe -i .\non-center-axle-car-carrier\instances\s2.txt --seed -1 --t 600 -o output.txt

# 中置轴轿运车
.\center-axle-car-carrier\trans_extra.exe -i .\center-axle-car-carrier\instances\s1z.txt --seed -1 --t 600 -o output.txt
```

| 参数 | 说明 |
| :--- | :--- |
| `-i <file>` | 输入算例文件路径 |
| `--seed <int>` | 随机种子（`-1` 表示使用随机种子） |
| `--t <seconds>` | 运行时间上限（秒） |
| `-o <file>` | 输出结果文件路径 |
