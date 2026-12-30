# ESP32-S3 Wordclock

[Deutsch](#deutsch) · [English](#english)

## Deutsch

### Was bekommt man für 3.000 Euro mehr?

Bei 48 kHz dauert eine Taktperiode rund 20,83 Mikrosekunden. Auch ein
gefrästes Aluminiumgehäuse ändert daran nichts. Interessant ist, wie
gleichmäßig die Taktflanken am Eingang des Audiogeräts eintreffen.

Eine Wordclock gibt kompatiblen Geräten einen gemeinsamen Rhythmus vor.
Bei Stereo steht jede Periode für ein zusammengehöriges Paar aus linkem und
rechtem Sample. Ob die Musik mit 16 oder 24 Bit vorliegt, spielt dabei
keine Rolle. Die Musik selbst läuft über eine separate Verbindung.

Dieses Projekt nutzt den Quarz auf dem ESP32-S3-Board und die I²S-Hardware.
Sie erzeugt die Flanken selbstständig. Nach dem Einschalten liegt an GPIO 4
ein frei laufendes Signal mit nominell 48 kHz und 50 % Tastverhältnis an.
WLAN und eine Audioquelle sind dafür überflüssig.

**Lässt sich das an meine Anlage anschließen?** Das Gerät braucht einen
Wordclock-Eingang für die einfache Abtastrate und muss sich auf externe
Synchronisation stellen lassen. Ein optischer TOSLINK-Eingang oder ein
10-MHz-Referenzeingang erfüllt diese Aufgabe nicht. Für einen mit 75 Ω
abgeschlossenen BNC-Eingang braucht der 3,3-V-GPIO einen passenden
Leitungstreiber. Bitte das Koaxialkabel nicht direkt am GPIO betreiben.

**Was kann ein teureres Gerät besser?** Ein temperaturstabilisierter
Oszillator kann die Frequenz über Stunden genauer halten. Geringer Jitter
bedeutet, dass die einzelnen Flanken zeitlich weniger schwanken. Separate
Ausgangstreiber können mehrere Geräte über längere Kabel versorgen. Welche
dieser Eigenschaften man kauft, zeigen die technischen Daten. Für diesen
Prototyp liegen noch keine Messwerte zu Frequenzgenauigkeit oder Jitter vor.
Ein hörbarer Vorteil ist offen.

**Grobe Materialschätzung** für einen Ausgang, ohne Werkzeug und Versand

| Bauteil | Ansatz |
|---|---:|
| ESP32-S3-Board | 5–15 € |
| Gefilterte Versorgung | 5–20 € |
| Leitungstreiber | 3–10 € |
| BNC-Buchse und Gehäuse | 5–20 € |
| **Gesamt** | **18–65 €** |

### Firmware einrichten

Als Sollfrequenz stehen **44,1 · 48 · 88,2 · 96 · 176,4 · 192 kHz** zur Wahl.
Für ESP-IDF die Werte `WC_RATE` in Hz und `WC_GPIO` in [src/main.c](src/main.c)
ändern. In einer ESP-IDF-Shell im Projektordner ausführen und COM5 anpassen.

```sh
idf.py set-target esp32s3
idf.py build
idf.py -p COM5 flash monitor
```

Für PlatformIO die Werte in [platformio.ini](platformio.ini) setzen und
`python -m platformio run -t upload` ausführen. Änderungen erfordern einen
neuen Build. Vor dem Anschluss den Ausgang hochohmig prüfen und anschließend
am Empfänger kontrollieren, ob er dauerhaft synchron bleibt.

## English

### What does an extra €3,000 buy you?

At 48 kHz, one clock cycle lasts about 20.83 microseconds. A machined
aluminium enclosure won't change that. What matters is how consistently
the clock edges arrive at the receiving device.

Word clock gives compatible devices a shared timing reference. In stereo,
each cycle marks one pair of left and right samples. The same clock works
for 16-bit and 24-bit recordings. The music travels over a separate connection.

This project uses the crystal on an ESP32-S3 board and its I²S peripheral
to generate the edges in hardware. Your device needs a dedicated word clock
input that accepts the sample rate (1×) and an external sync setting.
TOSLINK and 10 MHz reference inputs serve different purposes.

**Where can a premium clock earn its price?** A temperature-controlled
oscillator can hold its frequency more accurately over time. Lower jitter
means less variation in edge timing. Independent line drivers can feed
several devices over long cables. Check the specifications for those
features. This prototype makes no claim of an audible improvement.

**Rough parts budget** for one output, excluding tools and shipping

| Part | Estimate |
|---|---:|
| ESP32-S3 board | €5–15 |
| Filtered power supply | €5–20 |
| Line driver | €3–10 |
| BNC connector and enclosure | €5–20 |
| **Total** | **€18–65** |

### Firmware overview

Standalone ESP-IDF firmware. At boot I2S0 generates a free-running stereo WS
signal on GPIO 4 at nominal 48 kHz, 50% duty cycle. DMA streams silent frames
internally. Only WS is routed. No audio source, Wi-Fi or software PLL is needed.

## Build and flash

In an ESP-IDF 5.5.2 shell from this directory run

    idf.py set-target esp32s3
    idf.py build
    idf.py -p COM5 flash monitor

Replace COM5 with your port. For native IDF edit the defaults in src/main.c.
Alternatively edit WC_RATE and WC_GPIO in platformio.ini and run
**python -m platformio run -t upload** for an ESP32-S3-DevKitC-1.
Supported rate settings in Hz are 44100, 48000, 88200, 96000, 176400 and 192000.
Rebuild after changing the rate or pin.

## Output

Use a free GPIO and board ground. This is 3.3 V logic. For a terminated
75 ohm BNC input use a suitable line driver matched to the receiver.
Do not drive a terminated coax input directly from the GPIO.
Check the unloaded output with a high impedance probe. At 48 kHz expect
about 20.83 microseconds per period. Check for continuous output and lock
at the destination. Divider rounding and crystal tolerance affect the actual
rate. Frequency accuracy and jitter have not been characterized.
