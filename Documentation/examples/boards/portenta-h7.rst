================================
Arduino Portenta Machine Control
================================

Portenta H7 (Cortex-M7 only) on the Machine Control carrier. Full board
overlay of the NuttX ``portenta-h7`` board; carrier GPIOs are registered as
``/dev/gpioN``:

=========  =========================
gpio0-7    digital outputs DO0-DO7
gpio8-9    DO and PDIO latch
gpio10-17  digital inputs DIN0-DIN7
gpio18-29  programmable DIO outputs
gpio30-41  programmable DIO inputs
=========  =========================

Flash through the Arduino bootloader (DFU)::

   dfu-util -a0 --dfuse-address=0x08040000:leave -D nuttx.bin

``reboot 3`` in NSH, or writing ``3`` to a ``boardctl`` ``reset`` IO, enters
the bootloader.

Configs
=======

udp
---

UDP access to the carrier I/O on Ethernet, ``10.0.1.2`` port ``50000``.
Uses ``portenta_mc_udp.yaml``. NSH runs on the USB console; start Dawn with
``dawn &``.

The temperature probes are 2-wire PT100 (``rtd0`` - ``rtd2``). The lead and
multiplexer resistance is not compensated by the driver, so each probe has a
calibration offset (``rtd0_offset`` - ``rtd2_offset``, default -6.0 C) that
can be written at run time. Channels 0 and 2 are swapped on rev 2 carriers.
