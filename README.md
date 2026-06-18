# Coupled Map Lattice — Butterfly Effect in Networks
## 耦合映射格子：网络蝴蝶效应

> **"一只蝴蝶扇动翅膀，可能引发一场龙卷风"**
>
> 初始条件的微小差异，通过耦合网络被迅速放大。
> 更深层的发现：即使加入强耦合（ε=0.9），
> 两个完全相同的混沌格子依然会走向完全不同的命运。

---

## 🦋 蝴蝶效应

1963年，洛伦兹在气象模拟中发现：对初始条件的微小敏感——"巴西的蝴蝶扇动翅膀，引发德州的龙卷风"。

本项目用 **1D 耦合映射格子 (Coupled Map Lattice)** 量化这个效应。

---

## 🔬 模型

**1D 耦合映射格子 (Kaneko 1985)**：

```
x_i^{n+1} = (1-ε)·f(x_i^n) + ε/2 · [f(x_{i-1}^n) + f(x_{i+1}^n)]
```

其中 f(x) = r·x·(1-x) 是 Logistic 映射

| 参数 | 值 | 含义 |
|------|-----|------|
| N | 80 | 格点数（网络节点） |
| r | 4.0 | Logistic参数（完全混沌） |
| ε | 0.30 | 耦合强度 |
| d₀ | 10⁻⁷ | 初始扰动（蝴蝶翅膀） |

---

## 🧪 核心发现

```
N=80  r=4.0 (chaos)  EPS=0.30 (coupling)
Butterfly perturbation: 1e-07 (7 digits)
Max divergence:  9.78e+05e-6
Amplification:   9.78e+12x
```

**结论**：10⁻⁷ 的蝴蝶翅膀扰动，被放大了近 **10¹³ 倍**！
即使加入耦合（ε=0.30），两个格子依然完全分歧。

---

## 🔍 关键洞察：为什么耦合无法抑制混沌？

测试了 ε=0.3 到 ε=0.9 所有值：

| ε | 最大误差 | 状态 |
|---|---------|------|
| 0.3 | 6.7e-1 | DIVERGE |
| 0.5 | 7.5e-1 | DIVERGE |
| 0.7 | 8.5e-1 | DIVERGE |
| 0.9 | 5.8e-1 | DIVERGE |

**结论**：简单的扩散耦合无法抑制 Logistic 混沌。
真正的混沌同步（Pecora-Carroll 1990）需要**驱动-响应架构**，而非双向扩散耦合。

---

## 🎮 可视化（四行面板）

| 行 | 内容 |
|----|------|
| 0 | 格子1（蓝）+ 格子2（红叠加）—— 两个完全相同的系统 |
| 1 | 同步误差热图（始终蓝色=分歧大）|
| 2 | 格点差值曲线 |
| 3 | 误差历史曲线 |

蓝色 = 完全分歧（蝴蝶效应），金色 = 同步

---

## 🛠️ Build & Run

```bash
# 有显示器（SFML 图形版）
g++ -std=c++17 -O2 -o sync main.cpp -lsfml-graphics -lsfml-window -lsfml-system
./sync

# 无显示器（纯终端版）
g++ -std=c++17 -O2 -o sync_headless main_headless.cpp
./sync_headless
```

**依赖**: SFML 2.6+ (`apt install libsfml-dev`)

---

## 📚 References

- Lorenz (1963) — 蝴蝶效应发现
- Kaneko (1985) — 耦合映射格子理论
- Pecora & Carroll (1990) — 混沌同步理论
- Strogatz (2003) — 网络同步动力学

---

*一行代码改变世界 | C++17 + SFML*
