# simple_pipe 架构说明（HALCON 风格）

`simple_pipe` 是独立的 C++17 视觉流水线框架，设计参照 **MVTec HALCON** 的核心范式，不绑定任何商业 SDK。

## HALCON 对照

| HALCON 概念 | simple_pipe 实现 |
|-------------|------------------|
| Iconic 数据（Image/Region/XLD） | `IconicObject` + `IconicKind` |
| Control 数据（HTuple） | `ControlTuple` |
| 标准算子 IO 顺序 | `OperatorIO`: iconic_in → iconic_out → ctrl_in → ctrl_out |
| 扁平算子库 | `IOperator` 接口 + `OperatorRegistry` |
| 流水线 Stage + MessageQueue | `Stage` + `MessageQueue` + `StageGraph` |
| 推模式采集 | `grab_image` + `Pipeline::PushImage()` |
| 结果输出 | `collect_result` + `SetResultHandler()` |

## 数据流

```text
Host PushImage
  → grab_image (Stage)
  → MessageQueue
  → resize / detect_objects(stub) / …
  → collect_result
  → ResultHandler(PipelineResult)
```

## 预设算子

Registry 中注册完整视觉算子目录；除 `grab_image`、`resize`、`collect_result` 外均为 **Stub**（透传 iconic，ctrl_out 写占位值）。

## 会话状态机

```text
Unbuilt → Build → Configure → Start → Running → Stop
```

## 配置双平面

| 平面 | 内容 |
|------|------|
| Build | graph JSON + `node_defaults/*.json` + `init_params` |
| Runtime | `pipeline_params` + `node_params`（可运行中 patch） |

## 构建与运行

```bash
./scripts/build.sh --install-deps --test
./build/samples/run_demo_cpp
```

Sample 演示三步：**BuildFromJson → SetResultHandler + Start + PushImage → 回调获取 PipelineResult**。
