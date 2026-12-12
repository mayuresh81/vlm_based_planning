# Large Model (VLM) based Path Planning

Language-conditioned motion planning for an autonomous vehicle in Gazebo, comparing a small self-assembled vision-language model (VLM) against a pre-trained VLM.

> **Status: early development.** Nothing in this repository has been evaluated yet. Sections marked `TODO` are placeholders and will be filled in as results exist.

---

## 1. Motivation

A vision-language model can take a camera image and a natural-language command and output a driving-relevant plan. Whether a small, purpose-built model is sufficient for this, compared with a fine-tuned pre-trained VLM, is an open practical question, especially under a tight latency and memory budget (consumer GPU, 6 GB VRAM).

This project builds a closed-loop test bed in Gazebo and compares both model types under identical conditions.

## 2. Research question

> How does a small VLM assembled from pre-trained components and trained on simulation data compare with a pre-trained VLM (zero-shot and fine-tuned) on language-conditioned waypoint prediction, in closed loop, with respect to task success, command generalization, and inference cost?

## 3. System overview

```
Gazebo scene ──► camera image ─┐
                               ├─► VLM ──► waypoints (ego frame) ──► local controller ──► vehicle
Text command  ────────────────┘
```

- **Simulator:** Gazebo (3D), with a ROS 2 interface. `TODO: fix Gazebo and ROS 2 versions`
- **VLM interface:** input is one camera frame plus a text command; output is a fixed-length list of waypoints in the ego frame.
- **Controller:** converts waypoints to vehicle commands. `TODO: specify (e.g. MPC or pure pursuit)`
- **Clean boundary:** the model only produces waypoints, so models can be swapped without touching the simulator or controller.

## 4. Models compared

| ID | Model | Training |
|----|-------|----------|
| A | Small VLM: pre-trained vision encoder + small language model + trained projector and waypoint head | Trained on the Gazebo dataset |
| B0 | Pre-trained VLM, zero-shot | None (prompting only) |
| B1 | Pre-trained VLM, fine-tuned (LoRA/QLoRA) | Fine-tuned on the same dataset as A |

`TODO: choose concrete backbones (vision encoder, language model, pre-trained VLM) and record exact versions.`

Training is planned on rented cloud GPUs; inference is tested on a local RTX 3050 (6 GB VRAM), which constrains model size (quantized, roughly 3B parameters or fewer).

## 5. Scenarios and commands

Initial scope (tentative, to be extended only once the pipeline works end to end):

- Follow a lead vehicle
- Drive to / park in a marked zone

`TODO: add maps, command phrasings, and paraphrase sets used for generalization tests.`

## 6. Dataset

- Generated in Gazebo from scripted or expert-driven runs; ground-truth waypoints come from the expert planner.
- Train/validation/test splits are made **by scenario or map layout**, not by random frame, to avoid leakage from near-identical consecutive frames.
- `TODO: dataset size, format, and generation script usage.`

## 7. Evaluation protocol

**Closed loop (primary), in Gazebo**
- Success rate per command type
- Collisions
- Parking / goal-reaching accuracy and leader-following quality
- Repeated runs over multiple seeds, reported with variance

**Open loop (secondary)**
- Waypoint ADE / FDE against the expert (interpreted with caution; it correlates imperfectly with closed-loop behavior)

**Cost**
- Parameter count, VRAM, and inference latency on the local GPU

**Generalization**
- Held-out scenes and paraphrased commands, reported separately from in-distribution results

## 8. Results

`TODO: no results yet.`

## 9. Limitations (known in advance)

- Single simulator with scripted traffic; sim-to-real transfer is not addressed.
- Small command set and modest dataset size; differences between models may fall within run-to-run noise.
- Results apply to the specific backbones and training budgets chosen here.

## 10. Repository structure (planned)

```
.
├── gazebo/          # worlds, vehicle model, sensors, scenario definitions
├── ros2_ws/         # ROS 2 packages: VLM planner node, controller, scenario runner
├── data/            # dataset generation scripts and format description
├── models/
│   ├── small_vlm/   # assembled small VLM (encoder, LM, projector, head)
│   └── pretrained/  # fine-tuning and zero-shot wrappers
├── training/        # training and fine-tuning scripts, configs
├── eval/            # closed-loop and open-loop evaluation
└── docs/
```

## 11. Setup

`TODO: dependencies, installation, how to launch a scenario, how to run training and evaluation.`

## 12. Roadmap

- [ ] Gazebo world, vehicle, and camera set up
- [ ] Controller and expert planner for ground-truth waypoints
- [ ] Data generation pipeline and dataset v1
- [ ] Evaluation harness (closed-loop and open-loop metrics)
- [ ] Pre-trained VLM baseline running in the loop (zero-shot)
- [ ] Fine-tuned pre-trained VLM (B1)
- [ ] Small VLM (A) assembled and trained
- [ ] Comparison across seeds, generalization tests, write-up

## 13. License and acknowledgements

`TODO`