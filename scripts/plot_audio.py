import os
import numpy as np
import matplotlib.pyplot as plt

SAMPLE_RATE = 44100
TONE_FREQ = 440
PERIOD = SAMPLE_RATE // TONE_FREQ
VOLUME = 2000

samples = np.arange(int(SAMPLE_RATE * 0.01))
time_ms = (samples / SAMPLE_RATE) * 1000
waveform = np.where(((samples // (PERIOD // 2)) % 2) == 1, VOLUME, -VOLUME)

os.makedirs("../docs/plots", exist_ok=True)

fig, ax = plt.subplots(figsize=(8, 3.5), dpi=150)
ax.step(time_ms, waveform, where="post", color="black", linewidth=1.2)
ax.axhline(0, color="black", linewidth=0.6)

ax.set_title("CHIP-8 Audio Output (440 Hz Square Wave)")
ax.set_xlabel("Time (ms)")
ax.set_ylabel("Amplitude (PCM S16)")
ax.set_xlim(0, 10)
ax.set_ylim(-2500, 2500)
ax.grid(True, linestyle="--", linewidth=0.5, color="gray", alpha=0.5)

plt.tight_layout()
plt.savefig("../docs/plots/audio_waveform.png")
