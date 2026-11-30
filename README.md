# memory_mapped_io
Ihr Mikrocontroller hat folgende Peripherie. Sie finden die Memory Map ganz am Ende.

## GPIO
Jeder GPIO Port hat 8 Pins, Pin0 bis Pin7. Jeder Pin hat einen Output Type und
einen Output Value. Output Type kann entweder den Wert 3 haben (INPUT) oder 5
haben (OUTPUT). Jeder andere Wert ist ein undefinierter Zustand. Wenn der Pin
im Output Type "OUTPUT" ist, gibt "Output Value" an, ob der Ausgang LOW (0)
oder HIGH (1) ist.

```
Register: OMODE
Offset: 0x3c
Bit [31:31]  Output Value Pin 7
Bit [30:28]  Output Type Pin 7
Bit [27:27]  Output Value Pin 6
Bit [26:24]  Output Type Pin 6
Bit [23:23]  Output Value Pin 5
Bit [22:20]  Output Type Pin 5
Bit [19:19]  Output Value Pin 4
Bit [18:16]  Output Type Pin 4
Bit [15:15]  Output Value Pin 3
Bit [14:12]  Output Type Pin 3
Bit [11:11]  Output Value Pin 2
Bit [10:8]   Output Type Pin 2
Bit [7:7]    Output Value Pin 1
Bit [6:4]    Output Type Pin 1
Bit [3:3]    Output Value Pin 0
Bit [2:0]    Output Type Pin 0
```


## UART
Das UART hat ein zwei Register: Kontrollregister CTRL und ein Datenregister
DATA. Daten werden gesendet indem sie erst in DATA geschrieben werden, dann das
TRIGGER Bit im CTRL-Register auf 1 gesetzt wird und dann gewartet wird, bis das
BUSY-Flag auf 0 fällt.

```
Register: CTRL
Offset: 0x78
Bit [31:31] UARTEN   Gibt an ob das UART aktiviert (1) oder deaktiviert (0) ist
Bit [8:8] TRIGGER    Bit, das den Start einer Übertragung durch Schreiben einer 1 triggert
Bit [0:0] BUSY       Gibt an, ob das UART gerade noch mit Senden beschäftigt ist (1) oder nicht mehr (0)


Register: DATA
Offset: 0x1ac
Bit [7:0] Bytewert der gesendet werden soll
```

## Memory Map
Ihr Microcontroller hat drei GPIOs GPIOA, GPIOB und GPIOC sowie zwei UARTs
UART1 und UART2. Diese sind an folgenden Adressen gemapped:

```
0x5000a000  GPIOA
0x5000b000  GPIOB
0x5000c000  GPIOC
0x6a003000  UART1
0x6a004000  UART2
```

## Übungsaufgabe
1. Schreiben Sie eine Funktion, die PinB5 und PinB6 als INPUT konfiguriert
   sowie PinC4 und PinC7 als OUTPUT konfiguriert. PinC4 soll LOW sein, PinC7
   HIGH.
2. Mit einem Debugger lesen Sie das OMODE Register eines GPIO aus. Dies gibt den
   Wert 0x355d5305 zurück. In welchem Zustand befinden sich die einzelnen Pins
   des GPIO Ports?
3. Schreiben Sie eine Funktion, die UART2 aktiviert und danach das Senden eines
   Bytes, das der Funktion als Argument übergeben wurde, triggert. Die Funktion
   soll so lange warten, bis das Senden vollendet wurde, bevor sie zurückkehrt.


## Testumgebung
Sie können unter einem normalen Linux-System (evtl. auch unter einem WSL, wenn
Sie große Pfuscher sind und ohne Garantie dass das funktioniert) das Programm
ausführen, indem Sie auf der Kommandozeile "make test" eingeben. Achten Sie
darauf, dass das Debian/Ubuntu-Paket "build-essential" installiert ist. Wenn
Sie Ihren Code in "main.c" an der angegebenen stelle platzieren finden Sie nach
der Ausführung eine Zusammenfassung, wie die Register konfiguriert sind, z.B.
wenn Sie gar nichts machen:

```
Status of GPIOA:
   GPIOA Pin 0: UNDEFINED
   GPIOA Pin 1: UNDEFINED
   GPIOA Pin 2: UNDEFINED
   GPIOA Pin 3: UNDEFINED
   GPIOA Pin 4: UNDEFINED
   GPIOA Pin 5: UNDEFINED
   GPIOA Pin 6: UNDEFINED
   GPIOA Pin 7: UNDEFINED

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Status of GPIOB:
   GPIOB Pin 0: UNDEFINED
   GPIOB Pin 1: UNDEFINED
   GPIOB Pin 2: UNDEFINED
   GPIOB Pin 3: UNDEFINED
   GPIOB Pin 4: UNDEFINED
   GPIOB Pin 5: UNDEFINED
   GPIOB Pin 6: UNDEFINED
   GPIOB Pin 7: UNDEFINED

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Status of GPIOC:
   GPIOC Pin 0: UNDEFINED
   GPIOC Pin 1: UNDEFINED
   GPIOC Pin 2: UNDEFINED
   GPIOC Pin 3: UNDEFINED
   GPIOC Pin 4: UNDEFINED
   GPIOC Pin 5: UNDEFINED
   GPIOC Pin 6: UNDEFINED
   GPIOC Pin 7: UNDEFINED

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Status of UART1:
Status: INACTIVE

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Status of UART2:
Status: INACTIVE

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
```
