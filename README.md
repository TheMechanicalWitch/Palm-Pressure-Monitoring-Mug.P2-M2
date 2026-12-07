# Palm-Pressure Monitoring Mug | P2-M2
A pressure sensitive cup prop for clinical settings within stroke rehabilitation.
<img width="2252" height="4000" alt="image" src="https://github.com/user-attachments/assets/9b104a95-9515-4fcb-a0c3-9e40d88a248b" />


## Mark 1
This is a prototype and will be remade in its entirety for MARK 2, the codebase is substandard and the electronics are unreliable but it does work.
### Construction
It is constructed from a 3D-printed body with a recess for a pressure sensor. it uses a perforated prototype board, LiPo-battery, and a waveshare ESP32-C3-Zero.
#### Components
- Waveshare ESP32-C3-Zero
- 1.65 kOhm reference resistor
- TP4056 lipo charger on breakout board
- 3.7 v 2000 mAh LiPo-battery
- RP-S40-ST, force sensitive resistor
- Wiring
- Circuit breaker for the battery
- 3D-printed parts
- various M3 screws and nuts
- Electric tape
#### Note on the GATT server
it is a modified example from espressif redundant code has not yet been removed, my modifications are to the gatt_svc, main, and the addition of "cuppy.c" The gatt server implementation is their work.
