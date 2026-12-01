import os
import numpy as np
import matplotlib.pyplot as plt

FRAME_MS = 1000 / 60
CYCLES_PER_FRAME = 10
STEP_MS = FRAME_MS / CYCLES_PER_FRAME
DURATION_MS = FRAME_MS * 2.5

t = np.linspace(0, DURATION_MS, 2000)

cpu_clk = ((t % STEP_MS) < (STEP_MS * 0.25)).astype(int)
timer_clk = ((t % FRAME_MS) < (FRAME_MS * 0.04)).astype(int)

os.makedirs("../docs/plots", exist_ok=True)

fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(8, 4), dpi=150, sharex=True)

ax1.step(t, cpu_clk, where="post", color="black", linewidth=1.2)
ax1.set_title("CHIP-8 Execution Timing Diagram (10 Cycles / Frame)")
ax1.set_ylabel("CPU (600 Hz)")
ax1.set_ylim(-0.2, 1.4)
ax1.set_yticks([0, 1])
ax1.grid(True, linestyle="--", linewidth=0.5, color="gray", alpha=0.5)

ax2.step(t, timer_clk, where="post", color="black", linewidth=1.2)
ax2.set_ylabel("Timers / VSync\n(60 Hz)")
ax2.set_xlabel("Time (ms)")
ax2.set_xlim(0, DURATION_MS)
ax2.set_ylim(-0.2, 1.4)
ax2.set_yticks([0, 1])
ax2.grid(True, linestyle="--", linewidth=0.5, color="gray", alpha=0.5)

plt.tight_layout()
plt.savefig("../docs/plots/timing_diagram.png")
