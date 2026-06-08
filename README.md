# simple_pipe

参照 **MVTec HALCON** 设计模式的 C++17 视觉流水线框架：Iconic/Control 数据分离、扁平算子、Stage + MessageQueue 异步 DAG。

## 依赖

| 依赖 | 用途 |
|------|------|
| C++17 | 语言 |
| [nlohmann/json](https://github.com/nlohmann/json) | Graph / Runtime JSON |
| [GoogleTest](https://github.com/google/googletest) | 单元测试（可选） |
| [OpenCV](https://opencv.org/) | `resize` 图像处理（可选，`SIMPLE_PIPE_WITH_OPENCV=ON`） |

## 构建

```bash
chmod +x scripts/build.sh
./scripts/build.sh --install-deps --test
```

## 快速上手（Sample）

`run_demo_cpp` 演示完整 Host 集成路径：

1. **构建** — `BuildFromJson("vision_pipeline.json")` + `Configure`
2. **注册回调** — `SetResultHandler` 收取 `PipelineResult`
3. **执行** — `Start()` → `PushImage()` × N → `Stop()`

```bash
./build/samples/run_demo_cpp
```

## 示例 Graph

| 文件 | 拓扑 |
|------|------|
| `vision_pipeline.json` | grab → resize → detect(stub) → rules(stub) → collect_result |
| `vision_fanin.json` | 双路 fan-in → merge(stub) → track(stub) → rules → collect_result |

## 预设算子（Registry）

| 类型 | 状态 |
|------|------|
| `grab_image`, `resize`, `collect_result` | 已实现 |
| `read_image`, `detect_objects`, `evaluate_rules`, … | Stub（占位透传） |

扩展算子：实现 `IOperator`，在 `RegisterPresetOperators` 或自定义 Registry 中注册。

## 目录结构

```text
include/simple_pipe/
  data/          IconicObject, OperatorIO, ControlTuple
  operators/     IOperator, Registry, preset/, stub
  runtime/       Stage, MessageQueue, StageGraph
  pipeline/      Pipeline facade
configs/demo/graph/
samples/run_demo.cpp
docs/ARCHITECTURE.md
```

详见 [CONTRIBUTING.md](CONTRIBUTING.md)。
