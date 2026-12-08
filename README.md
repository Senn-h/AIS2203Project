# AIS2203 – Car Simulator

A car drives around a random road with barrels on it. The simulator is made with threepp.
A separate program, the autopilot, connects over TCP, reads the car's sensors and steers
it past the barrels. Press `M` to drive it yourself.

## Running

1. Start `sim`. A window opens with a new random road.
2. Start `client`. The car starts driving itself.

| Key | What it does |
|---|---|
| `M` | switch between automatic and manual |
| `W` / `S` | accelerate / brake |
| `A` / `D` | steer left / right |

Click the window first so it gets the keys. If the car hits a barrel, it turns black and stops.

## Building

I use CLion with the bundled MinGW. Add these CMake options, then do Reset Cache and Reload Project:

```
-DCMAKE_TOOLCHAIN_FILE=<vcpkg-root>/scripts/buildsystems/vcpkg.cmake
-DVCPKG_TARGET_TRIPLET=x64-mingw-static
-DVCPKG_HOST_TRIPLET=x64-mingw-static
```

The first build takes a while because vcpkg builds OpenCV.

- threepp, SimpleSocket and Catch2 come from FetchContent
- nlohmann-json and OpenCV come from vcpkg

## Folders

| Folder | What's in it |
|---|---|
| `core/` | shared code: car physics, road, barrels, sensors, messages |
| `sim/` | the simulator: window, physics loop, keyboard, network thread |
| `client/` | the autopilot |
| `tests/` | unit tests |

## How it works

The simulator has two threads:
- **Render thread:** runs the physics 240 times a second, reads the keyboard and draws everything.
- **Network thread:** 20 times a second it sends the car's sensor readings to the client
  and gets a command (throttle and steering) back.

The two threads only share data through two `Mailbox`es, which have a mutex inside.
Everything else is either read-only or used by one thread only.

If the client stops sending commands for 300 ms, the car brakes. When you close the window,
the network thread stops cleanly.

Messages are JSON with a 4-byte length in front, so the receiver knows where each message ends.

## Sensors

The client only sees noisy readings, like from real sensors:
- **Position, heading and speed**
- **Lane sensor:** how far the car is from the middle of the road, and its angle to the road
- **Lidar:** 61 rays, 2° apart, up to 30 m. 2° is close enough that a barrel can't hide between two rays.
- **Object detector:** each barrel's distance along the road and where it is across the road

## The autopilot

For every message, the client:
1. **Picks a line.** For the next barrel within 12 m, it picks the side with the most room
   and aims for the middle of that gap. If the gap is too narrow, it drives onto the shoulder.
2. **Steers** towards that line with a PI controller.
3. **Sets the speed.** It cruises at 12 m/s and slows down before a narrow gap or a barrel
   straight ahead. If the lidar sees something right in front of the car, it stops.

## Tests

Run the `tests` target. They check the car physics, sensors, messages, the network framing,
the mailbox, barrel placement, the lidar and the collision check.-