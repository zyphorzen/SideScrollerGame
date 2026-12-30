import math
import os
import struct
import wave

RATE = 22050
OUT_DIR = os.path.join("assets", "audio")


def write_wav(name, samples):
    os.makedirs(OUT_DIR, exist_ok=True)
    path = os.path.join(OUT_DIR, name)
    with wave.open(path, "wb") as wav:
        wav.setnchannels(1)
        wav.setsampwidth(2)
        wav.setframerate(RATE)
        frames = b"".join(
            struct.pack("<h", int(max(-1.0, min(1.0, s)) * 32767)) for s in samples
        )
        wav.writeframes(frames)
    print("tertulis:", path)


def sweep(f_start, f_end, duration, volume):
    count = int(RATE * duration)
    phase = 0.0
    out = []
    for i in range(count):
        t = i / count
        freq = f_start + (f_end - f_start) * t
        phase += 2.0 * math.pi * freq / RATE
        out.append(volume * (1.0 - t) * math.sin(phase))
    return out


def note(freq, duration, volume):
    count = int(RATE * duration)
    out = []
    for i in range(count):
        t = i / RATE
        fade = (1.0 - i / count) ** 1.5
        out.append(volume * fade * math.sin(2.0 * math.pi * freq * t))
    return out


def silence(duration):
    return [0.0] * int(RATE * duration)


write_wav("jump.wav", sweep(300, 700, 0.15, 0.4))
write_wav(
    "collect.wav",
    sweep(880, 880, 0.08, 0.4) + silence(0.02) + sweep(1320, 1320, 0.12, 0.4),
)
write_wav("hurt.wav", sweep(400, 120, 0.3, 0.5))

PATTERN = [261.63, 311.13, 392.00, 311.13, 349.23, 311.13, 392.00, 311.13]
bgm = []
for _ in range(2):
    for freq in PATTERN:
        bgm += note(freq, 0.5, 0.15)
write_wav("bgm.wav", bgm)
