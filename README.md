# 🎵 乐谱播放器

基于 Qt6 + C++17 的 MIDI 播放器，使用 **yuepu.docx 编码系统** 解析乐谱。

---

## 乐谱格式（yuepu.docx 标准）

乐谱是纯文本文件，由**元信息**和**音符序列**两部分组成，
所有 Token 用空格或换行分隔。

### 元信息（写在最前面，每行一条）

```
TITLE=曲目名称
BPM=137
TIMBRE=PIANO        （可选，默认钢琴）
```

`TIMBRE` 可选值：`PIANO` / `STRINGS` / `FLUTE` / `GUITAR` / `VIBRAPHONE`

---

### 音符

格式：`[八度前缀][音名][变音]`

| 前缀 | 八度 | 音名  | 含义      | 变音 | 含义   |
|------|------|-------|-----------|------|--------|
| X    | 2    | 1=do  | C         | #    | 升半音 |
| L    | 3    | 2=re  | D         | b    | 降半音 |
| M    | 4    | 3=mi  | E         |      |        |
| H    | 5    | 4=fa  | F         |      |        |
| T    | 6    | 5=sol | G         |      |        |
|      |      | 6=la  | A         |      |        |
|      |      | 7=si  | B         |      |        |

示例：`M1`（中音do）  `L7`（低音si）  `H3`（高音mi）  `M4#`（中音#fa）

---

### 时值 / 节奏控制

| Token       | 作用                                     |
|-------------|------------------------------------------|
| `0`         | 切换为**短音**（八分音符 = 60000/BPM/2 ms） |
| `300`       | 切换为**长音**（四分音符 = 60000/BPM ms）   |
| `700`       | 插入一个**短休止**（八分音符长度）           |
| `PAUSE`     | 插入一个**长休止**（四分音符长度）           |
| `LONG_PAUSE`| 插入一个**超长休止**（二分音符长度）         |

时值指令影响其**后面的所有音符**，直到遇到下一条时值指令为止。

---

### 注释

以 `#` 开头的行被完整忽略：

```
# 这是注释
```

---

### 完整示例

```
TITLE=起风了
BPM=137

0 L7 M1 M2 M3 300 L3 0 M5 M3 300 L2 L5 PAUSE
0 L7 M1 M2 M3 300 L2 0 M5 M3 M2 M3 M1 M2 L7 M1 300 L5
0 L7 M1 M2 M3 300 L3 0 M5 M3 300 L2 L5 PAUSE
0 M6 M3 M2 L6 M3 L6 M2 M3 L6 PAUSE PAUSE PAUSE
```

---

## 使用方法

### 方式一：内置曲目
从左侧下拉菜单选择内置曲目，点击「▶ 播放内置」直接演奏。

### 方式二：粘贴文字
在左侧文本框粘贴 yuepu 格式的乐谱文字，点击「▶ 解析并播放」。

### 方式三：拖拽文件
将 `.txt` 格式的乐谱文件直接拖到窗口，自动解析并播放。

---

## 构建方法

**前置条件**
- Qt 6.x（Core / Gui / Widgets 模块）
- CMake 3.16+
- C++17 编译器（MSVC 2019+ 或 MinGW 13+）
- Windows（MIDI 输出依赖 `winmm.dll`）

**步骤**

```bash
# 1. 把 background.gif 放到项目目录（体积大，未包含在压缩包中）

# 2. 构建
mkdir build && cd build
cmake ../MusicScore_integrated -DCMAKE_PREFIX_PATH=C:/Qt/6.x.x/msvc2019_64
cmake --build . --config Release
```

---

## 项目结构

```
MusicScore_integrated/
├── CMakeLists.txt      构建配置
├── main.cpp            程序入口
├── mainwindow.h/cpp    主界面（内置曲目、文字输入、拖拽）
├── scoreparser.h/cpp   ★ yuepu.docx 编码系统解析器
├── midiengine.h/cpp    Windows MIDI 播放引擎
└── resources.qrc       Qt 资源文件
```

