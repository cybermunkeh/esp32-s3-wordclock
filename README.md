# ESP32-S3 Wordclock

[Deutsch](#deutsch) · [English](#english)

## Deutsch

### Warum dieses Projekt existiert

Was passiert eigentlich mit der Musik, wenn man eine Masterclock für
3.000 Euro anschließt? Bei einer reinen Wordclock läuft kein einziges
Musikstück durch das Gerät. Wer das Kabel vom Taktgeber zum DAC verfolgt,
findet dort dasselbe periodische Signal, egal ob gerade ein Orchester
spielt oder die Aufnahme eine Pause enthält.

Mit diesem Projekt kannst du die Grundfunktion eines solchen Taktgebers
selbst aufbauen. So lässt sich beim Blick ins Datenblatt eines teuren
Geräts eine konkrete Frage stellen. Welche seiner Funktionen braucht
meine Anlage überhaupt?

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

### Wann ein gemeinsamer Takt ein echtes Problem löst

Stell dir ein Studio mit zwei digitalen Mikrofonvorverstärkern vor. Beide
zeigen 48 kHz an. Ihre Quarze laufen aber minimal unterschiedlich. Bei
20 Millionstel relativer Abweichung (20 ppm) liefert ein Gerät pro Sekunde
im Mittel 0,96 Abtastwerte je Kanal mehr als das andere. Nach einer Minute
beträgt der Unterschied schon rund 58 Abtastwerte.

Ein Puffer kann diesen Unterschied eine Zeit lang aufnehmen. Irgendwann
ist er voll oder leer. Ohne Ausgleich drohen Knackser oder Aussetzer.
Folgen beide Wandler derselben Wordclock, bleibt ihre Abtastrate im
Gleichlauf. Für einen exakt gleichzeitigen Aufnahmestart muss das System
zusätzlich den Start und die Laufzeiten der Signalwege berücksichtigen.

### Was steckt in einer teuren Masterclock?

| Baugruppe | Was sie leistet |
|---|---|
| Referenzoszillator | Erzeugt den Grundtakt. Ein OCXO hält den Quarz mit einer kleinen Heizung auf konstanter Temperatur und reduziert so die Temperaturdrift. |
| Takterzeugung | Teiler und je nach Gerät eine Phasenregelschleife (PLL) erzeugen die benötigten Frequenzen oder folgen einer externen Referenz. |
| Spannungsversorgung | Lokale Regler, Filter und das Platinenlayout begrenzen, wie stark elektrische Störungen den Takt beeinflussen. |
| Ausgangstreiber | Liefern die passenden Pegel für die angeschlossenen Leitungen. Getrennte Treiber reduzieren die gegenseitige Beeinflussung der Ausgänge. |
| Überwachung | Je nach Modell erkennt das Gerät einen Referenzausfall, meldet den Synchronisationszustand oder schaltet auf eine Reservequelle um. |

Der ESP32-S3 übernimmt hier die Takterzeugung für **einen frei laufenden
Logikausgang**. Die Firmware enthält weder einen Referenzeingang noch eine
Aufbereitung eingehender Audiodaten. Die folgende Unterscheidung ist beim
Vergleich kommerzieller Geräte besonders wichtig.

### Drei Aufgaben, die oft unter „Clock“ verkauft werden

| Gerät | Was am Ausgang ankommt |
|---|---|
| Wordclock-Generator wie dieses Projekt | Ein Takt in Höhe der gewählten Abtastrate, zum Beispiel 48 kHz. |
| 10-MHz-Referenz wie der [TEAC CG-10M-X](https://teac.jp/int/support/news/7658) | Eine feste Referenzfrequenz. Das angeschlossene Gerät muss daraus seine Audiotakte ableiten. |
| Digitaler Reclocker wie der [MUTEC MC-3+ im Re-Clock-Modus](https://mutec-net.com/downloads/manuals/MUTEC_MC-3plus_Manual_E_screen.pdf#page=14) | Ein neu getakteter digitaler Audiostrom. Dafür verarbeitet das Gerät auch die eingehenden Audiodaten. |

### Wird ein einzelner DAC damit besser klingen?

Bei einem Streamer, der per TOSLINK an einem Verstärker hängt, steckt
die Taktinformation bereits im optischen Datenstrom. Hat der Verstärker
nur diesen Eingang, kann er das Wordclock-Signal des ESP32 dort gar
nicht verwenden. In diesem Aufbau würde ich das Geld für eine separate
Wordclock sparen.

Auch bei einem DAC mit Wordclock-Eingang entscheidet dessen interne
Taktaufbereitung, welche Schwankungen bis zur Wandlung gelangen. Eine
Angabe in ppm beschreibt, wie genau die mittlere Frequenz stimmt. Jitter
beschreibt die kurzfristigen Abweichungen der Flanken. Eine Uhr kann am
Ende des Tages sekundengenau gehen und trotzdem unregelmäßig ticken.

Für einen Kaufvergleich ist deshalb interessant, wie sich derselbe DAC
am Analogausgang mit internem und externem Takt verhält. Der Preis und
die Zahl der Nachkommastellen im Datenblatt des Oszillators beantworten
das allein nicht. Frequenzgenauigkeit und Jitter dieses Prototyps sind
noch ungemessen. Ein Klangvorteil ist offen.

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

### Why build a word clock?

What happens to the music when you connect a €3,000 master clock? With a
dedicated word clock generator, not a single track passes through the box.
Follow the cable from the clock to the DAC and you'll find the same
periodic signal whether an orchestra is playing or the recording is silent.

This project lets you build that basic function yourself. It gives you a
practical question to ask when reading the specifications of an expensive
clock. Which of its features would my system actually use?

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

### When a shared clock solves a real problem

Imagine two digital microphone preamps in a studio. Both displays read
48 kHz, but their crystals run at slightly different rates. With a relative
difference of 20 parts per million (ppm), one unit produces an average of
0.96 more samples per channel every second. After a minute the difference
is about 58 samples.

A buffer can absorb that difference for a while. Eventually it fills up
or runs dry. Without compensation, you risk clicks or dropouts. Locking
both converters to the same word clock keeps their sample rates together.
Aligning the recordings also requires a common start and accounting for
delays in the two signal paths.

### What goes into a premium master clock?

| Component | What it does |
|---|---|
| Reference oscillator | Provides the basic timing signal. An oven-controlled crystal oscillator (OCXO) uses a small heater to hold the crystal at a stable temperature and reduce drift. |
| Clock generation | Dividers and, in some designs, a phase-locked loop (PLL) generate the required rates or follow an external reference. |
| Power supply | Local regulators, filters and board layout limit how much electrical noise reaches the timing circuitry. |
| Output drivers | Provide the levels required by the cables and receivers. Separate drivers limit interaction between outputs. |
| Monitoring | Depending on the model, detects loss of reference, reports lock status or switches to a backup source. |

The ESP32-S3 provides **one free-running logic output** here. This firmware
has no reference input and does not process incoming audio. That distinction
matters when comparing products sold under the same broad label.

### Three different jobs sold under the clock label

| Device | What comes out |
|---|---|
| Word clock generator like this project | A timing signal at the chosen sample rate, for example 48 kHz. |
| 10 MHz reference such as the [TEAC CG-10M-X](https://teac.jp/int/support/news/7658) | A fixed reference frequency. The receiving device must derive its audio clocks from it. |
| Digital reclocker such as the [MUTEC MC-3+ in Re-Clock mode](https://mutec-net.com/downloads/manuals/MUTEC_MC-3plus_Manual_E_screen.pdf#page=14) | A retimed digital audio stream. The device processes the incoming audio data as well. |

### Will a single DAC sound better?

If your streamer connects to an amplifier over TOSLINK, the optical stream
already carries timing information. An amplifier with only that input
cannot use the ESP32 word clock there. In that setup, I'd save the money.

Even when a DAC accepts word clock, its internal circuitry determines
how much timing variation reaches the conversion stage. A ppm figure tells
you how close the average frequency is to its target. Jitter describes
short-term variations in edge timing. A clock can show exactly the right
time at the end of the day even if its ticks were uneven.

The useful comparison is how the same DAC performs at its analogue output
on internal and external clock. Price and the number of decimal places on
an oscillator spec sheet can't tell you that. We haven't measured this
prototype's frequency accuracy or jitter. Any audible benefit remains open.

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

### Build and flash

In an ESP-IDF 5.5.2 shell from this directory run

    idf.py set-target esp32s3
    idf.py build
    idf.py -p COM5 flash monitor

Replace COM5 with your port. For native IDF edit the defaults in src/main.c.
Alternatively edit WC_RATE and WC_GPIO in platformio.ini and run
**python -m platformio run -t upload** for an ESP32-S3-DevKitC-1.
Supported rate settings in Hz are 44100, 48000, 88200, 96000, 176400 and 192000.
Rebuild after changing the rate or pin.

### Output

Use a free GPIO and board ground. This is 3.3 V logic. For a terminated
75 ohm BNC input use a suitable line driver matched to the receiver.
Do not drive a terminated coax input directly from the GPIO.
Check the unloaded output with a high impedance probe. At 48 kHz expect
about 20.83 microseconds per period. Check for continuous output and lock
at the destination. Divider rounding and crystal tolerance affect the actual
rate. Frequency accuracy and jitter have not been characterized.
