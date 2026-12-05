# AIS2203 – Car Simulator

Semester project for AIS2203. It's a car simulated in threepp, plus a separate client that gets the car's state over TCP.

The plan is to end up with a manual mode (drive with the keyboard) and an automatic mode, where a separate autopilot program follows a road and avoids obstacles.

## How it works

- **sim**: runs the physics (fixed 240 Hz timestep) and draws the car. A second thread handles the network and sends the car's state to whoever connects, 20 times a second.
- **client**: connects to the sim and prints what it gets.

The two threads only share data through a `Mailbox` (mutex inside), so the render loop never waits on the network. When you close the window, the network thread stops cleanly. A `stop_callback` closes the socket so `accept()` doesn't hang.

Messages are a 4-byte length followed by JSON, like:
```
{"heading":0.21,"speed":1.03,"x":-0.11,"z":-1.06}
```

## Building

I use CLion with the bundled MinGW. Add these CMake options:

```
-DCMAKE_TOOLCHAIN_FILE=<vcpkg-root>/scripts/buildsystems/vcpkg.cmake
-DVCPKG_TARGET_TRIPLET=x64-mingw-static
-DVCPKG_HOST_TRIPLET=x64-mingw-static
```

Then do Reset Cache and Reload Project. The first build takes ages because vcpkg builds OpenCV.

Dependencies: threepp and SimpleSocket (FetchContent), nlohmann-json and OpenCV (vcpkg).

## Running

1. Start `sim` (listens on port 9000)
2. Start `client` 

You can kill the client and start it again, and it reconnects.

## Done
- Car moving
- Network thread + client
- Send commands back to the sim
- Road
- Lane sensor
- Autopilot program
- Obstacles

## To do
- Lidar camera
- Braking/avoiding
- Manual/automatic mode