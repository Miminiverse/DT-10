import asyncio
from bleak import BleakScanner, BleakClient

LIDAR_CHARACTERISTIC_UUID = "19B10001-E8F2-537E-4F6C-D104768A1214"
DEVICE_NAME = "Lidar_long"

def notification_handler(sender, data):
    """
    Callback function handled by Bleak whenever the Arduino notifies
    a new distance reading.
    """
    # The Arduino sends a uint32_t (4 bytes), little-endian by default
    distance = int.from_bytes(data, byteorder='little')
    print(f"Distance: {distance} cm")

async def main():
    print("Scanning for LiDAR peripheral...")
    
    # Find the device by its advertised local name
    device = await BleakScanner.find_device_by_name(DEVICE_NAME)
    
    if not device:
        print(f"Could not find a device named '{DEVICE_NAME}'. Is it powered on?")
        return

    print(f"Found {device.name} [{device.address}]. Connecting...")

    async with BleakClient(device) as client:
        if client.is_connected:
            print(f"Successfully connected to {device.name}")
            
            # Start receiving notifications from the LiDAR characteristic
            await client.start_notify(LIDAR_CHARACTERISTIC_UUID, notification_handler)
            print("Listening for distance data... Press Ctrl+C to stop.")
            
            # Keep the script running to listen for async notifications
            while True:
                await asyncio.sleep(1)

if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        print("\nDisconnecting and exiting script.")