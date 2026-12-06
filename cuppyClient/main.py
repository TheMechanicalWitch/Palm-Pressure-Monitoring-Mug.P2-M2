import asyncio
import struct
from bleak import BleakClient, BleakScanner


DEVICE_NAME = "Cuppy_GATT"
ADDRESS = None
CHAR_UUID = "02c00000-0000-10a2-814a-4f6b12349a7d"

def onNotify(_, data: bytearray):
    value = struct.unpack("<f", data)[0]
    print("pressure: %.2f grams\n" % value)

async def main():
    device = (await BleakScanner.find_device_by_address(ADDRESS) if ADDRESS
           else await BleakScanner.find_device_by_name(DEVICE_NAME, timeout=10))
    if not device:
        print("Cuppy not found")
        return

    async with BleakClient(device) as cuppyClient:
        print(f"Established connection to {device.name} [{device.address}]")
        try:
            await cuppyClient.start_notify(CHAR_UUID, onNotify)
            await asyncio.Event().wait()
        except Exception:

            while True:
                onNotify(None, await cuppyClient.read_gatt_char(CHAR_UUID))
                await asyncio.sleep(1)

if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        pass
