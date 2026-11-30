<div align="center">

# 🔊 WaveSteg (Stone Analysis) - FFT Spectral Analysis & Audio Steganography

**Find the dominant frequencies of a WAV file, and hide a secret message inside its phase spectrum**

![C++](https://img.shields.io/badge/C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![Make](https://img.shields.io/badge/Make-427819?logo=gnubash&logoColor=white)
![Criterion](https://img.shields.io/badge/tests-Criterion-blueviolet)
![Dependencies](https://img.shields.io/badge/dependencies-standard%20library%20only-success)

<img src="assets/how_it_works.png" width="920" alt="Waveform and amplitude spectrum before and after encoding, and the phase bins spelling out the hidden message">

<sub><em><b>Top left:</b> the one segment that gets rewritten, with the residual below it. That strip is zoomed 26 times vertically, because the difference sits 31 dB under the signal; the spikes at both ends are the discontinuity that the bonus version removes.<br>
<b>Top right:</b> the amplitude spectrum, unchanged. That superposition is the whole point, since amplitude is what the ear hears.<br>
<b>Bottom:</b> where the message actually lives. One bit per FFT bin, <code>+π/2</code> for a 0 and <code>-π/2</code> for a 1, here spelling the first two letters of "Hello from the spectrum".</em></sub>

</div>

---

## 📌 Overview

A single C++ binary with three modes, built on a **radix-2 Cooley-Tukey FFT written from
scratch**. No FFTW, no external audio library: only the C++ standard library and
`std::complex<double>`.

| Mode | What it does |
|---|---|
| `--analyze` | Runs an FFT over the whole file and prints the N strongest frequencies |
| `--cypher` | Hides a text message in the **phase** of the first segment, and writes a new WAV |
| `--decypher` | Reads that phase back and recovers the message |

The interesting part is the second one. The message is not appended to the file and not
stored in the samples' low bits: it is written into the *argument* of the complex
spectrum, which the ear does not perceive.

---

## 🚀 Usage

```
./stone_analysis [--analyze | -a] IN_FILE N
                 [--cypher  | -c] IN_FILE OUT_FILE MESSAGE
                 [--decypher| -d] IN_FILE
```

**Spectral analysis.** On a 1 second file mixing 440 Hz, 1000 Hz and 2500 Hz:

```console
$ ./stone_analysis --analyze tone.wav 5
Top 5 frequencies:
440.1 Hz
999.9 Hz
439.4 Hz
2499.9 Hz
440.8 Hz
```

The three tones come out first. `439.4` and `440.8` are spectral leakage around the
440 Hz peak: no window function is applied before the transform, so a peak that does not
fall exactly on a bin spreads over its neighbours.

**Hiding and recovering a message.**

```console
$ ./stone_analysis --cypher tone.wav hidden.wav "Hello from the spectrum"
$ ./stone_analysis --decypher hidden.wav
HELLO FROM THE SPECTRUM
```

`hidden.wav` plays exactly like `tone.wav`. The message lives in the phase of its first
1024 samples.

---

## 🧠 How the phase coding works

The method is phase coding. It rests on the fact that the human ear is largely
insensitive to **absolute** phase, while it is very sensitive to amplitude. So the
amplitude spectrum is left alone and the phase carries the payload.

**Encoding** (`encodePhase`, `src/Mode.cpp`):

1. The message is converted to bits, uppercased, and terminated by a null byte.
2. The first 1024-sample segment is transformed with the FFT, and split into magnitude
   and phase.
3. Each bit `i` overwrites the phase of bin `w = 511 - i`: `+π/2` encodes a `0`,
   `-π/2` encodes a `1`. That is the staircase on the right of the figure above.
4. Hermitian symmetry is preserved (`phase[N - w] = -phase[w]`) so the inverse transform
   stays real.
5. A bin whose magnitude is below `MIN_MAG = 100` is raised to that floor, otherwise a
   near-silent bin would carry a phase nobody can read back.
6. The segment is rebuilt with an inverse FFT; every other segment is copied unchanged.

**Decoding** (`decodePhase`) only needs the sign of the phase: positive gives a `0`,
negative gives a `1`. Bits are accumulated 8 at a time, and the first null byte ends the
message. No key and no original file are needed.

On the example above, hiding 23 characters in a 1 second file touches **1019 of its
44100 samples**, and the difference inside that segment sits **31 dB below the signal**.
The amplitude spectrum is unchanged: bins 320 to 511 average 12801.1 before and 12800.8
after.

### The bonus: removing the audible click

The main version rewrites segment 0 and copies the rest untouched, so phase continuity
breaks exactly where the rewritten segment meets the next one, and a click is audible
there.

The `bonus/` version takes the other route. It transforms **all** K segments, modifies
the phase of segment 0 only, then computes the phase delta that modification introduced
and adds the same delta to every other segment before rebuilding them. Relative phase is
preserved across the whole file, so no discontinuity appears.

The trade-off is real, and measurable on the example above:

| | Samples altered | Jump at the segment boundary |
|---|---|---|
| Main | 1 019 / 44 100 | 3 701 |
| Bonus | 43 768 / 44 100 | 1 694 |

One keeps the file almost intact and clicks; the other rewrites nearly everything to
stay smooth. Note also that the bonus drops the `MIN_MAG` floor, so a bit written into a
near-silent bin may not survive the round trip.

---

## 🛠️ Build and test

```bash
make                # builds ./stone_analysis
make tests_run      # builds and runs the Criterion unit tests
make re             # full rebuild
make fclean         # removes objects and binary
```

The bonus binary builds on its own:

```bash
make -C bonus
```

Unit tests cover the FFT (`tests/test_dft.cpp`) and the WAV parser
(`tests/test_wavfile.cpp`), and require `libcriterion-dev`.

---

## 🗂️ Repository structure

```
.
├── src/
│   ├── main.cpp       # Argument parsing and mode dispatch
│   ├── Mode.cpp       # The three modes, phase encoding and decoding
│   ├── DFT.cpp        # Recursive radix-2 FFT, inverse transform, zero-padding
│   └── WavFile.cpp    # WAV header parsing and writing
├── include/           # Matching headers, plus Errors.hpp
├── bonus/             # Same tool with phase continuity across segments
└── tests/             # Criterion unit tests
```

Input files are zero-padded to the next power of two before the transform
(`DFT::nearPower2`), since the radix-2 algorithm needs a power-of-two size.

---

## ⚠️ Limitations

These are known and deliberate, not hidden:

- **Capacity is 62 characters.** A bit goes in one bin of the first half-spectrum, and
  `encodePhase` rejects anything reaching 512 bits, null terminator included.
- **The message comes back in uppercase.** `messageToBits` applies `std::toupper`, so
  the original case is lost.
- **Decoding never fails.** Run `--decypher` on a file with nothing hidden in it and it
  returns noise rather than an error: there is no magic marker and no integrity check.
- **The input must be 16-bit PCM mono** and hold at least 1024 samples.
- **Compression destroys the message.** Phase coding does not survive a re-encode to a
  lossy format.

Any error exits with code 84 and a message on `stderr`.
