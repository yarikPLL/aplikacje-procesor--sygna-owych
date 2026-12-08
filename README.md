# Aplikacje procesorów sygnałowych — analizator widma

Projekt laboratoryjny z kursu **Aplikacje procesorów sygnałowych** (r. ak. 2026/2027,
prow. prof. J. Borkowski). Aplikacja działa na rdzeniu DSP **C66x** procesora
**AM5728** (moduł BeagleBone AI, target config IDK_AM572X) pod systemem
**SYS/BIOS (TI-RTOS)**, w środowisku **Code Composer Studio** (Theia, v21 — format
projektu zgodny też z CCS 12).

Tor sygnałowy: kodek **WM8960** (konfiguracja przez I2C) ↔ port **McASP1** (I2S).
Każda odebrana próbka jest odsyłana na przetwornik C/A (follower z lab 1–2),
a kanał lewy jest równolegle buforowany i analizowany przez FFT.

## Struktura repozytorium

```
.
├── instructions/            # instrukcje laboratoryjne (PDF) + materiały (fft.zip)
├── spectrum-analyzer/       # projekt CCS (SYS/BIOS, C66x)
│   ├── app.cfg              # konfiguracja RTOS: task, przerwanie, zegar, sterowniki
│   ├── main.c               # punkt wejścia, ISR audio, pętla analizy
│   ├── fft.c / fft.h        # DSPF_sp_cfftr2_dit + tw_genr2fft + bit_rev (TI DSPLIB)
│   ├── spectrum.c / .h      # bufor czasowy, widmo amplitudowe, maksimum widma
│   ├── codec/codec_v1_0.h   # sterownik kodeka WM8960/McASP1 (materiał prowadzącego)
│   └── targetConfigs/       # IDK_AM572X.ccxml (sonda XDS2xx)
└── .theia/launch.json       # konfiguracja debugowania w CCS Theia
```

Katalogi `Debug/` i `src/` są generowane przy kompilacji i ignorowane przez gita.

## Zmiany względem wersji wyjściowej (projekt `abc`)

| Było (abc)           | Jest (spectrum-analyzer) | Uwagi                                   |
|----------------------|--------------------------|-----------------------------------------|
| `abc.c`              | `main.c`                 | tylko wejście programu i callbacki RTOS |
| `abc.cfg`            | `app.cfg`                | te same moduły, czytelne nazwy          |
| `pierwszy_task`      | `main_task`              | task startowy (handle `mainTask`)       |
| `przerwanie_rcv`     | `audio_rx_isr`           | ISR odbioru McASP1 (INT 13, event 94)   |
| `zegar_cykl`         | `mcasp_watchdog_tick`    | restart McASP po zatrzymaniu debuggera  |
| `clock0` / `hwi13`   | `watchdogClock` / `audioHwi` | handle obiektów RTOS                |
| `probka`             | lokalne `frame`          | ramka stereo: [31:16] L, [15:0] R       |

Parametry sprzętowe (INT 13, event 94, priorytet, okres zegara 100 ms) pozostały
dokładnie takie jak w instrukcji prowadzącego.

## Import i kompilacja

1. W CCS: **Project → Import CCS Projects…** i wskaż katalog `spectrum-analyzer/`
   (po zmianie nazwy projekt trzeba zaimportować do workspace'a na nowo).
2. Wymagane produkty (jak w projekcie wyjściowym): SYS/BIOS 6.76.x, XDCtools,
   PDK AM57xx 1.0.21 (ti.osal, ti.csl, ti.drv.i2c), kompilator TI v8.3.x.
3. Zbuduj projekt i uruchom debugowanie konfiguracją `spectrum-analyzer`
   (ładowany rdzeń: `C66xx_DSP1`).

## Lab 3–4: FFT (DSPF_sp_cfftr2_dit) — jak sprawdzić

Program co ok. 21 ms (1024 próbki przy fs = 48 kHz) liczy FFT sygnału z wejścia
A/C i wystawia wyniki w globalnych tablicach/zmiennych:

| Symbol         | Znaczenie                                        | Podgląd w CCS                     |
|----------------|--------------------------------------------------|-----------------------------------|
| `signal_time`  | przebieg czasowy (float, 1024)                   | Graph → Single Time               |
| `spectrum_mag` | widmo amplitudowe \|F(k)\| (float, 512)          | Graph → Single Time               |
| `peak_bin`     | nr prążka maksimum widma                         | Watch / Expressions               |
| `peak_hz`      | częstotliwość maksimum [Hz]                      | Watch / Expressions               |

Procedura weryfikacji (generator + oscyloskop jak w instrukcji):

1. Podaj z generatora sinus, np. 1 kHz, amplituda < połowy zakresu (zakres A/C ≈ ±1,41 V).
2. Wstaw breakpoint w `main.c` na linii `capture_ready = false;`
   we właściwościach breakpointa ustaw akcję odświeżania okien i wznowienie
   (zamiast zatrzymania), żeby wykresy i Watch odświeżały się na bieżąco.
3. Dodaj wykresy: `signal_time` (długość 1024) i `spectrum_mag` (długość 512),
   typ danych *32-bit float*, włącz *Continuous Refresh*.
4. Porównaj `spectrum_mag` z wbudowanym narzędziem CCS:
   Graph → **FFT Magnitude** dla `signal_time` (FFT order 10) — kształt widma
   powinien się pokrywać, a `peak_hz` zgadzać z nastawą generatora
   (rozdzielczość siatki prążków: fs/N = 46,875 Hz).

Uwaga: `SAMPLE_RATE_HZ` w `spectrum.h` przyjęto 48 kHz — jeśli `peak_hz` różni się
od generatora o stały współczynnik, popraw tę stałą.

Weryfikacja algorytmu: moduły `fft.c`/`spectrum.c` są czystym C i zostały
przetestowane na komputerze PC testem syntetycznym (sinus → poprawny prążek
i amplituda N·A/2), więc na płytce pozostaje tylko weryfikacja toru A/C.

## Status zadań kursu

- [x] Lab 1–2: follower (konfiguracja kodeka, przerwanie sprzętowe) — wersja prowadzącego, uporządkowana
- [x] Lab 3–4: FFT radix-2 DIT (`DSPF_sp_cfftr2_dit`) + widmo amplitudowe
- [ ] Lab 5–7: okna czasowe, uzupełnianie zerami, interpolacja widma (IpDFT), 5 wykresów
- [ ] Lab 8–11: dekodowanie DTMF (etap 1: 8 częstotliwości; etap 2: kontrola 2. harmonicznych)
