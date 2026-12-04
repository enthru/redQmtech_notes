# QMTech + LTC2208 board: measurement results

Date: 2026-12-04. Board: ADT4-6T (1:4) → LTC6400-20 (+20 dB) → LTC2208, 61.44 MHz sample clock.

## Method

- Firmware `sdr_transceiver_hpsdr_61_44` with the `adc_snapshot` core (hub port 2, 0x44000000).
  Captures 16384 consecutive raw samples straight from the ADC output, no DDC.
- `server/adc-snap`: arms the capture and writes the samples to stdout (int16, little endian).
- Analysis: Blackman-window spectrum, noise over 2–30 MHz excluding the tone and its harmonics,
  code histogram, per-bit statistics, correlation of the sample error with the number of toggled bits.
- Conditions: open input; 50 Ω dummy load on a cable; 14 MHz tone at −20 dBm and −40 dBm
  from an AD9910 generator (unfiltered).

## Numbers

| Parameter | Value |
|---|---|
| Noise, 2–30 MHz | −142.6 dBFS/Hz (open, load and with a tone — the same) |
| Noise shape | flat over 0–30 MHz |
| rms, no signal | 15.8 LSB (open), 18.2 LSB (load) of ±32768 |
| SNR over 30.72 MHz | ≈ 67.7 dB |
| Tone −20 dBm, 14 MHz | −5.2 dBFS, SNR 54 dB |
| Tone −40 dBm, 14 MHz | −25.4 dBFS, SNR 34 dB |
| Full scale at the input | ≈ −15 dBm |
| Input-referred noise | ≈ −157 dBm/Hz, ≈ −130 dBm in 500 Hz, NF ≈ 17 dB |
| Tone harmonics at −5 dBFS | H2 −81.6, H3 −86.2, H4 −86.3, H5 −84.1 dBc |
| Spurs | 0.2–0.6 MHz: up to −79 dBFS (open), up to −69 dBFS (with the load cable) |
| Code histogram | smooth, at the level of statistical scatter |
| Error vs output toggles | no correlation |

## Summary

The ADC and the digital path work correctly. The histogram is smooth, with no missing codes or steps.
The sample error does not depend on output bit toggling: the LVDS outputs do not couple into sampling.
Data capture in the FPGA is stable, no corrupted samples.

The noise is flat over the band and does not change with what is connected to the input (open or 50 Ω).
So it is the path's own noise, not pickup through the input. Connecting the generator does not change it
either, and it does not depend on the generator level.

The path is linear: a 20 dB level change gives exactly 20 dB at the output.

Expected noise from the datasheets (PGA = 0, 2.25 Vpp full scale):
- LTC2208: SNR 77.6 dBFS (30 MHz, PGA = 0). At 61.44 Msps that is ≈ −152.5 dBFS/Hz, ≈ 19 nV/√Hz at the ADC input;
- LTC6400-20: 21.7 nV/√Hz at the output with the input shorted;
- total ≈ 29 nV/√Hz, ≈ −149 dBFS/Hz; the ADC and the amplifier contribute about equally.

Measured −142.6 dBFS/Hz, about 6 dB more. The 50 Ω source noise does not explain it: the noise is the same
with an open input and with a load. Likely cause (not verified): the amplifier's wideband noise aliases into
the band. Between the LTC6400 and the ADC there are only 10 Ω + 10 Ω and 10 pF (pole ≈ 800 MHz), and the
input LPF sits before the amplifier, so it does not filter the amplifier's own noise. The measured level
corresponds to an effective noise bandwidth of about 200 MHz, i.e. several Nyquist zones folded in.

Full scale −15 dBm (≈ 41 mV rms into 50 Ω) matches PGA = 0 with the ADT4-6T (1:4 impedance, 1:2 voltage)
and 20 dB gain: 2.25 Vpp / 10 / 2 → ≈ 40 mV rms.

Sensitivity is high: about −130 dBm in 500 Hz. That is plenty for HF; the band noise from an antenna
is usually higher.

Full scale is about −15 dBm: a −20 dBm signal already reaches −5 dBFS. Strong signals are handled by
the transceiver's attenuators.

The tone harmonics (H2 −81.6 … H5 −86 dBc) are no worse than the generator itself can produce: the AD9910
was unfiltered, and its wideband SFDR per the datasheet (fig. 6) lies within −50…−75 dBc. So the measurement
shows no linearity degradation from the LTC6400/LTC2208; evaluating the path itself needs a low-pass filter
after the generator.

The low-frequency spurs at 0.2–0.6 MHz come in through ground and the cable: they are stronger with the
cable connected. They do not fall into the HF bands.

## Not verified

- The source of the extra ~6 dB of noise relative to the datasheet estimate (aliased amplifier noise is the
  likely candidate).
- The path's own harmonics: the unfiltered AD9910 masks them.
