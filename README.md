# Language-Guided Autonomous Driving

An autonomous driving prototype integrating **ROS 2, Gazebo, conventional navigation and control algorithms, and pretrained Large Language Models (LLMs)**.

## Overview

This project explores the integration of language-based mission planning into a modular autonomous driving system.

Users can specify navigation tasks in natural language, such as:

- Navigate to the parking lot and then proceed to the bank.
- Avoid a blocked road and find an alternative route.

A pretrained language model interprets these instructions and generates structured navigation objectives. Conventional planning and control algorithms handle route planning, obstacle avoidance, trajectory tracking and vehicle control.

## Key Components

- **Simulation:** Gazebo Harmonic
- **Middleware:** ROS 2 Humble
- **Localization:** EKF-based state estimation and map matching
- **Mission Planning:** Pretrained LLM-based planning
- **Navigation:** Graph-based global planning and Nav2
- **Perception:** Sensor-based environment and obstacle detection
- **Control:** Pure Pursuit and PID
- **Vehicle:** Ackermann-steered autonomous vehicle

## System Architecture

```text
Natural Language Instructions
            |
            v
     LLM Mission Planner
            |
            v
    Global Route Planning
            |
            v
   Local Planning & Avoidance
            |
            v
    Trajectory Tracking
            |
            v
     Vehicle Control
            |
            v
       Gazebo Simulation