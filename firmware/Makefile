# ESP32 D1 mini (WROOM-32) · arduino-cli + core esp32:esp32 · thư viện WebSockets (Links2004)
FQBN ?= esp32:esp32:d1_mini32:PartitionScheme=min_spiffs
PORT ?= /dev/ttyUSB0
IP ?= robot-nhen.local
SKETCH = robot_nhen

build:
	limited arduino-cli compile --fqbn $(FQBN) --jobs 7 --output-dir build $(SKETCH)
upload: build
	arduino-cli upload --fqbn $(FQBN) -p $(PORT) --input-dir build $(SKETCH)
# nạp qua Wi-Fi, không cần mở tường lửa
webota: build
	curl -sS -F "f=@build/$(SKETCH).ino.bin" http://$(IP)/capnhat; echo
monitor:
	arduino-cli monitor -p $(PORT) -c baudrate=115200
.PHONY: build upload webota monitor
