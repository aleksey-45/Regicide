# Regicide

[Regicide（弑君者）](https://boardgamegeek.com/boardgame/307002/regicide) 是一款 1–4 人合作纸牌游戏。本项目用控制台 I/O 与共享文本文件实现多人联机，包含**经典模式**与原创的**无尽模式**。

> 高二在机房手写的项目，没有引擎、没有网络库，所有联机靠读写文件完成。

作者：[RoFtaCD](https://github.com/aleksey-45) 与 [@MatutinoLux03](https://github.com/MatutinoLux03)

## 作者

- **@RoFtaCD**：核心规则与联机框架、经典/无尽模式主循环、塔罗牌系统、房间与 I/O 封装。
- **@MatutinoLux03**：实现了**账号系统**（注册/登录、玩家数据、成就与排行榜）。
- 后来 **@RoFtaCD** 实现了游戏的图形化版本 [`old_kingslayer`](https://github.com/aleksey-45/old_kingslayer) ，其中罪孽系统由 **@MatutinoLux03** 实现。

## 玩法

启动多个进程，输入相同房间号（1–128）进入同一房间；房主选择人数（1–4）、模式（经典/无尽）与难度（BEAR/KID/TEEN/MAN/GUYS/SKY），超出人数的进程作为观众。

- **经典模式**：按 J → Q → K 顺序击败 12 个 BOSS（四种花色各一），全部击败即胜利。
- **无尽模式**：每击败 12 个 BOSS 进入下一轮回，BOSS 血量/攻击力成长、手牌上限 +1；每击败 3 个 BOSS 三选一获得或升级 22 张塔罗牌之一。
- **BOSS 花色**：BOSS 对应花色的卡牌技能被禁用（如黑桃 BOSS 免疫黑桃的降攻）。
- **账号与记录**：评级、成就、无尽最高分保存在 `account/`（运行时生成，不入库）。

### 当时的未来计划

- **罪孽系统**：在后续图形化版本 [`old_kingslayer`](https://github.com/aleksey-45/old_kingslayer) 中已实现（仅罪孽实现部分归 @MatutinoLux03）。
- **本我卡组**：未实现。

## 构建与运行

Linux：

```bash
./compile.sh
./play
```

Windows：

```bat
compile.bat
play.exe
```

源码在 `source/`，头文件在 `include/`；根目录的 `regicide.cpp` 是早期单文件版本，保留作参考。

## 目录

| 路径 | 内容 |
|---|---|
| `source/` | `main.cpp`、`game.cpp`、`poker.cpp`、`endless.cpp`、`account.cpp`、`game_data.cpp`、`rule.cpp` |
| `include/` | 对应头文件 |
| `reference/` | 规则、难度、塔罗牌数值与历史结果样例 |
| `assets/` | 卡牌/塔罗牌美术素材（见 `assets/readme.txt`） |

## 实现要点

- **联机**：无 socket。每个玩家一个进程，通过房间目录下的文本文件交换状态（`regicide_N.data` 手牌、`desktop.data` 当前 BOSS、`game_status.data` 全局回合与胜负），每 50ms 轮询一次，`playerID.data` 记录座位顺序。
- **座位与观众**：`playerID.data` 追加顺序决定 `type`（0..k 为玩家，>k 为观众），观众只读展示。
- **可复现随机**：`random_gen` 把 `mt19937` 的调用次数写入 `random_cnt`，多进程读同一计数以对齐随机序列。
- **无尽数值**：`Endless` 命名空间用全局加成数组（`all_HP_add`、`suit_ATK_add[5]`、`res_add[14]` 等）统一叠加塔罗与轮回效果。
- **恋人牌**：用并查集 `joint_set love(5)` 合并四种花色，`has_suit`/`count_suit` 走 `love.find()` 实现“花色爱慕”。

## 素材授权

`assets/` 中的卡牌素材由 **xvideosman** 制作，采用 [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/) 授权，详见 `assets/readme.txt`。
